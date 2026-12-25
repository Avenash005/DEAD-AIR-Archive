#include "Ending.h"
#include "Broadcast.h"
#include "Friends.h"
#include "Horror.h"
#include "LineStory.h"
#include "Ritual.h"
#include "AudioMixerBlueprintLibrary.h"
#include "Camera/CameraActor.h"
#include "Components/AudioComponent.h"
#include "Components/BoxComponent.h"
#include "Components/DynamicMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/PoseableMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/GameViewportClient.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "InputKeyEventArgs.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/FileHelper.h"
#include "UnrealClient.h"

void UHomeOpening::FilmEnding()
{
#if !UE_BUILD_SHIPPING
    if (FilmFrame<0) return;
    const bool Full=D->RunMode=="Walk";
    const double Now=FPlatformTime::Seconds();
    if (!FilmStart)
    {
        FilmStart=Now;
        UAudioMixerBlueprintLibrary::StartRecordingOutput(this,Full?670:95);
        UGameViewportClient::OnScreenshotCaptured().AddLambda([Full](int32 W,int32 Height,const TArray<FColor>& Pixels)
        {
            static int Frame=0;
            TArray<FColor> Small;
            Small.SetNumUninitialized((W/3)*(Height/3));
            for (int Y=0;Y<Height/3;++Y) for (int X=0;X<W/3;++X) Small[Y*(W/3)+X]=Pixels[3*Y*W+3*X];
            FString File=FPaths::ProjectSavedDir()/TEXT("Phase2H/Shots")/FString::Printf(TEXT("%s%04d.bgra"),Full?TEXT("Full"):TEXT("View"),Frame++);
            FFileHelper::SaveArrayToFile(TArrayView<const uint8>(reinterpret_cast<const uint8*>(Small.GetData()),Small.Num()*4),*File);
        });
    }
    if (Facts->Final.Complete && Facts->Final.Time>3)
    {
        UAudioMixerBlueprintLibrary::StopRecordingOutput(this,EAudioRecordingExportType::WavFile,Full?TEXT("FullAir"):TEXT("FinalAir"),TEXT(""));
        FilmFrame=-1;
    }
    else if (FilmFrame<(Full?9400:2100) && Now>=FilmNext && !FScreenshotRequest::IsScreenshotRequested())
    {
        UE_LOG(LogTemp,Display,TEXT("OSAI frame=%d t=%.6f"),FilmFrame++,Now-FilmStart);
        FScreenshotRequest::RequestScreenshot(false);
        FilmNext=Now+(Full?.065:.041);
    }
#endif
}

