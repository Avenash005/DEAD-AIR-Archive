#include "Broadcast.h"
#include "Home.h"
#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "InputKeyEventArgs.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundWave.h"

bool AReceiverController::InputKey(const FInputKeyEventArgs& Event)
{
    if (Event.Key==EKeys::MouseX) Pending.X+=Event.AmountDepressed;
    if (Event.Key==EKeys::MouseY) Pending.Y+=Event.AmountDepressed;
    if (Event.Event==IE_Pressed || Event.Event==IE_Repeat)
    {
        FKey K=Event.Key;
        if (K==EKeys::Left || K==EKeys::Right || K==EKeys::Up || K==EKeys::Down ||
            (Event.Event==IE_Pressed && (K==EKeys::Escape || K==EKeys::Enter || K==EKeys::P)))
            MenuKeys.Add(K);
    }
    return Super::InputKey(Event);
}

FString ABroadcastDirector::SettingsSlot() const
{
    return bTest?TEXT("Monsoon_QA"):TEXT("Monsoon_Preferences");
}

void ABroadcastDirector::SetMenu(bool Open)
{
    // Discard paused motion before the pawn resumes ticking.
    CastChecked<AReceiverController>(GetWorld()->GetFirstPlayerController())->Pending=FVector2D::ZeroVector;
    Menu=Open;
    Row=0;
    UGameplayStatics::SetGamePaused(this,Open);
    if (!Open && !UGameplayStatics::SaveGameToSlot(Settings,SettingsSlot(),0))
        Say(TEXT("Settings could not be saved."));
}

void ABroadcastDirector::MenuInput(FKey Key)
{
    if (Key==EKeys::Escape || Key==EKeys::P) { SetMenu(!Menu); return; }
    if (!Menu)
    {
        if (FinalRoute && Home && Home->EndingBeat()==EFinalBeat::Credits && Home->EndingTime()>1)
        {
            if (Key==EKeys::Enter)
            {
                bReloading=true;
                UGameplayStatics::OpenLevel(this,FName(*UGameplayStatics::GetCurrentLevelName(this,true)),true,TEXT("FinalAir?AfterCredits"));
            }
            return;
        }
        if (Title && Key==EKeys::Enter)
        {
            Title=false;
            Fade=1;
            Sound("Snap",Objects["TV"]);
            if (!Home) Say(TEXT("Power has returned. The set in the corner is still warm."));
        }
        return;
    }
    if (Key==EKeys::Enter) { SetMenu(false); return; }
    if (Key==EKeys::Down || Key==EKeys::Up)
    {
        int Count=Signal?18:ActorHasTag("Echo")?14:ActorHasTag("Evening")?13:Home?12:11;
        Row=(Row+(Key==EKeys::Down?1:Count-1))%Count;
        return;
    }
    const int Dir=Key==EKeys::Right?1:-1;
    auto Adjust=[Dir](int& V,int Step=5,int Low=0,int High=100){V=FMath::Clamp(V+Step*Dir,Low,High);};
    auto& S=*Settings;
    switch (Row)
    {
        case 0: Adjust(S.Sensitivity,1,1,50); break;
        case 1: S.Smooth=!S.Smooth; break;
        case 2: Adjust(S.Fov,2,70,110); break;
        case 3: S.Reduced=!S.Reduced; break;
        case 4: Adjust(S.Master); break;
        case 5: Adjust(S.Ambience); break;
        case 6: Adjust(S.Effects); break;
        case 7: Adjust(S.Dialogue); break;
        case 8: S.Dense=!S.Dense; break;
        case 9: S.Shadows=!S.Shadows; break;
        case 10: S.Detail=!S.Detail; break;
        case 11: S.Subtitles=!S.Subtitles; break;
        case 13: Adjust(S.Scares);break;
        case 14: Adjust(S.Jitter,10);break;
        case 15: Adjust(S.Interference,10);break;
        case 16: Adjust(S.Fringe,10);break;
        case 17: Adjust(S.Warp,10);break;
        case 12: S.Picture=(S.Picture+3+Dir)%3;break;
    }
    ApplySettings();
}

