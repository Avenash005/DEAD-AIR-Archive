#include "Home.h"
#include "Camera/CameraActor.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Camera/CameraComponent.h"
#include "Friends.h"
#include "Ritual.h"
#include "Ending.h"
#include "Components/PointLightComponent.h"
#include "Components/PoseableMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInterface.h"
#include "Broadcast.h"
#include "AudioMixerBlueprintLibrary.h"
#include "Engine/GameViewportClient.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "InputKeyEventArgs.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/FileHelper.h"
#include "UnrealClient.h"
#include "DynamicRHI.h"
#include "RenderTimer.h"
#include "UObject/GarbageCollection.h"

void UHomeOpening::Verify(float Dt)
{
#if !UE_BUILD_SHIPPING
    auto* Player=CastChecked<AApartmentVisitor>(PC->GetPawn());
    auto* View=PC->GetLocalPlayer()->ViewportClient->Viewport;
    const bool Record=D->RunMode=="Record", Route=D->RunMode=="Route" || D->RunMode=="Bare";
    if (Ending && (D->RunMode=="Take" || FParse::Param(FCommandLine::Get(),TEXT("FullFilm")))) FilmEnding();
    static int ResumeStep=0;
    static bool Reload=false;
    auto Check=[this](bool Good,const FString& Label){D->Check(Good,Label);};
    auto End=[this]()
    {
        UE_LOG(LogTemp,Display,TEXT("DEADAIR END errors=%d seated=%d"),D->Errors,int(Seated()));
        D->bTest=false;
        FPlatformMisc::RequestExit(false);
    };
    if (Step==31 && D->RunMode=="Test" && FParse::Param(FCommandLine::Get(),TEXT("CastReel")))
    {
        // Pan to the approach during the existing wait. Restore the fixture before the dinner shot.
        static FRotator Original=PC->GetControlRotation();
        FVector Eye=Player->GetActorLocation()+FVector(0,0,75);
        FVector Goal=CastTeam->People[0].Body->GetComponentLocation()+FVector(0,0,91);
        PC->SetControlRotation(Delay>.34 && !Seated()?(Goal-Eye).Rotation():Original);
    }
    if (CastTeam && CastTeam->Review)
    {
        auto& Team=*CastTeam;
        bool Cost=D->RunMode=="PeopleCosts";
        bool Live=FParse::Param(FCommandLine::Get(),TEXT("WatchCast"));
        int Length=Cost?400:Live?180:18;
        int Shot=Live?int(Age/4)%24:Step/Length;
        int Light=Cost?0:Shot/6;
        int Actor=Cost?-1:Shot%6-1;
        if (Step==0)
        {
            Check(Team.Valid && Team.Human,TEXT("human review enabled"));
            for (int i=0;i<6;++i)
                Check(Team.People[i].Bind.Num()==(i==5?6:24),TEXT("shared cast and hand hierarchies"));
        }
        if (Live && PC->WasInputKeyJustPressed(EKeys::Escape)) {End();return;}
        if (!Live && Shot>=(Cost?9:24)) {Team.Report(); End();return;}
        D->Fade=0;
        if (!Cost || Step==0)
        {
            auto* LightSource=Team.KeyLight;
            LightSource->SetLightColor(Light==3?FLinearColor(.31f,.71f,.95f):Light==2?FLinearColor(1,.42f,.1f):FLinearColor(1,.78f,.61f));
            double Y=Actor<0?0:(Actor-2)*98;
            LightSource->SetWorldLocation(FVector(Light==2?86:215,Y-36,Light==2?2608:2710));
            LightSource->SetIntensity(Light==2?3300:Light==3?23500:58000);
            Team.Camera->SetActorLocationAndRotation(Actor<0?FVector(566,0,2589):FVector(109,Y,2645),FRotator(0,180,0));
            D->Settings->Picture=Light?1:0;
            UpdateSignal();
            if (Light==3) D->Signal->SetScalarParameterValue("Curse",.78f);
        }
        if (Cost)
        {
            auto Full=Team.People[5].Body->GetMaterial(0);
            int Mode=Shot/3==1?2-Shot%3:Shot%3;
            if (Step%Length==0)
            {
                auto* Plain=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Signal4A/Human/M_Cloth.M_Cloth"));
                for (int i=0;i<5;++i)
                {
                    auto* Body=Team.People[i].Body;
                    Body->SetVisibility(Mode!=0);
                    Body->SetMaterial(0,Mode==1?Plain:Full);
                }
            }
            if (Step%Length>79 && RHIGetGPUFrameCycles()) Times.Add(FPlatformTime::ToMilliseconds(RHIGetGPUFrameCycles()));
            if (Step%Length==Length-1 && Times.Num())
            {
                Times.Sort();
                UE_LOG(LogTemp,Display,TEXT("HUMAN cost mode=%d n=%d median=%.4f p95=%.4f"),Mode,Times.Num(),Times[Times.Num()/2],Times[Times.Num()*95/100]);
                Times.Reset();
            }
        }
        else if (!Live && Step%Length==Length-5)
        {
            FString File=FPaths::ProjectSavedDir()/TEXT("Phase2B/Shots")/FString::Printf(TEXT("People%02d.png"),Shot);
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(File),false,false,false);
        }
        ++Step;
        return;
    }
    // Inspect an isolated copy of an actual Walk checkpoint. Keep the saved
    // camera and let the game advance identically for all three pictures.
    if (D->Signal && D->RunMode=="Inspect")
    {
        int Id=0;
        FParse::Value(FCommandLine::Get(),TEXT("RecallBeat="),Id);
        if (Step==0)
        {
            const auto& F=*Facts;
            const bool Matches=(Id==10 && F.WireStory.Beat==ELineBeat::Drawer) ||
                (Id==300 && F.Night==ENight::Questions) ||
                (Id==301 && F.Night==ENight::Dark) ||
                (Id==302 && F.Night==ENight::Dance && F.Lit) ||
                (Id==303 && F.Night==ENight::Storm) ||
                (Id==105 && F.Wake.Beat==EWake::Rise) ||
                (Id==206 && F.Final.Beat==EFinalBeat::Threshold) ||
                (Id==209 && F.Final.Beat==EFinalBeat::Encounter);
            const int Expected=Id>=300?1:Id>=200?5:Id==10?3:4;
            Check(Resuming && Matches && LastStage==Expected,TEXT("restored picture stage and story beat"));
            Check(!D->Settings->Reduced && D->Settings->Warp && D->Settings->Jitter,TEXT("normal motion on restored view"));
        }
        const int Frame=Id==209?61:Id==105?47:Id==10?43:32;
        if (Step==Frame)
        {
            FString File=FPaths::ProjectSavedDir()/TEXT("Phase2B/Shots")/FString::Printf(TEXT("Beat%d.png"),Id);
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(File),false,false,false);
        }
        if (++Step>Frame+6) End();
        return;
    }
    if (Call && (D->RunMode=="Recall" || D->RunMode=="Recover")) {VerifyLine(Dt);return;}
    if (Horror && (D->RunMode=="Study" || (D->RunMode=="Take" || D->RunMode=="Probe"))) {VerifyEcho(Dt);return;}
    const bool Lights=D->Signal && D->RunMode=="LightCosts";
    if (Ritual && !Lights && D->RunMode!="Resolution" && D->RunMode!="Costs" && (Step>=60 || D->RunMode=="Walk" || D->RunMode=="Recover")) {VerifyNight(Dt);return;}
    if (D->RunMode=="Resume")
    {
        if (ResumeStep==0)
        {
            Check(Seated() && Facts->Delivered && Facts->Prep==EPrep::Wrapped,TEXT("restore dinner in new process"));
            if (D->Errors) {End();return;}
            ResumeStep++;
            D->ReloadPuzzle(false);
        }
        else if (ResumeStep==1)
        {
            Check(!Facts->Entered && Facts->Prep==EPrep::Waiting && !Sat,TEXT("restart clears session"));
            if (D->Errors) {End();return;}
            ResumeStep++;
            D->ReloadPuzzle(true);
        }
        else {Check(Seated(),TEXT("checkpoint survives restart"));End();}
        return;
    }
    auto Now=FPlatformTime::Seconds();
    const bool Evening=D->ActorHasTag("Evening");
    if (CastTeam && CastTeam->Studio)
    {
        if (!Step)
        {
            Check(CastTeam->Valid,TEXT("studio rig load"));
            Stamp=Now;
            Step=1;
            Delay=1;
        }
        Delay-=Dt;
        if (Delay>0 || FScreenshotRequest::IsScreenshotRequested()) return;
        if (D->RunMode=="Lineup" && Step>1) {End();return;}
        if (Age>=12.5f) {End();return;}
        FString File=D->RunMode=="Lab"?FString::Printf(TEXT("Lab%04d"),Step):TEXT("Lineup");
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/(D->ActorHasTag("Ritual")?TEXT("Phase2D/Shots"):TEXT("Phase2C/Shots"))/(File+TEXT(".png"))),false,false,false);
        UE_LOG(LogTemp,Display,TEXT("CAST still=%s time=%.4f"),*File,Now-Stamp);
        ++Step;
        Delay=.07f;
        return;
    }
    if (D->Signal && (D->RunMode=="Resolution" || D->RunMode=="Costs" || Lights))
    {
        if (Lights && Age<=.75f) return;
        const bool Bench=Lights || D->RunMode=="Costs";
        const int Heights[]={180,270,360,540};
        // Repeat in reverse to expose thermal and cache drift.
        const int Cases=Lights?6:Bench?20:8;
        const int Span=Bench?240:55;
        int Index=Step/Span, Frame=Step%Span;
        if (Index>=Cases) {End();return;}
        if (!Frame && Lights)
        {
            int Id=0;
            FParse::Value(FCommandLine::Get(),TEXT("RecallBeat="),Id);
            auto* Lamp=Id==206?Ending->Landing:Ritual->Pilot;
            if (Index==0)
            {
                Check(Resuming && Lamp && Lamp->Intensity>0 && (Id==206?
                    Facts->Final.Beat==EFinalBeat::Threshold:Facts->Night==ENight::Dance),
                    TEXT("restored active light for comparison"));
                if (D->Errors) {End();return;}
            }
            CostCase=Index<3?Index:5-Index;
            Lamp->SetVisibility(CostCase!=2);
            Lamp->SetCastShadows(CostCase==0);
            Stamp=Now;
        }
        else if (!Frame)
        {
            D->Strike=10000;
            bool Detail=!Bench && Index>=4;
            Player->SetActorLocation(Detail?FVector(252,311,90):FVector(93,243,90),false,nullptr,ETeleportType::TeleportPhysics);
            PC->SetControlRotation(Detail?FRotator(-41,74,0):FRotator(-9,-17,0));
            ReviewLines=Bench?360:Heights[Index%4];
            CostCase=Bench?(Index>=10?19-Index:Index):-1;
            auto& Post=Player->Eye->PostProcessSettings;
            Post.WeightedBlendables.Array[0].Weight=CostCase==0?0.f:1.f;
            Times.Reset();
            Stamp=FPlatformTime::Seconds();
        }
        if (!Bench && Frame==46)
        {
            FString Id=FString::Printf(TEXT("Lines%d-%d.png"),ReviewLines,Index/4);
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/TEXT("Phase2B/Shots")/Id),false,false,false);
        }
        if (Bench)
        {
            if (Frame>=60)
            {
                UE_LOG(LogTemp,Display,TEXT("SAMPLE pass=%d case=%d ms=%.4f game=%.4f render=%.4f gpu=%.4f"),Index,CostCase,
                    (Now-Stamp)*1000,FPlatformTime::ToMilliseconds(GGameThreadTime),
                    FPlatformTime::ToMilliseconds(GRenderThreadTime),FPlatformTime::ToMilliseconds(RHIGetGPUFrameCycles()));
            }
            Stamp=Now;
        }
        ++Step;
        return;
    }
    if (Evening && (D->RunMode=="Presets" || D->RunMode=="Profiles"))
    {
        if (Delay>0) {Delay-=Dt;return;}
        int Index=Step/2;
        const bool Profiles=D->RunMode=="Profiles";
        const TCHAR* Scenes[]={TEXT("Ordinary"),TEXT("Failure"),TEXT("Lighter"),TEXT("Restored"),TEXT("Blackout"),TEXT("Escape")};
        if (Index>=(Profiles?6:9)) {End();return;}
        if (Step++%2==0)
        {
            D->Strike=10000;
            FVector Spot(93,243,90);
            FRotator Look(-9,-17,0);
            if (Profiles && Index==2) {Spot={209,302,90};Look={-30,58,0};}
            if (Profiles && Index==5) { Spot={290,237,90}; Look={-14,-157,0}; }
            if (!Profiles && Index/3==1) {Spot={252,311,90};Look={-41,74,0};}
            if (!Profiles && Index/3==2) {Spot={345,157,90};Look={-25,-26,0};}
            Player->SetActorLocation(Spot,false,nullptr,ETeleportType::TeleportPhysics);
            PC->SetControlRotation(Look);
            if (Profiles)
            {
                D->LightStudy(Index);
                Remaining=0;
                Facts->Entered=true;
            }
            else
            {
                D->Settings->Picture=Index%3;
                D->ApplyPicture();
            }
            Delay=2;
        }
        else
        {
            FString Name=Profiles?FString(Scenes[Index]):FString::Printf(TEXT("Preset%d-%d"),Index%3,Index/3);
            FString File=FPaths::ProjectSavedDir()/TEXT("Phase2B/Shots")/(Name+TEXT(".png"));
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(File),false,false,false);
            Delay=.45f;
        }
        return;
    }
    if (D->RunMode=="Gallery")
    {
        if (Delay>0) {Delay-=Dt;return;}
        struct Pose {const TCHAR* Name; double X,Y,Pitch,Yaw;};
        const Pose Views[]={
            {TEXT("Living"),93,243,-9,-17},{TEXT("Kitchen"),744,551,-18,-4},
            {TEXT("Table"),209,302,-30,58},{TEXT("Paper"),252,311,-41,74},
            {TEXT("Portrait"),142,362,1,91},{TEXT("TV"),345,157,-25,-26},
            {TEXT("Window"),274,126,-4,-100},{TEXT("Entry"),158,224,-28,-142},
            {TEXT("Bedroom"),713,-90,-18,5},{TEXT("Hall"),606,236,-6,2}};
        int Index=Step/2;
        if (Index>=UE_ARRAY_COUNT(Views))
        {
            if (D->Signal && Step==2*UE_ARRAY_COUNT(Views))
            {
                D->MenuInput(EKeys::Escape);
                D->Row=14;
                FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/TEXT("Phase2B/Shots/Settings.png")),false,false,false);
                ++Step;
                return;
            }
            End();return;
        }
        auto V=Views[Index];
        if (Step++%2==0)
        {
            Player->SetActorLocation(FVector(V.X,V.Y,90),false,nullptr,ETeleportType::TeleportPhysics);
            PC->SetControlRotation(FRotator(V.Pitch,V.Yaw,0));
            Delay=Index?1.1f:2.f;
        }
        else
        {
            FString File=FPaths::ProjectSavedDir()/TEXT("Phase2B/Shots")/(FString(V.Name)+TEXT(".png"));
            FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(File),false,false,false);
            UE_LOG(LogTemp,Display,TEXT("LOOK %s %s %s"),V.Name,*Player->GetActorLocation().ToString(),*PC->GetControlRotation().ToString());
            Delay=.3f;
        }
        return;
    }
    if (Route && Step>=2)
    {
        if (Stamp)
        {
            const double Ms=(Now-Stamp)*1000;
            Times.Add(Ms);
            if (CastTeam && RHIGetGPUFrameCycles())
            {
                CastTeam->GPUMs+=FPlatformTime::ToMilliseconds(RHIGetGPUFrameCycles());
                ++CastTeam->GPUSamples;
            }
            if (Ms>33.33)
                UE_LOG(LogTemp,Display,TEXT("HOME SLOW step=%d ms=%.2f gpuMs=%.2f gcAge=%.3f loading=%d gameMs=%.2f renderMs=%.2f rhiMs=%.2f"),
                    Step,Ms,FPlatformTime::ToMilliseconds(RHIGetGPUFrameCycles()),Now-GetLastGCTime(),int(IsAsyncLoading()),
                    FPlatformTime::ToMilliseconds(GGameThreadTime),FPlatformTime::ToMilliseconds(GRenderThreadTime),
                    FPlatformTime::ToMilliseconds(GRHIThreadTime));
        }
        Stamp=Now;
    }
    if (!Ritual && Record && Step>0 && Step<=35)
    {
        static double Next=0;
        if (Now>=Next && !FScreenshotRequest::IsScreenshotRequested())
        {
            UE_LOG(LogTemp,Display,TEXT("HOME FRAME %.6f"),Now-Stamp);
            FScreenshotRequest::RequestScreenshot(false);
            Next=Now+(CastTeam?.09:.065);
        }
    }
    if (Delay>0) {Delay-=Dt;return;}
    // Supplemental path through both interior openings without changing the pawn transform.
    if (Route && Step==3)
    {
        static int Leg=0;
        static double Started=Now;
        const FVector Path[]={{165,243,90},{640,242,90},{666,429,90},{793,494,90},
                              {666,424,90},{664,241,90},{449,241,90},{160,231,90}};
        if (Leg<UE_ARRAY_COUNT(Path))
        {
            FVector Travel=Path[Leg]-Player->GetActorLocation();
            Travel.Z=0;
            if (Travel.Size()<19 || Now-Started>5)
            {
                Check(Travel.Size()<19 && Player->GetActorLocation().Z>80,
                    FString::Printf(TEXT("kitchen round trip leg %d at %s"),Leg,*Player->GetActorLocation().ToString()));
                ++Leg;
                Started=Now;
            }
            else
            {
                Player->AddMovementInput(Travel.GetSafeNormal());
                PC->SetControlRotation(FMath::RInterpTo(PC->GetControlRotation(),Travel.Rotation(),Dt,7));
            }
            return;
        }
    }
    if (Reload && Step==0)
    {
        Check(Facts->Prep==EPrep::Wrapped && !Props["Hand"]->IsHidden() && Facts->Open,TEXT("midpoint bandage restored"));
        Step=21;
        Reload=false;
    }
    auto Key=[&](FKey K,bool Down=true)
    {
        PC->InputKey(FInputKeyEventArgs(View,INPUTDEVICEID_NONE,K,Down?IE_Pressed:IE_Released,FPlatformTime::Cycles64()));
    };
    auto Shot=[&](FString Name)
    {
        if (!Record && !Route) FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/(Call?TEXT("Phase2F/Shots"):Horror?TEXT("Phase2E/Shots"):CastTeam?(D->ActorHasTag("Ritual")?TEXT("Phase2D/Shots"):TEXT("Phase2C/Shots")):Evening?TEXT("Phase2B/Shots"):TEXT("Phase2A/Shots"))/(Name+TEXT(".png"))),false,false,false);
    };
    auto Aim=[&](FName Id,FVector P,float Z)
    {
        Player->GetCharacterMovement()->StopMovementImmediately();
        Player->SetActorLocation(P,false,nullptr,ETeleportType::TeleportPhysics);
        FVector Goal=Props[Id]->GetActorLocation();
        Goal.Z=Z;
        PC->SetControlRotation((Goal-P-FVector(0,0,75)).Rotation());
    };
    auto Act=[&](FName Id)
    {
        Check(Target==Id,FString::Printf(TEXT("aim %s hit %s"),*Id.ToString(),*Target.ToString()));
        if (Target==Id) Use();
    };
    auto& F=*Facts;
    Delay=Record?.72f:.34f;
    switch (Step++)
    {
    case 0:
        Check(View->GetSizeXY()==FIntPoint(1920,1080),TEXT("1080p"));
        if (CastTeam)
        {
            Check(CastTeam->Valid,TEXT("six skeletal meshes and required bones"));
            if (!CastTeam->Valid) {End();return;}
            auto* Photo=Props["Portrait"]->FindComponentByClass<UStaticMeshComponent>();
            bool Beach=false;
            for (int i=0;i<Photo->GetNumMaterials();++i)
                Beach|=Photo->GetMaterial(i) && Photo->GetMaterial(i)->GetName()==TEXT("M_Beach");
            Check(Beach,TEXT("new group photo mounted"));
            if (!CastTeam->Bare)
            {
                Check(CastTeam->SawCook,TEXT("companion begins cooking"));
                Check(CastTeam->People[1].Action==EFriendAction::Sit && CastTeam->People[2].Action==EFriendAction::Window,TEXT("Ravi seated and Selva at window"));
            }
        }
        Check(!F.Entered && Player->GetActorLocation().X<0 && D->Gates.IsEmpty(),TEXT("landing with observation puzzle disabled"));
        if (Record && !Ritual)
        {
            UGameViewportClient::OnScreenshotCaptured().AddLambda([Evening,Team=CastTeam.IsValid()](int32 W,int32 H,const TArray<FColor>& Pixels){
                static int Frame=0;
                FString File=FPaths::ProjectSavedDir()/(Team?TEXT("Phase2C"):Evening?TEXT("Phase2B"):TEXT("Phase2A"))/FString::Printf(TEXT("Shots/home%04d.bgra"),Frame++);
                FFileHelper::SaveArrayToFile(TArrayView<const uint8>(reinterpret_cast<const uint8*>(Pixels.GetData()),W*H*4),*File);
            });
            Stamp=Now;
            UAudioMixerBlueprintLibrary::StartRecordingOutput(this,50);
        }
        Delay=1.5;
        break;
    case 1: Shot("01-entry"); Key(EKeys::W); Delay=1.65f;break;
    case 2:
        Key(EKeys::W,false);
        Check(F.Entered && Remaining>0,FString::Printf(TEXT("walk through entrance and trigger greeting X=%.1f"),Player->GetActorLocation().X));
        Shot("02-arrival");
        if (!Record)
        {
            D->MenuInput(EKeys::Escape);
            D->MenuInput(EKeys::Right);
            Check(D->Settings->Sensitivity==11,TEXT("gain adjustment"));
            D->MenuInput(EKeys::Left);
            D->Row=5;
            float Before=D->Settings->Gain(true);
            D->MenuInput(EKeys::Left);
            Check(D->Settings->Gain(true)<Before,TEXT("ambience adjustment"));
            D->MenuInput(EKeys::Right);
            D->Row=11;
            D->MenuInput(EKeys::Right);
            Check(!D->Settings->Subtitles,TEXT("subtitle toggle"));
            D->MenuInput(EKeys::Left);
            if (Evening && !Route)
            {
                D->Row=12;
                if (D->Signal)
                {
                    for (int i=14;i<18;++i)
                    {
                        D->Row=i;
                        for (int j=0;j<10;++j) D->MenuInput(EKeys::Left);
                    }
                    D->Row=12;
                }
                int Prior=D->Settings->Picture;
                D->MenuInput(EKeys::Right);
                D->MenuInput(EKeys::Enter);
                auto* Read=Cast<UReceiverSettings>(UGameplayStatics::LoadGameFromSlot(D->SettingsSlot(),0));
                Check(Read && Read->Picture==(Prior+1)%3 && Read->Subtitles && Read->Sensitivity==10,TEXT("picture save and reload with existing controls"));
                D->MenuInput(EKeys::Escape);
                if (D->Signal)
                {
                    Check(Read && !Read->Jitter && !Read->Interference && !Read->Fringe && !Read->Warp,TEXT("four distortion controls persist at zero"));
                    for (int i=14;i<18;++i)
                    {
                        D->Row=i;
                        for (int j=0;j<10;++j) D->MenuInput(EKeys::Right);
                    }
                }
                D->Row=12;
                D->MenuInput(EKeys::Left);
            }
            D->MenuInput(EKeys::Enter);
        }
        break;
    case 3: Aim("Selva",{141,210,90},138);break;
    case 4: Act("Selva");Check(F.Forecast,TEXT("forecast"));break;
    case 5: Shot("03-weather");Aim("Portrait",{155,324,90},167);break;
    case 6: Act("Portrait");Shot("04-photo");Aim("News",{221,303,90},79);break;
    case 7: Act("News");Shot("05-news");Aim("Arun",{323,250,90},133);break;
    case 8:
        Act("Arun");
        if (!Record)
        {
            Aim("TV",{339,118,90},92);
            Step=40;
        }
        else Aim("Stack",{830,603,90},92);
        break;
    case 40:
        Check(Target=="TV",TEXT("television focus"));
        Key(EKeys::E);
        break;
    case 41:
        Key(EKeys::E,false);
        Check(!F.TV,TEXT("E switches ordinary TV off"));
        Act("TV");
        Check(F.TV && !D->State->bKitchen && !D->State->bRadio,TEXT("TV on without reality changes"));
        Aim("Stack",{830,603,90},92);
        Step=9;
        break;
    case 9: Act("Stack");Check(!F.Plates,TEXT("early plates refused"));Aim("Meena",{760,465,90},130);break;
    case 10: Act("Meena");Act("Meena");Check(F.Prep==EPrep::Asked,TEXT("repeat help request"));break;
    case 11:
        if (CastTeam && !CastTeam->Bare) Check(CastTeam->Speaker=="Meena" && CastTeam->SawConversation,TEXT("cook conversation and speaker"));
        Shot("06-kitchen");Aim("Veg",{840,563,90},94);break;
    case 12: Act("Veg");Check(F.Prep==EPrep::Washed,TEXT("rinse"));Aim("Prep",{837,512,90},93);break;
    case 13: Act("Prep");Check(F.Prep==EPrep::Hurt,TEXT("accident"));break;
    case 14: Shot("07-cut");Aim("Door",{663,262,90},138);break;
    case 15: Act("Door");Delay=1.25f;break;
    case 16:
        Check(D->DoorAlpha==1,TEXT("bedroom unlocked"));
        PC->SetControlRotation(FRotator(0,-90,0));Key(EKeys::W);Delay=.96f;break;
    case 17:
        Key(EKeys::W,false);
        if (CastTeam && !CastTeam->Bare) Check(CastTeam->SawFollow,TEXT("companion followed to kitchen threshold"));
        Check(Player->GetActorLocation().Y<120 && Player->GetActorLocation().Z>80,TEXT("walk through bedroom"));
        if (Ritual) Aim("Box",{714,-46,90},70); else Aim("Box",{871,48,90},64);break;
    case 18: Act("Box");Check(F.Prep==EPrep::Dressing,TEXT("retrieve dressing"));break;
    case 19: Shot("08-bandage");Key(EKeys::F);break;
    case 20:
        Key(EKeys::F,false);
        Check(F.Prep==EPrep::Wrapped && !Props["Hand"]->IsHidden(),TEXT("apply with F"));
        if (!Record && !Route && !D->Errors) {Reload=true;D->ReloadPuzzle(true);}
        break;
    case 21:
        if (CastTeam) {CastTeam->Act("Inspect");Step=50;Delay=.7f;break;}
        Aim("Sleep",{750,-139,90},87);Delay=6.3f;break;
    case 50:
        if (!CastTeam->Bare)
        {
            auto& Hand=CastTeam->People[5];
            Check(Hand.Body->IsVisible() && Hand.Pose[Hand.Bones["wrap"]].GetScale3D().X>.95,TEXT("visible bandage bone after restore or application"));
        }
        Shot("Bandage");
        Aim("Sleep",{750,-139,90},87);Step=22;Delay=5.6f;break;
    case 22:
        if (CastTeam && !CastTeam->Bare)
            Check(CastTeam->People[3].Action==EFriendAction::Sleep && CastTeam->ClearedBedroom,TEXT("Arun crossed bedroom threshold and lay down"));
        Check(GuideShown && Remaining>0,TEXT("idle companion guidance"));
        Check(F.SleepTime>=6 && !Props["Sleep"]->IsHidden(),TEXT("Arun in bed"));
        Shot("09-sleep");Aim("Wire",{219,301,90},82);break;
    case 23: Act("Wire");Check(F.Cable,TEXT("collect charger"));Aim("Ravi",{249,198,90},68);break;
    case 24: Act("Ravi");Check(F.Delivered,TEXT("return charger"));break;
    case 25: Shot("10-return");Aim("Stack",{823,589,90},93);break;
    case 26: Act("Stack");Check(F.Plates,TEXT("collect plates"));break;
    case 27: Shot("11-plates");Aim("Mat",{228,254,90},2);break;
    case 28: Act("Mat");Check(F.Served,TEXT("set dinner"));break;
    case 29:
        if (CastTeam && Record) {PC->SetControlRotation(FRotator(-15,0,0));}
        Delay=1;break;
    case 30: Shot("12-gather");Delay=4;break;
    case 31:
        if (CastTeam && !CastTeam->Bare)
        {
            Check(CastTeam->ClearedKitchen && CastTeam->SawWalk && CastTeam->People[0].Action==EFriendAction::Eat &&
                CastTeam->People[1].Action==EFriendAction::Eat && CastTeam->People[2].Action==EFriendAction::Eat,TEXT("three eating after kitchen walk"));
            if (D->RunMode=="Test") Check(!CastTeam->Obstructions,TEXT("clear character capsule sweeps"));
        }
        Check(Seated() && Sat && !Props["Meal3"]->IsHidden() && !Props["MeenaSeat"]->IsHidden(),TEXT("four seated places"));
        Shot("13-dinner");break;
    case 32: case 33: case 34: break;
    case 35:
        if (Ritual) { Step=60; Delay=0; break; }
        if (CastTeam) CastTeam->Report();
        if (Record)
        {
            UAudioMixerBlueprintLibrary::StopRecordingOutput(this,EAudioRecordingExportType::WavFile,CastTeam?TEXT("Kootam"):Evening?TEXT("Marina"):TEXT("Home"),TEXT(""));
            Delay=2;
        }
        if (Route)
        {
            Times.Sort();
            double Sum=0;
            for (double Ms:Times) Sum+=Ms;
            int N=Times.Num();
            int Tail=FMath::Max(1,FMath::CeilToInt(N*.01f));
            double Slow=0;
            for (int I=N-Tail;I<N;++I) Slow+=Times[I];
            UE_LOG(LogTemp,Display,TEXT("HOME DETAIL medianMs=%.3f low1=%.2f"),Times[N/2],1000*Tail/Slow);
            UE_LOG(LogTemp,Display,TEXT("HOME ROUTE n=%d fps=%.2f p95=%.2f p99=%.2f max=%.2f"),N,1000*N/Sum,Times[N*95/100],Times[N*99/100],Times.Last());
        }
        break;
    default: End();break;
    }
#endif
}
