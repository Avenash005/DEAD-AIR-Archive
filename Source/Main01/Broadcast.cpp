#include "Broadcast.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/PackageName.h"
#include "Home.h"
#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/LightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Engine/StaticMeshActor.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundWave.h"

namespace
{
    UStaticMeshComponent* MeshOf(AActor* Actor)
    {
        return Actor->FindComponentByClass<UStaticMeshComponent>();
    }

    FString Slot(bool Test, bool Monsoon)
    {
        if (Monsoon) return Test ? TEXT("Monsoon_Automation") : TEXT("Monsoon_Checkpoint");
        return Test ? TEXT("DeadAir_Automation") : TEXT("DeadAir_Checkpoint");
    }

    ABroadcastDirector* Director(UObject* Context)
    {
        return Cast<ABroadcastDirector>(UGameplayStatics::GetActorOfClass(Context,ABroadcastDirector::StaticClass()));
    }

    void Spatial(UAudioComponent* Audio, float Range)
    {
        Audio->bOverrideAttenuation=true;
        auto& A=Audio->AttenuationOverrides;
        A.bAttenuate=true;
        A.bSpatialize=true;
        A.AttenuationShape=EAttenuationShape::Sphere;
        A.AttenuationShapeExtents=FVector(95,0,0);
        A.FalloffDistance=Range;
    }
}

ABroadcastMode::ABroadcastMode()
{
    PlayerControllerClass=AReceiverController::StaticClass();
    DefaultPawnClass=AApartmentVisitor::StaticClass();
    HUDClass=ABroadcastHUD::StaticClass();
}

AApartmentVisitor::AApartmentVisitor()
{
    PrimaryActorTick.bCanEverTick=true;
    GetCapsuleComponent()->InitCapsuleSize(34,88);
    GetCharacterMovement()->MaxWalkSpeed=219;
    GetCharacterMovement()->MaxStepHeight=22;
    bUseControllerRotationYaw=true;
    Eye=CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPerson"));
    Eye->SetupAttachment(GetCapsuleComponent());
    Eye->SetRelativeLocation(FVector(0,0,75));
    Eye->bUsePawnControlRotation=true;
    Eye->FieldOfView=86;
}

void AApartmentVisitor::Tick(float Dt)
{
    Super::Tick(Dt);
    auto* PC=Cast<APlayerController>(GetController());
    if (!PC || !PC->IsLocalController()) return;
    auto* D=Director(this);
    auto* Receiver=CastChecked<AReceiverController>(PC);
    if (D && D->Home && D->Home->EndingBeat()>=EFinalBeat::Silence)
    {
        Tail=Receiver->Pending=FVector2D::ZeroVector;
        return;
    }
    FVector2D Delta=Receiver->Pending;
    Receiver->Pending=FVector2D::ZeroVector;
    if (D && D->Busy()) { Tail=FVector2D::ZeroVector; return; }
    float X,Y;
    if (D && D->Settings)
    {
        // Integrate displacement once. Only the optional filter depends on elapsed time.
        auto* Preferences=D->Settings.Get();
        Tail+=Delta*(Preferences->Sensitivity*.012);
        Delta=Tail*(Preferences->Smooth?1.-FMath::Exp(-Dt/.021):1.);
        Tail-=Delta;
        X=Delta.X;
        Y=Delta.Y;
    }
    else
    {
        PC->GetInputMouseDelta(X,Y);
        X*=.115f;
        Y*=.115f;
    }
    FRotator R=PC->GetControlRotation();
    R.Yaw+=X;
    R.Pitch=FMath::Clamp(FRotator::NormalizeAxis(R.Pitch)+Y,-84.,84.);
    PC->SetControlRotation(R);
    if (D && D->Home && D->Home->Stationary()) return;
    auto Axis=[PC](FKey Pos,FKey Neg){return float(PC->IsInputKeyDown(Pos))-float(PC->IsInputKeyDown(Neg));};
    AddMovementInput(GetActorForwardVector(),Axis(EKeys::W,EKeys::S));
    AddMovementInput(GetActorRightVector(),Axis(EKeys::D,EKeys::A));
}