void ABroadcastDirector::ApplySettings()
{
    if (ActorHasTag("Evening")) ApplyPicture();
    auto* PC=GetWorld()->GetFirstPlayerController();
    if (auto* Player=Cast<AApartmentVisitor>(PC->GetPawn()))
    {
        Player->Eye->SetFieldOfView(Settings->Fov);
        Player->Eye->PostProcessSettings.bOverride_MotionBlurAmount=true;
        Player->Eye->PostProcessSettings.MotionBlurAmount=0;
    }
    Hiss->SetVolumeMultiplier(.36f*Settings->Gain());
    for (auto Item:OneShots)
        if (auto* A=Item.Key.Get()) A->SetVolumeMultiplier(FMath::Abs(Item.Value)*Settings->Gain(false,Item.Value<0));
    for (const auto& Part:Pieces)
        if (Part.Kind==2 || Part.Kind==4)
            Part.Actor->SetActorHiddenInGame(Part.Kind==2?!Settings->Dense:!Settings->Detail);
    if (auto* Shadows=IConsoleManager::Get().FindConsoleVariable(TEXT("r.ShadowQuality")))
        Shadows->Set(Settings->Shadows?5:2,ECVF_SetByCode);
}

void ABroadcastDirector::Tune()
{
    if (!Settings) return;
    Roll=1;
    Sound("Tune",Objects["TV"],.37f);
}

void ABroadcastDirector::InitStorm()
{
    const FName Kinds[]={"Bead","RainA","RainB","Palm","Detail","Curtain","Spinning"};
    for (TActorIterator<AActor> It(GetWorld());It;++It)
        for (int32 K=0;K<UE_ARRAY_COUNT(Kinds);++K)
            if (It->ActorHasTag(Kinds[K])) Pieces.Add({*It,It->GetActorTransform(),K});
    auto Layer=[this](FName Id,FVector P,float Gain,float Radius,float Filter)
    {
        auto* A=NewObject<UAudioComponent>(this);
        A->bAutoActivate=false;
        A->bAutoDestroy=false;
        A->RegisterComponent();
        A->SetWorldLocation(P);
        if (Radius>0)
        {
            A->bOverrideAttenuation=true;
            auto& Att=A->AttenuationOverrides;
            Att.bAttenuate=true;
            Att.bSpatialize=true;
            Att.AttenuationShapeExtents=FVector(54,0,0);
            Att.FalloffDistance=Radius;
        }
        else A->bAllowSpatialization=false;
        A->SetLowPassFilterEnabled(true);
        A->SetLowPassFilterFrequency(Filter);
        USoundWave* Wave=Sounds.FindChecked(Id);
        Wave->bLooping=true;
        A->SetSound(Wave);
        A->SetVolumeMultiplier(0.001f);
        A->Play(Layers.Num()*.47f);
        Layers.Add({A,Gain,Id});
    };
    Layer("Downpour",FVector::ZeroVector,.78f,0,3500);
    Layer("Wind",FVector::ZeroVector,.24f,0,1100);
    Layer("Roof",FVector(487,218,330),.35f,1040,1400);
    Layer("Drip",FVector(878,639,132),.52f,433,4800);
    Layer("Ballast",FVector(528,397,244),.065f,344,1800);
    Layer("Fan",FVector(262,237,274),.155f,460,1120);
    Layer("Fan",FVector(786,-25,274),.124f,378,950);
    for (FVector P:{FVector(237,-23,158),FVector(701,-234,158),FVector(702,716,158),FVector(1034,245,158)})
    {
        Layer("Pane",P,.82f,350,6700);
        auto* L=NewObject<UPointLightComponent>(this);
        L->SetCastShadows(false);
        L->SetLightColor(FLinearColor(.49f,.71f,1.f));
        L->SetAttenuationRadius(1350);
        L->SetIntensity(0);
        L->RegisterComponent();
        L->SetWorldLocation(P+FVector(0,0,90));
        Flashes.Add(L);
    }
    UE_LOG(LogTemp,Display,TEXT("MONSOON layers=%d pieces=%d"),Layers.Num(),Pieces.Num());
}

