#include "Horror.h"
#include "Broadcast.h"
#include "Ritual.h"
#include "AudioMixerBlueprintLibrary.h"
#include "Components/AudioComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/GameViewportClient.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "InputKeyEventArgs.h"
#include "Misc/FileHelper.h"
#include "UnrealClient.h"

bool UHomeOpening::VerifyEcho(float Dt)
{
#if !UE_BUILD_SHIPPING
    auto& R=*Horror;
    auto& Q=Facts->Echo;
    if (D->RunMode=="Study") {R.Study(Dt);return true;}
    using Stage=ERespite;

    bool Film=!Ending && D->RunMode=="Take";
    bool Stills=D->RunMode=="Test";
    auto* Pawn=CastChecked<AApartmentVisitor>(PC->GetPawn());
    auto Test=[&](bool Good,FString What)
    {
        if (Observed.Contains(What)) return;
        Observed.Add(What);
        D->Check(Good,What);
    };
    auto Shot=[&](FString Name)
    {
        if (!Stills || Observed.Contains(Name) || FScreenshotRequest::IsScreenshotRequested()) return;
        Observed.Add(Name);
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/(Call?TEXT("Phase2F/Shots"):TEXT("Phase2E/Shots"))/(Name+TEXT(".png"))),false,false,false);
    };
    auto Aim=[&](FVector P,float Speed=5)
    {
        FVector Eye;FRotator Rot;
        PC->GetPlayerViewPoint(Eye,Rot);
        PC->SetControlRotation(FMath::RInterpTo(PC->GetControlRotation(),(P-Eye).Rotation(),Dt,Speed));
    };
    auto Key=[&](EInputEvent Event)
    {
        PC->InputKey(FInputKeyEventArgs(PC->GetLocalPlayer()->ViewportClient->Viewport,INPUTDEVICEID_NONE,EKeys::E,Event,FPlatformTime::Cycles64()));
        Release=Event==IE_Pressed?EKeys::E:FKey();
    };
    if (Release.IsValid() && (!Ending || Facts->Wake.Beat!=EWake::Still)) Key(IE_Released);
    double Now=FPlatformTime::Seconds();
    if (Film && !FilmStart)
    {
        FilmStart=Now;
        NightStamp=Now;
        UAudioMixerBlueprintLibrary::StartRecordingOutput(this,Wake?110:60);
        UGameViewportClient::OnScreenshotCaptured().AddLambda([LineMap=Call.IsValid(),Awake=Wake.IsValid()](int32 W,int32 Height,const TArray<FColor>& Pixels)
        {
            static int Frame=0;
            TArray<FColor> Small;
            const int Scale=LineMap?3:2;
            Small.SetNumUninitialized((W/Scale)*(Height/Scale));
            for (int Y=0;Y<Height/Scale;++Y) for (int X=0;X<W/Scale;++X)
                Small[Y*(W/Scale)+X]=Pixels[Scale*Y*W+Scale*X];
            FString File=FPaths::ProjectSavedDir()/(Awake?TEXT("Phase2G/Shots"):LineMap?TEXT("Phase2F/Shots"):TEXT("Phase2E/Shots"))/FString::Printf(TEXT("View%04d.bgra"),Frame++);
            FFileHelper::SaveArrayToFile(TArrayView<const uint8>(reinterpret_cast<const uint8*>(Small.GetData()),Small.Num()*4),*File);
        });
    }
    if (Film && FilmFrame>=0 && Now>NightStamp)
    {
        EchoFrames.Add(1000*(Now-NightStamp));
        NightStamp=Now;
    }
    if (Film && FilmFrame>=0 && FilmFrame<(Wake?2200:Call?880:1200) && Now>=FilmNext && !FScreenshotRequest::IsScreenshotRequested())
    {
        UE_LOG(LogTemp,Display,TEXT("OSAI frame=%d t=%.6f"),FilmFrame++,Now-FilmStart);
        FScreenshotRequest::RequestScreenshot(false);
        FilmNext=Now+(Wake?.045:Call?.065:.051);
    }
    if (Call && (D->RunMode=="Probe" || D->RunMode=="Take" || Film || (Q.Stage==Stage::Office && Q.Time>=4))) return VerifyLine(Dt);
    auto Done=[&]()
    {
        UE_LOG(LogTemp,Display,TEXT("DEADAIR END errors=%d echo=%d"),D->Errors,int(Q.Stage));
        D->bTest=false;
        FPlatformMisc::RequestExit(false);
    };
    if (Q.Clock>158 || Age>335)
    {
        Test(false,FString::Printf(TEXT("echo timeout step=%d at=%s focus=%s"),EchoCase,*R.Here().ToString(),*Target.ToString()));
        Done();return true;
    }
    auto Go=[&](FVector Goal)
    {
        FVector Delta=Goal-R.Here();
        if (Delta.Size2D()<19) {++EchoCase;return;}
        Pawn->AddMovementInput(Delta.GetSafeNormal2D(),FMath::Min(1.,Delta.Size2D()/46));
    };
    if (Q.Stage<Stage::Explore) {Aim(Q.Selva+FVector(0,0,90),2);return true;}
    if (Q.Stage==Stage::Explore && Q.Time<33)
    {
        Test(FVector::Dist2D(Q.Selva,FVector(863,650,0))<2,TEXT("Selva reached kitchen alive"));
        if (Q.Time<7) Aim(Q.Mani+FVector(0,0,125));
        else if (Q.Time<19)
        {
            Aim({489,223,102});
            if (R.Here().X<314) Pawn->AddMovementInput((FVector(355,235,90)-R.Here()).GetSafeNormal2D());
        }
        else
        {
            Aim(Q.Mani+FVector(0,0,117),2);
            if (Q.Time>21) Shot("Follow");
            if (Q.Time>24) Test(FVector::Dist2D(Q.Mani,R.Here())<355,TEXT("Mani follows within hall"));
        }
        return true;
    }
    if (Q.Stage<Stage::Distress)
    {
        if (EchoCase==0) {Aim({675,244,122});Go({665,244,90});}
        else if (EchoCase==1) {Aim({680,530,117});Go({665,423,90});}
        else if (EchoCase==2) {Aim({863,650,86});Go({804,466,90});}
        else if (Q.Stage==Stage::Explore && Q.Time<51)
        {
            Aim({863,650,75});
            if (Q.Time>45) Shot("Corner");
        }
        else
        {
            Aim(Q.Stage==Stage::Chair && Q.Time>2.85?FVector(797,592,67):FVector(666,350,64),4);
            if (Q.Stage==Stage::Chair && Q.Time>2.16 && Q.Time<2.85) Shot("Slide");
            if (Q.Screamed && Q.Time>4) Shot("Scream");
        }
        return true;
    }
    Test(Q.Screamed && FVector::Dist2D(Props["HallChair"]->GetActorLocation(),FVector(738,540,0))<2 &&
        !Props["HallChair"]->GetActorEnableCollision(),TEXT("chair in kitchen and route open"));
    if (Q.Stage==Stage::Distress)
    {
        if (EchoCase<3 || R.Here().Y<518)
        {
            EchoCase=3;Go({813,548,90});
        }
        Aim(Q.Selva+FVector(0,0,79));
        if (Q.Time>4 && Target=="Friend") Key(IE_Pressed);
    }
    if (Q.Stage==Stage::Listen)
    {
        Aim({831,627,103});
        if (Q.Time>5) Shot("Comfort");
        if (Q.Time>8)
        {
            Test(FVector::Dist2D(Q.Mani,Q.Selva)<167,TEXT("Mani joined comfort"));
            FVector Feet=R.Here();Feet.Z=0;
            Test(FMath::PointDistToSegment(Q.Mani,Feet,Q.Selva)>53 && FVector::Dist2D(Q.Mani,Feet)>80,
                TEXT("Mani leaves a clear view of Selva"));
            Test(Target.IsNone(),TEXT("no unavailable prompt during listening"));
        }
    }
    if (Q.Stage==Stage::Water)
    {
        if (!Q.HasWater)
        {
            Aim(Props["Water"]->GetActorLocation()+FVector(0,0,6));
            if (Target=="Water") Key(IE_Pressed);
        }
        else
        {
            Aim(Q.Selva+FVector(0,0,79));
            if (Target=="Friend" && Q.Time>2) Key(IE_Pressed);
        }
    }
    if (Q.Stage==Stage::Calm)
    {
        Aim({826,617,99});
        if (Q.Time>2) Shot("Water");
    }
    if (Q.Stage!=Stage::Office) return true;
    if (Q.Time>1)
    {
        Shot("Decision");
        Test(Q.GaveWater && Q.SawChair && Line.Contains(Call?TEXT("electrician"):TEXT("EB office")),TEXT("water given and decision to call EB"));
        Test(Facts->Marks==2 && Facts->Warning && Facts->Lit && Facts->Front && Facts->Bedroom,TEXT("mandatory facts preserved"));
        if (!Film) Test(R.Selections>0,TEXT("optional events selected in live traversal"));
        if (Film && FilmFrame>=0)
        {
            UAudioMixerBlueprintLibrary::StopRecordingOutput(this,EAudioRecordingExportType::WavFile,TEXT("Osai"),TEXT(""));
            FilmFrame=-1;
            EchoFrames.Sort();
            int N=EchoFrames.Num(),Tail=FMath::CeilToInt(.01*N);
            double Slow=0;
            for (int I=N-Tail;I<N;++I) Slow+=EchoFrames[I];
            UE_LOG(LogTemp,Display,TEXT("OSAI recording n=%d fps=%.2f low1=%.2f median=%.2f p95=%.2f p99=%.2f worst=%.2f"),
                N,N/(Now-FilmStart),1000*Tail/Slow,EchoFrames[N/2],EchoFrames[N*95/100],EchoFrames[N*99/100],EchoFrames.Last());
        }
    }
    if (Q.Time<4) return true;
    UE_LOG(LogTemp,Display,TEXT("OSAI complete events=%d barks=%d peakVoices=%d"),R.Selections,Q.Barks,R.Peak);
    if (Film) {Done();return true;}
    Delay=0;
    return false;
#else
    return false;
#endif
}