ABroadcastDirector::ABroadcastDirector()
{
    PrimaryActorTick.bCanEverTick=true;
    PrimaryActorTick.bTickEvenWhenPaused=true;
    PrimaryActorTick.TickGroup=TG_PostUpdateWork;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Routing")));
}

void ABroadcastDirector::BeginPlay()
{
    Super::BeginPlay();
    bTest=FParse::Param(FCommandLine::Get(),TEXT("DeadAirQA"));
    FinalRoute=ActorHasTag("Line") && UGameplayStatics::HasOption(GetWorld()->GetAuthGameMode()->OptionsString,TEXT("FinalAir"));
    WakeRoute=FinalRoute || ActorHasTag("Line") && UGameplayStatics::HasOption(GetWorld()->GetAuthGameMode()->OptionsString,TEXT("Wake"));
    const bool Resume=UGameplayStatics::HasOption(GetWorld()->GetAuthGameMode()->OptionsString,TEXT("ResumeAir"));
    if (ActorHasTag("Home")) Home=NewObject<UHomeOpening>(this);
    State=Resume && !Home ? Cast<UBroadcastSave>(UGameplayStatics::LoadGameFromSlot(Slot(bTest,ActorHasTag("Monsoon")),0)) : nullptr;
    if (!State || State->Stage<0 || State->Stage>5 || State->Channel<1 || State->Channel>3)
        State=NewObject<UBroadcastSave>(this);
    Configure();
    auto* PC=GetWorld()->GetFirstPlayerController();
    PC->SetInputMode(FInputModeGameOnly());
    PC->bShowMouseCursor=false;
    FParse::Value(FCommandLine::Get(),TEXT("AirMode="),RunMode);
    if (bTest && FinalRoute && UGameplayStatics::HasOption(GetWorld()->GetAuthGameMode()->OptionsString,TEXT("AfterCredits")))
        RunMode=TEXT("MenuCheck");
    if (ActorHasTag("Monsoon"))
    {
        if (UGameplayStatics::DoesSaveGameExist(SettingsSlot(),0)) Settings=Cast<UReceiverSettings>(UGameplayStatics::LoadGameFromSlot(SettingsSlot(),0));
        if (WakeRoute && FPackageName::DoesPackageExist(TEXT("/Game/Signal4A/M_Signal")))
        {
            if (auto* M=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Signal4A/M_Signal.M_Signal")))
                Signal=UMaterialInstanceDynamic::Create(M,this);
        }
        if (!Settings || (bTest && RunMode!="Resume"))
        {
            Settings=NewObject<UReceiverSettings>(this);
            if (Signal) Settings->Picture=1;
        }
#if !UE_BUILD_SHIPPING
        if (bTest && Signal)
        {
            FParse::Value(FCommandLine::Get(),TEXT("AirPicture="),Settings->Picture);
            Settings->Picture=FMath::Clamp(Settings->Picture,0,2);
        }
#endif
        Title=!Resume && (!bTest || RunMode=="Test");
        Fade=Title?0.f:1.f;
        InitStorm();
        ApplySettings();
        if (Home)
        {
            Home->RegisterComponent();
            Home->Start(this,Resume);
        }
    }
    bArmed=true;
    UE_LOG(LogTemp,Display,TEXT("DEADAIR READY stage=%d bindings=%d"),State->Stage,Bindings.Num());
}

void ABroadcastDirector::Configure()
{
    for (const auto& B:Bindings)
    {
        AActor* A=B.Target;
        if (!ensure(A)) continue;
        Objects.Add(B.Role,A);
        if (B.Reach>0)
        {
            auto* Action=NewObject<UApartmentAction>(A);
            Action->Role=B.Role;
            Action->Reach=B.Reach;
            Action->Circuit=B.Circuit;
            Action->RegisterComponent();
            if (B.Role=="Switch") Objects.Add(B.Circuit,A);
        }
        if (B.Role=="Light")
        {
            auto* Light=A->FindComponentByClass<ULightComponent>();
            Colors.Add(A,Light->GetLightColor());
        }
        if (!Home && (B.Role=="Radio" || B.Role=="Cooker" || B.Role=="Wall"))
        {
            auto* Gate=NewObject<URealityGate>(A);
            Gate->RegisterComponent();
            Gate->Variants.SetNum(2);
            Gate->Variants[0].bPresent=B.Role=="Wall";
            Gate->Variants[0].Surface=MeshOf(A)->GetMaterial(0);
            Gate->Variants[1].Surface=B.Alternate ? B.Alternate.Get() : MeshOf(A)->GetMaterial(0);
            Gates.Add(B.Role,Gate);
            Gate->Commit(B.Role=="Radio" ? State->bRadio : State->bKitchen);
        }
    }
    for (TActorIterator<AStaticMeshActor> It(GetWorld());It;++It)
    {
        auto* Mesh=It->GetStaticMeshComponent();
        if (!Mesh->GetStaticMesh() || Mesh->Mobility!=EComponentMobility::Static) continue;
        const FString Name=Mesh->GetStaticMesh()->GetName();
        if (Name==TEXT("SM_PanelLime") || Name==TEXT("SM_PanelSea") || Name==TEXT("SM_PanelIndigo"))
            for (auto& Item:Gates) Item.Value->OpaqueBoxes.Add(Mesh);
    }
    Closed=Objects.FindChecked("Door")->GetActorTransform();
    SetDoor(State->bOpen ? 1.f : 0.f);
    for (FName Key:{FName("Rain"),FName("Hiss")})
    {
        if (Key=="Rain" && ActorHasTag("Monsoon")) continue;
        auto* Loop=NewObject<UAudioComponent>(this);
        Loop->bAutoActivate=false;
        Loop->RegisterComponent();
        Loop->SetWorldLocation(Key=="Rain" ? FVector(232,20,158) : Objects["TV"]->GetActorLocation());
        Spatial(Loop,Key=="Rain"?1100:440);
        USoundWave* Wave=Sounds.FindChecked(Key);
        Wave->bLooping=true;
        Loop->SetSound(Wave);
        Loop->SetVolumeMultiplier(Key=="Rain"?.38f:.28f);
        if (Key=="Rain") Loop->Play(); else Hiss=Loop;
    }
    Circuit();
}

void ABroadcastDirector::Sound(FName Key,AActor* At,float Gain)
{
    auto* Audio=NewObject<UAudioComponent>(this);
    Audio->bAutoActivate=false;
    Audio->bAutoDestroy=true;
    Audio->RegisterComponent();
    Audio->SetWorldLocation(At->GetActorLocation());
    Spatial(Audio,1150);
    Audio->SetSound(Sounds.FindChecked(Key));
    if (Settings)
    {
        if (Key=="Beacon" || Key=="Ring" || Key=="Voice") Duck=Key=="Voice"?12.f:2.f;
        if (Key=="Sole" || Key=="Heel") Audio->SetPitchMultiplier(1.f+.06f*FMath::Sin(StormTime*9));
        OneShots.Emplace(Audio,Key=="Voice"?-Gain:Gain);
        Gain*=Settings->Gain(false,Key=="Voice");
    }
    Audio->SetVolumeMultiplier(Gain);
    Audio->Play();
}

void ABroadcastDirector::Circuit()
{
    MeshOf(Objects["TV"])->SetMaterial(3,Feeds[State->bPower?State->Channel:0]);
    if (State->bPower && State->Channel==1)
    {
        if (!Home && !Hiss->IsPlaying()) Hiss->Play();
    }
    else Hiss->Stop();
    for (const auto& B:Bindings)
    {
        bool On=!State->Off.Contains(B.Circuit);
        if (B.Circuit=="CRT") On=State->bPower;
        if (B.Role=="Bedside") MeshOf(B.Target)->SetMaterial(1,State->Off.Contains("BedLamp")?Feeds[0].Get():nullptr);
        if (B.Role=="Tube")
            MeshOf(B.Target)->SetMaterial(1,On?nullptr:Feeds[0].Get());
        if (B.Role=="Light")
        {
            auto* L=B.Target->FindComponentByClass<ULightComponent>();
            L->SetVisibility(On);
            L->SetLightColor(B.Circuit=="Kitchen" && State->bKitchen ?
                FLinearColor(.16f,.89f,1.f) : Colors.FindChecked(B.Target));
        }
    }
}

void ABroadcastDirector::Observe(float Dt)
{
    auto* PC=GetWorld()->GetFirstPlayerController();
    bool Radio=State->bPower && State->Channel==2;
    bool Kitchen=State->bPower && State->Channel==3;
    if (Gates["Radio"]->Ready(PC,Radio,Dt))
    {
        TransitionUntil=FPlatformTime::Seconds()+.35;
        Gates["Radio"]->Commit(Radio);
        State->bRadio=Radio;
        if (Radio) Sound("Beacon",Objects["Radio"]);
    }
    // Change the cooker, backsplash and kitchen circuit atomically.
    bool PotReady=Gates["Cooker"]->Ready(PC,Kitchen,Dt);
    bool WallReady=Gates["Wall"]->Ready(PC,Kitchen,Dt);
    if (PotReady && WallReady)
    {
        TransitionUntil=FPlatformTime::Seconds()+.35;
        Gates["Cooker"]->Commit(Kitchen);
        Gates["Wall"]->Commit(Kitchen);
        State->bKitchen=Kitchen;
        Circuit();
        if (Kitchen) Sound("Beacon",Objects["Cooker"]);
    }
}

void ABroadcastDirector::SetDoor(float Alpha)
{
    DoorAlpha=Alpha;
    const FVector Hinge=Closed.GetLocation()+FVector(60.4,0,0);
    const FQuat Delta(FVector::UpVector,FMath::SmoothStep(0.f,1.f,Alpha)*HALF_PI);
    Objects["Door"]->SetActorLocationAndRotation(Hinge+Delta.RotateVector(Closed.GetLocation()-Hinge),
        Delta*Closed.GetRotation(),false,nullptr,ETeleportType::TeleportPhysics);
}

bool ABroadcastDirector::DoorSafe(float Next) const
{
    const APawn* Pawn=GetWorld()->GetFirstPlayerController()->GetPawn();
    if (!Pawn) return false;
    const FVector Hinge=Closed.GetLocation()+FVector(60.4,0,0);
    // Subdivide a slow frame to avoid sweeping the rotating leaf through the player.
    int32 Steps=FMath::CeilToInt(FMath::Abs(Next-DoorAlpha)*90)+1;
    for (int32 I=1;I<=Steps;++I)
    {
        float T=FMath::Lerp(DoorAlpha,Next,float(I)/Steps);
        FVector Tip=Hinge+FVector(-121,0,0).RotateAngleAxis(90*FMath::SmoothStep(0.f,1.f,T),FVector::UpVector);
        FVector P=Pawn->GetActorLocation();
        P.Z=Hinge.Z;
        if (FMath::PointDistToSegment(P,Hinge,Tip)<47.) return false;
    }
    return true;
}

void ABroadcastDirector::Inspect(AActor* Target,const FString& Caption)
{
    Inspecting=MeshOf(Target);
    InspectText=Caption;
    Lift=0;
    InspectAngle=0;
    if (Settings) Sound("Snap",Target,.25f);
    GetWorld()->GetFirstPlayerController()->GetPawn()->GetMovementComponent()->StopMovementImmediately();
    Preview=NewObject<UStaticMeshComponent>(this);
    Preview->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Preview->SetCastShadow(false);
    Preview->SetStaticMesh(Inspecting->GetStaticMesh());
    Preview->RegisterComponent();
    Target->SetActorHiddenInGame(true);
    Target->SetActorEnableCollision(false);
    Focus=nullptr;
}

void ABroadcastDirector::PutBack()
{
    if (!Inspecting) return;
    Inspecting->GetOwner()->SetActorHiddenInGame(false);
    Inspecting->GetOwner()->SetActorEnableCollision(true);
    Preview->DestroyComponent();
    Preview=nullptr;
    Inspecting=nullptr;
}

void ABroadcastDirector::Say(const FString& Text)
{
    Notice=Text;
    NoticeTime=3.4f;
}

void ABroadcastDirector::Checkpoint()
{
    if (bTest && RunMode=="Record") return;
    if (!UGameplayStatics::SaveGameToSlot(State,Slot(bTest,ActorHasTag("Monsoon")),0)) Say(TEXT("Save failed. The current session is still playable."));
    else Say(TEXT("Saved    /    F9 to restore"));
}

void ABroadcastDirector::ReloadPuzzle(bool bResume)
{
    if (!Home && bResume && !UGameplayStatics::DoesSaveGameExist(Slot(bTest,ActorHasTag("Monsoon")),0))
    {
        Say(TEXT("No checkpoint yet. Press F5 to save."));
        return;
    }
    bReloading=true;
    UGameplayStatics::OpenLevel(this,FName(*UGameplayStatics::GetCurrentLevelName(this,true)),true,
                               FinalRoute?(bResume?TEXT("FinalAir?ResumeAir"):TEXT("FinalAir")):
                               WakeRoute?(bResume?TEXT("Wake?ResumeAir"):TEXT("Wake")):(bResume?TEXT("ResumeAir"):TEXT("")));
}

void ABroadcastDirector::Use()
{
    if (!Focus) { if (Settings) Say(TEXT("Move closer and centre the object.")); return; }
    Feedback=1;
    const FName Id=Focus->Role;
    AActor* A=Focus->GetOwner();
    if (Id=="TV")
    {
        State->bPower=!State->bPower;
        Tune();
        Circuit();
        Sound("Snap",A);
        Say(State->bPower ? TEXT("Q   /   Tune the next channel") : TEXT("Signal lost. Changes reverse out of sight."));
    }
    else if (Id=="Switch")
    {
        FName Group=Focus->Circuit;
        if (State->Off.Contains(Group)) State->Off.Remove(Group); else State->Off.Add(Group);
        Circuit();
        Sound("Snap",A);
        Say(Group.ToString()+(State->Off.Contains(Group)?TEXT(" lights off"):TEXT(" lights on")));
    }
    else if (Id=="News") Inspect(A,TEXT("POWER CUTS AGAIN    /    The second channel remembers this table."));
    else if (Id=="Date") Inspect(A,TEXT("23 OCTOBER 1998    /    The repairman circled the day and month."));
    else if (Id=="Radio")
    {
        if (State->Stage==0 && State->bPower && State->Channel==2)
        {
            State->Stage=1;
            Checkpoint();
        }
        Sound(Sounds.Contains("Voice")?FName("Voice"):FName("Beacon"),A);
        Inspect(A,TEXT("A voice in the static    /    Channel three. Check the cooker in the blue kitchen."));
    }
    else if (Id=="Cooker")
    {
        if (State->Stage==1 && State->bPower && State->Channel==3)
        {
            State->Stage=2;
            Checkpoint();
            Sound("Snap",A);
        }
        Inspect(A,State->Stage<2 ? TEXT("A sealed compartment. Listen to the radio, then tune channel three.") :
            TEXT("Spare fuse recovered    /    The panel uses the calendar date, day then month."));
    }
    else if (Id=="Fuse")
    {
        if (State->Stage==2) { bCode=true; Digits.Reset(); NoticeTime=0; }
        else Say(State->Stage<2 ? TEXT("One fuse is missing.") : TEXT("Circuit restored. Bedroom released."));
    }
    else if (Id=="Door")
    {
        if (State->Stage<3) { Sound("Fault",A); Say(TEXT("Magnetic lock   /   Restore the hall circuit.")); }
        else { State->bOpen=!State->bOpen; Sound("Hinge",A); }
    }
    else if (Id=="Bedside")
    {
        if (State->Stage==3)
        {
            State->Stage=4;
            State->Off.Add("BedLamp");
            Circuit();
            Sound("Ring",Objects["Phone"]);
            Checkpoint();
        }
        else Say(TEXT("The telephone is beside the front door."));
    }
    else if (Id=="Phone")
    {
        if (State->Stage==4)
        {
            State->Stage=5;
            State->bPower=false;
            State->Off.Reset();
            Circuit();
            Checkpoint();
            Sound("Beacon",A);
        }
        else Say(State->Stage==5 ? TEXT("The broadcast has ended.") : TEXT("Dead line. No dial tone."));
    }
    else if (Id=="Exit") Say(TEXT("The building is locked down. Look for the television."));
}

void ABroadcastDirector::Input(FKey Key)
{
    if (Key==EKeys::R) { if (Settings && !bTest) Restart=true; else ReloadPuzzle(false); return; }
    if (Settings && State->Stage==5 && Key!=EKeys::F9) return;
    if (Key==EKeys::F9) { ReloadPuzzle(true); return; }
    if (Key==EKeys::F5) { Checkpoint(); return; }
    if (Inspecting)
    {
        if (Key==EKeys::E || Key==EKeys::Q) PutBack();
        return;
    }
    if (bCode)
    {
        if (Key==EKeys::Q || Key==EKeys::E) { bCode=false; return; }
        if (Key==EKeys::BackSpace) { Digits.LeftChopInline(1); return; }
        static const TArray<FKey> Numbers={EKeys::Zero,EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four,
                                        EKeys::Five,EKeys::Six,EKeys::Seven,EKeys::Eight,EKeys::Nine};
        int32 Number=Numbers.IndexOfByKey(Key);
        if (Number<0) return;
        if (Settings) Sound("Snap",Objects["Fuse"],.31f);
        Digits+=FString::FromInt(Number);
        if (Digits.Len()==AccessCode.Len())
        {
            if (Digits==AccessCode)
            {
                bCode=false;
                State->Stage=3;
                Sound("Beacon",Objects["Door"]);
                Checkpoint();
            }
            else
            {
                Digits.Reset();
                Sound("Fault",Objects["Fuse"]);
                Say(TEXT("Incorrect date. Try day and month, two digits each."));
            }
        }
        return;
    }
    if (Key==EKeys::E) Use();
    if (Key==EKeys::Q && Focus && Focus->Role=="TV")
    {
        if (!State->bPower) { Say(TEXT("Turn the set on first.")); return; }
        State->Channel=State->Channel%3+1;
        Tune();
        Circuit();
        Sound("Snap",Objects["TV"]);
        Say(State->Channel==1 ? TEXT("Static   /   The apartment will return to normal.") :
            TEXT("The picture changes things only while you look away."));
    }
}

void ABroadcastDirector::Tick(float Dt)
{
    Super::Tick(Dt);
    auto* PC=GetWorld()->GetFirstPlayerController();
    if (!bArmed || bReloading || !PC || !PC->GetPawn()) return;
    const double Started=FPlatformTime::Seconds();
    auto* Receiver=CastChecked<AReceiverController>(PC);
    TArray<FKey> Events=MoveTemp(Receiver->MenuKeys);
    if (Settings)
    {
        for (FKey K:Events) MenuInput(K);
        if (Menu)
        {
#if !UE_BUILD_SHIPPING
            if (bTest && Home && Signal && RunMode=="Gallery")
            {
                MenuInput(EKeys::Escape);
                Home->Advance(0);
                return;
            }
#endif
            if (bTest && !Home) Test(Dt);
            return;
        }
        if (Restart)
        {
            Fade+=Dt*3;
            if (Fade>=1) ReloadPuzzle(false);
            return;
        }
        if (bReloading) return;
        if (FinalRoute && (Title || Home->EndingBeat()==EFinalBeat::Credits) && PC->WasInputKeyJustPressed(EKeys::X))
        {
            FPlatformMisc::RequestExit(false);
            return;
        }
        Weather(Dt);
        Fade=FMath::Max(0.f,Fade-Dt*1.25f);
        Roll=FMath::Max(0.f,Roll-Dt*3.1f);
        Feedback=FMath::Max(0.f,Feedback-Dt*3.8f);
        if (State->Stage==5) Finish+=Dt;
        if (Title)
        {
#if !UE_BUILD_SHIPPING
            if (bTest && FinalRoute && UGameplayStatics::HasOption(GetWorld()->GetAuthGameMode()->OptionsString,TEXT("AfterCredits")))
            {
                Check(!Menu && Home->EndingBeat()==EFinalBeat::Recovery,TEXT("main menu returned"));
                MenuInput(EKeys::Enter);
                Check(!Title && !Home->Stationary() && PC->GetPawn()->GetActorLocation().X<0,TEXT("new game on landing"));
                UE_LOG(LogTemp,Display,TEXT("DEADAIR END errors=%d newGame=1"),Errors);
                bTest=false;FPlatformMisc::RequestExit(false);
            }
#endif
            if (bTest && !Home) Test(Dt);
            return;
        }
        if (Home) { Home->Advance(Dt); return; }
    }
    NoticeTime-=Dt;
    if (!Busy()) Focus=UApartmentAction::Trace(PC,MaxReach);
    static const TArray<FKey> Keys={EKeys::E,EKeys::Q,EKeys::R,EKeys::F5,EKeys::F9,EKeys::BackSpace,
        EKeys::Zero,EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four,EKeys::Five,EKeys::Six,EKeys::Seven,EKeys::Eight,EKeys::Nine};
    for (FKey Key:Keys) if (PC->WasInputKeyJustPressed(Key)) Input(Key);
    if (bReloading) return;
    if (Inspecting)
    {
        FVector Eye;
        FRotator Look;
        PC->GetPlayerViewPoint(Eye,Look);
        const FBox Box=Preview->GetStaticMesh()->GetBoundingBox();
        Lift=FMath::Min(1.f,Lift+Dt*4);
        const float Scale=(Settings?22.f*FMath::SmoothStep(0.f,1.f,Lift):19.f)/Box.GetSize().GetMax();
        InspectAngle+=Dt*((Settings?0.f:14.f)+85.f*(float(PC->IsInputKeyDown(EKeys::D))-float(PC->IsInputKeyDown(EKeys::A))));
        FRotator Rotation=Look+FRotator(0,InspectAngle,0);
        Preview->SetWorldScale3D(FVector(Scale));
        Preview->SetWorldLocationAndRotation(Eye+Look.Vector()*36+FRotationMatrix(Look).GetUnitAxis(EAxis::Z)*2-Rotation.RotateVector(Box.GetCenter()*Scale),Rotation);
    }
    else Observe(Dt);
    const float Next=FMath::FInterpConstantTo(DoorAlpha,State->bOpen?1.f:0.f,Dt,1.f/FMath::Max(.25f,DoorDuration));
    if (DoorAlpha!=Next)
    {
        if (DoorSafe(Next)) SetDoor(Next);
        else Say(TEXT("Door paused   /   Step clear of the swing."));
    }
    FVector P=PC->GetPawn()->GetActorLocation();
    bool InHall=P.X>550 && P.Y>165 && P.Y<325;
    if (InHall && !bInsideHall && State->Stage==2)
    {
        Sound("Snap",Objects["Fuse"]);
        Say(TEXT("A relay clicks at the fuse panel on the corridor wall."));
    }
    bInsideHall=InHall;
    WorkUS=(FPlatformTime::Seconds()-Started)*1000000;
    if (bTest) Test(Dt);
}