void ABroadcastDirector::Weather(float Dt)
{
    StormTime+=Dt;
    float T=StormTime;
    float Gust=.78f+.15f*FMath::Sin(T*.63f)+.07f*FMath::Sin(T*1.73f);
    if (T>=Strike)
    {
        NearStrike=!NearStrike;
        Flash=Settings->Reduced || (WakeRoute && LineQuiet)?0.f:.58f;
        Thunder=T+(NearStrike?1.16f:3.72f);
        Strike=T+(NearStrike?13.3f:17.7f);
        UE_LOG(LogTemp,Display,TEXT("MONSOON lightning %.3f delay=%.2f"),T,Thunder-T);
    }
    if (LineQuiet) Thunder=-1;
    if (Thunder>0 && T>=Thunder)
    {
        if (RoomGain>.95f) Sound(NearStrike?FName("Near"):FName("Far"),Objects[NearStrike?"Living":"Hall"],NearStrike?.86f:.64f);
        UE_LOG(LogTemp,Display,TEXT("MONSOON thunder %.3f"),T);
        Thunder=-1;
    }
    Flash=Settings->Reduced?0:FMath::Max(0.f,Flash-Dt);
    float Pulse=FMath::Min(1.f,(.58f-Flash)*12)*FMath::Square(Flash/.58f);
    for (auto* L:Flashes) L->SetIntensity(FinalRoute && Home->EndingBeat()!=EFinalBeat::Recovery?0:RoomGain*(19.f*Gust+(ActorHasTag("Evening")?920.f:1800.f)*Pulse));
    Delay+=Dt*(.65f+.5f*Gust);
    for (const auto& Part:Pieces)
    {
        int K=Part.Kind;
        if (K==4 || (K==2 && !Settings->Dense)) continue;
        auto M=Part.Home;
        if (K==5)
        {
            M.AddToTranslation(M.TransformVectorNoScale(FVector(Gust*1.65*FMath::Sin(T*1.42+M.GetLocation().X),0,0)));
        }
        else if (K==6 && Outage) continue;
        else if (K==6) M.ConcatenateRotation(FQuat(FVector::UpVector,T*2.8));
        else if (K==3)
            M.ConcatenateRotation(FQuat(FVector::ForwardVector,.015*Gust*FMath::Sin(T*1.68f+float(M.GetLocation().X))));
        else
        {
            float Z=K==0?FMath::Fmod(Delay*9,145.f):FMath::Fmod(Delay*(K==1?518:674),320.f);
            // Concentrate the outer sheets around the opening and stagger adjacent windows.
            float Phase=float(M.GetLocation().X+M.GetLocation().Y)*.013f;
            if (K) M.SetScale3D(FVector(1,K==1?.64:.84,1));
            M.AddToTranslation(M.TransformVectorNoScale(FVector(0,K?34*FMath::Sin(1.3f*T+K+Phase):0,-Z)));
        }
        Part.Actor->SetActorTransform(M);
    }
    Duck=FMath::Max(0.f,Duck-Dt);
    for (auto L:Layers)
    {
        float Target=RoomGain*L.Gain*Settings->Gain(true)*FMath::Min(T,1.f);
        if (L.Id=="Ballast" && State->Off.Contains("Living")) Target=0;
        if (L.Id=="Downpour" || L.Id=="Pane" || L.Id=="Wind" || L.Id=="Roof")
            Target*=Gust*(1.f-.46f*FMath::Min(Duck*3,1.f));
        if (Outage && (L.Id=="Fan" || L.Id=="Ballast")) Target=0;
        L.Audio->SetVolumeMultiplier((Outage && Target==0)?0:FMath::FInterpTo(L.Audio->VolumeMultiplier,Target,Dt,8));
    }
    OneShots.RemoveAll([](const auto& Item){return !Item.Key.IsValid();});
    APawn* Pawn=GetWorld()->GetFirstPlayerController()->GetPawn();
    Foot-=Dt;
    if (!LineQuiet && RoomGain>.9f && !Busy() && Pawn->GetVelocity().Size2D()>85 && Foot<=0)
    {
        LeftFoot=!LeftFoot;
        Sound(LeftFoot?FName("Sole"):FName("Heel"),Pawn,.48f);
        Foot=.42f;
    }
}