bool UHomeOpening::VerifyEnding(float Dt)
{
#if !UE_BUILD_SHIPPING
    using BeatType=EFinalBeat;
    auto& F=*Facts;
    auto& S=F.Final;
    auto V=S.Beat;
    auto T=S.Time;
    auto& Scene=*Ending;
    auto* Pawn=CastChecked<AApartmentVisitor>(PC->GetPawn());
    FVector P=Pawn->GetActorLocation();
    bool Probe=D->RunMode=="Probe";
    auto Test=[&](bool Good,FString Label)
    {
        if (Observed.Contains(Label)) return;
        Observed.Add(Label);
        D->Check(Good,Label);
    };
    auto Stop=[&]()
    {
        UE_LOG(LogTemp,Display,TEXT("DEADAIR END errors=%d final=%d"),D->Errors,int(V));
        D->bTest=false;FPlatformMisc::RequestExit(false);
    };
    auto Aim=[&](FVector Goal)
    {
        PC->SetControlRotation(FMath::RInterpTo(PC->GetControlRotation(),(Goal-P-FVector(0,0,80)).Rotation(),Dt,6));
    };
    auto Go=[&](FVector Point)
    {
        FVector Delta=Point-P;
        if (Delta.Size2D()>9) Pawn->AddMovementInput(Delta.GetSafeNormal2D(),FMath::Min(1.,Delta.Size2D()/48));
    };
    auto Shot=[&](FString Id)
    {
        if (!Probe || Observed.Contains(Id) || FScreenshotRequest::IsScreenshotRequested()) return;
        Observed.Add(Id);
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/TEXT("Phase2H/Shots")/(Id+TEXT(".png"))),false,false,false);
    };
    auto Strike=[&]()
    {
        if (Release.IsValid()) return;
        PC->InputKey(FInputKeyEventArgs(PC->GetLocalPlayer()->ViewportClient->Viewport,INPUTDEVICEID_NONE,EKeys::F,IE_Pressed,FPlatformTime::Cycles64()));
        Release=EKeys::F;
    };
    if (Release.IsValid())
    {
        PC->InputKey(FInputKeyEventArgs(PC->GetLocalPlayer()->ViewportClient->Viewport,INPUTDEVICEID_NONE,Release,IE_Released,FPlatformTime::Cycles64()));
        Release=FKey();
    }
    if (T>28) {D->Check(false,FString::Printf(TEXT("ending timeout %d %s"),int(V),*P.ToString()));Stop();return true;}
    if (V==BeatType::Recovery)
    {
        Test(F.Marks==7 && Props["Face3"]->IsHidden() && Props["Face4"]->IsHidden() && F.Warning &&
            F.WireStory.Empty && Props["Exit"]->GetActorEnableCollision() && Props["KitchenTool"]->GetActorLocation().Z<4 &&
            !D->Outage && Call->SoundMode==2,TEXT("only Mani Ravi Selva lost before approach"));
        Aim(Probe?FVector(130,245,100):FVector(670,275,126));
        if (Probe && T<.17) Pawn->SetActorLocation({546,245,90});
        if (T>1.6) Go({670,250,90});
        return true;
    }
    bool Dark=true;
    for (auto* Light:Ritual->Lamps) Dark&=!Light->IsVisible();
    for (auto* Light:D->Flashes) Dark&=Light->Intensity==0;
    bool Invariant=Dark && D->Outage && !Call->SoundMode && Ritual->Glow->Intensity==0 && !Ritual->Carrier->VolumeMultiplier &&
        F.Marks==(V>=BeatType::Reveal?15:7) && F.Warning && F.WireStory.Empty && F.Echo.Active.IsNone() &&
        !Horror->Pick() && F.Lighter && Scene.Barrier && Scene.Barrier->GetCollisionResponseToChannel(ECC_Pawn)==ECR_Block &&
        Scene.Figures.Num()==4 && P.X>0 && (F.Final.Complete==(V==BeatType::Credits));
    if (!Invariant) Test(false,FString::Printf(TEXT("ending invariant %d"),int(V)));
    if (D->RunMode=="Recall" || D->RunMode=="Recover")
    {
        if (Age<.085) return true;
        int Id=217;
        if (D->RunMode=="Recall") FParse::Value(FCommandLine::Get(),TEXT("RecallBeat="),Id);
        Test(Resuming && F.Echo.Seed==4071 && F.Echo.Counts.Num() && F.Marks==15-(Id==201?8:0),TEXT("final history and marks restored"));
        Test(int(V)==Id-200 || (Id==207 && V==BeatType::Silence) || (Id==210 && V==BeatType::Flight),TEXT("resume at saved ending beat"));
        Test(Scene.Held()==Stationary() && (Scene.Camera!=nullptr)==(V>=BeatType::Flight) &&
            (Scene.Aperture>0)==(V>=BeatType::Opening && V<=BeatType::Slam),TEXT("reconstructed controls door camera"));
        Stop();return true;
    }
    switch (V)
    {
    case BeatType::Blackout:
        if (T>.3) {Shot("21-Blackout");Test(D->Fade==1 && !F.Lit && Dark && D->RoomGain==0,TEXT("approach cuts ordinary sources"));}
        if (T>.36 && T<.45 && !Observed.Contains("early")) {Observed.Add("early");Strike();}
        if (T>1.15) Test(!F.Lit && F.Marks==7,TEXT("early strike blocked"));
        if (T>2.45 && !F.Lit) Strike();
        break;
    case BeatType::Reveal:
        // Hold the familiar shirt and face first. Look down far enough to see the empty floor.
        if (Probe || D->RunMode=="Take")
        {
            if (!Probe || T>1.2) Aim({670,275,T<2.9?182.:48.});
            if (T>2.02 && T<2.39) Shot("22a-Face");
            if (T>3.66) Shot("22b-Floor");
        }
        else Aim({670,275,142});
        if (T>2.6)
        {
            Shot("22-Arun");
            Test(!Props["Face0"]->IsHidden() && !Props["Face1"]->IsHidden() && !Props["Face2"]->IsHidden() &&
                !Props["Face3"]->IsHidden() && Props["Face4"]->IsHidden() && Ritual->Pilot->Intensity>0 &&
                CastTeam->People[3].Body->GetComponentLocation().Z==53,TEXT("suspended Arun four marks and lighter"));
        }
        break;
    case BeatType::Alone:
        if (Probe)
        {
            if (T<.22) Pawn->SetActorLocation({154,344,90});
            if (T<2.4) {Aim(Props["Portrait"]->GetActorLocation());if (T>1.8) Shot("23-Four");break;}
        }
        if (D->RunMode=="Take" && T<=1.35) Aim({670,275,173});
        else if (D->RunMode=="Take" && P.X>562)
        {
            // Pass along the bedroom side of the passage, clear of Arun's hand.
            Go(P.X>758?FVector(735,207,90):FVector(537,213,90));
            Aim({522,234,131});
        }
        else if (T>1) {Go({336,244,90});Aim({386,190,49});}
        break;
    case BeatType::Rattle:
        Aim({386,190,90});
        if (T>1.58) {Shot("24-Rattle");Test(!Props["Meal3"]->GetActorEnableCollision() && !Props["Shards"]->IsHidden(),TEXT("protected damage and nonblocking disturbance"));}
        break;
    case BeatType::Opening:
        Aim({4,123,118});
        if (T>1.76) {Shot("25-Opening");Test(Scene.Aperture>0 && Scene.Aperture<1 && Scene.Landing->Intensity>0 && Dark,TEXT("only the landing illuminates apartment"));}
        break;
    case BeatType::Threshold:
        Aim({4,123,115});
        if (T>.71) {Shot("26-Threshold");Test(!Stationary() && Scene.Aperture==1 && Prompt.IsEmpty(),TEXT("free approach without objective"));}
        if (T>1.4) Go({0,123,90});
        break;
    case BeatType::Slam:
        if (T>.18) {Shot("27-Slam");Test(P.X>39 && Scene.Aperture<1 && Stationary(),TEXT("slam outside player capsule"));}
        break;
    case BeatType::Silence:
        if (T>1.7)
        {
            bool Silent=true;
            for (auto* A:Horror->Voices) Silent&=!A->IsPlaying();
            for (auto L:D->Layers) Silent&=L.Audio->VolumeMultiplier==0;
            Shot("28-Silence");
            Test(Silent && !F.Lit && D->Fade==1 && !Scene.Landing->Intensity,TEXT("silence and entrance sealed"));
        }
        if (T>4.18 && !F.Lit) Strike();
        if (F.Lit && Ritual->Flick<.32f) Shot("29-Strike");
        break;
    case BeatType::Encounter:
        if (T>.11) Shot("29a-Lit");
        if (T>.56) {Shot("30-Figure");Test(Scene.Figures[0]->IsVisible() && F.Lit,TEXT("single encounter after relight"));}
        if (T>2.79) Shot("31-Breath");
        break;
    case BeatType::Extinguished:
        Shot("32-Out");
        Test(!F.Lit && !Ritual->Pilot->Intensity && D->Fade==1,TEXT("flame extinguished"));
        break;
    case BeatType::Flight:
        if (T>.42) Shot("33-Window");
        if (T>.97) {Shot("34-Outside");Test(Scene.Camera->GetActorLocation().Y<0 && (!Probe || D->Settings->Reduced),TEXT("forced through living room window"));}
        break;
    case BeatType::Street:
        if (T>2.35) {Shot("35-Street");Test((CastTeam->Human?(CastTeam->People[2].Body->ComponentHasTag("Resident") && CastTeam->People[2].Body->IsVisible()):Scene.Figures[3]->IsVisible()) && CastTeam->People[4].Body->IsVisible(),TEXT("residents and Karthik below"));}
        if (T>4.52) Shot("36-Neighbours");
        if (T>7.3) Shot("37-Tilt");
        break;
    case BeatType::Balcony:
        Shot("38-Balcony");Test(Scene.Figures[0]->IsVisible(),TEXT("figure returns on balcony"));break;
    case BeatType::Departure:
        if (T>1.34) Shot("39-Turn");
        if (T>3.91) {Shot("40-Gone");Test(Scene.Figures[0]->GetComponentLocation().Y>0,TEXT("figure returns inside"));}
        break;
    case BeatType::Snow: if (T>.5) Shot("41-Snow");break;
    case BeatType::EndTitle: if (T>1.3) Shot("42-Title");break;
    case BeatType::Credits:
        if (T>1.7) Shot("43-Credits");
        if (T>4.2)
        {
            auto* Saved=Cast<UHomeSave>(UGameplayStatics::LoadGameFromSlot(Slot(),0));
            Test(Saved && Saved->Final.Complete && Saved->Final.Beat==BeatType::Credits,TEXT("completed credits saved"));
            UE_LOG(LogTemp,Display,TEXT("FINAL throughCredits=%.3f peakVoices=%d errors=%d"),Age,Horror->Peak,D->Errors);
            if (D->Errors) {Stop();return true;}
            if (Probe || D->RunMode=="Take") D->MenuInput(EKeys::Enter);
            else {Delay=0;return false;}
        }
        break;
    default:break;
    }
#endif
    return true;
}
