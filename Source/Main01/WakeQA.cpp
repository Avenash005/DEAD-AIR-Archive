#include "Awakening.h"
#include "Broadcast.h"
#include "Horror.h"
#include "LineStory.h"
#include "Ritual.h"
#include "AudioMixerBlueprintLibrary.h"
#include "Components/AudioComponent.h"
#include "Components/LightComponent.h"
#include "Components/PoseableMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UnrealClient.h"

bool UHomeOpening::VerifyWake(float Dt)
{
#if !UE_BUILD_SHIPPING
    using W=EWake;
    auto& F=*Facts;
    if (Ending && (F.Final.Beat!=EFinalBeat::Recovery ||
        (F.Wake.Beat==EWake::Still && D->RunMode!="Recall"))) return VerifyEnding(Dt);
    auto& S=F.Wake;
    auto& R=*Horror;
    W B=S.Beat;
    double T=S.Time;
    bool Take=D->RunMode=="Take", Probe=D->RunMode=="Probe";
    auto* Pawn=CastChecked<AApartmentVisitor>(PC->GetPawn());
    auto* Tool=Props["KitchenTool"];
    auto Test=[&](bool Pass,FString What)
    {
        if (Observed.Contains(What)) return;
        Observed.Add(What);D->Check(Pass,What);
    };
    auto End=[&]()
    {
        UE_LOG(LogTemp,Display,TEXT("DEADAIR END errors=%d wake=%d"),D->Errors,int(B));
        D->bTest=false;FPlatformMisc::RequestExit(false);
    };
    auto Aim=[&](FVector Point,float Speed=5)
    {
        FVector Eye;FRotator Look;
        PC->GetPlayerViewPoint(Eye,Look);
        PC->SetControlRotation(FMath::RInterpTo(PC->GetControlRotation(),(Point-Eye).Rotation(),Dt,Speed));
    };
    auto Go=[&](FVector Goal)
    {
        auto Delta=Goal-R.Here();
        if (Delta.Size2D()>10) Pawn->AddMovementInput(Delta.GetSafeNormal2D(),FMath::Min(1.,Delta.Size2D()/58));
    };
    auto Shot=[&](FString Id)
    {
        if (!Probe || Observed.Contains(Id) || FScreenshotRequest::IsScreenshotRequested()) return;
        Observed.Add(Id);
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/(Ending?TEXT("Phase2H/Shots"):TEXT("Phase2G/Shots"))/(Id+TEXT(".png"))),false,false,false);
    };
    FVector Mani=F.Echo.Mani+FVector(0,0,143);
    FVector Arun=Wake->Arun;
    auto* TV=Props["TV"]->FindComponentByClass<UStaticMeshComponent>();
    bool Marked=B>W::Black || (B==W::Black && T>.8);
    if (Age>.12 && T>.1)
    {
        Test(F.Warning && F.Front && F.Bedroom && F.WireStory.Shown && F.WireStory.Empty &&
            F.WireStory.Silent && Props["Fifty"]->IsHidden() && !Props["Pool"]->IsHidden() &&
            !Props["Shards"]->IsHidden() && !Props["Ash"]->IsHidden() && F.TV &&
            Props["Exit"]->GetActorEnableCollision(),TEXT("fuse continuity and damage"));
        if (!F.Echo.Active.IsNone() || R.Pick() || Tool->GetActorEnableCollision() ||
            F.Marks!=(Marked?7:6) || D->Outage!=(B==W::Black) || Stationary()!=Wake->Held() ||
            (B<W::Door && D->DoorAlpha>0) || (B>W::Door && D->DoorAlpha<1))
            Test(false,FString::Printf(TEXT("state invariant during %d t=%.2f"),int(B),T));
        if (D->RunMode=="Recall" || D->RunMode=="Recover")
        {
            int Id=118;
            if (D->RunMode=="Recall") FParse::Value(FCommandLine::Get(),TEXT("RecallBeat="),Id);
            Test(Resuming && int(B)==Id-100 && F.Echo.Seed==4071 && F.Echo.Counts.Num()>0,TEXT("resumed exact beat and history"));
            Test((B==W::Prediction)==(Wake->Camera!=nullptr) && (B>=W::Reach || Tool->GetActorLocation().Equals({842,623,2},1)),
                TEXT("single CRT and prop reconstruction"));
            if (B>=W::Return) Test(F.Marks==7 && !Stationary() && !D->Outage,TEXT("post-loss restore"));
            if (Id==112)
            {
                if (B<W::Return) return true;
                Test(!Stationary() && F.Marks==7,TEXT("interrupted throw reaches unlocked aftermath"));
            }
            End();return true;
        }
    }
    if (D->RunMode=="Recall" || D->RunMode=="Recover") return true;
    if (B<=W::Prediction)
    {
        if (B==W::Relief && T<3.1) {Aim({470,245,129});if(T>2) Shot("01-Power");}
        else
        {
            if (R.Here().X>419) Go({357,244,90});else Go({332,117,90});
            Aim(B==W::Signal && T<2?FVector(199,244,127):FVector(465,91,99));
        }
        if (B==W::Signal && T>.45) Test(Line.Contains(TEXT("TV-a")),TEXT("Mani calls distracted viewer"));
        if (B==W::Prediction && T>2)
        {
            Test(Wake->Captures>0 && Wake->Signal && TV->GetMaterial(3)==Wake->Signal.Get() && Arun.Y<0 &&
                F.Marks==6 && D->DoorAlpha==0 && F.WireStory.Time>12,TEXT("future only on CRT after restoration"));
            Shot("02-Prediction");
        }
    }
    else if (B==W::Recognition)
    {
        Aim(Mani);
        if (T>1) {Shot("03-Recognition");Test(!Wake->Camera && TV->GetMaterial(3)==D->Feeds[1].Get() && Translation.Contains(TEXT("me,")),TEXT("recognition and original programme"));}
        if (Take)
        {
            // Let Mani go first. Follow the centre lane, then watch from his right.
            if (T>4.65 && T<5.55) Go({359,242,90});
            if (T>=5.55) Go(R.Here().X<545?FVector(565,245,90):FVector(686,282,90));
            if (T>6.55) Aim({665,148,129},9);
        }
        else if (T>3.6) Go(R.Here().Y<222 || R.Here().X<565?FVector(578,244,90):FVector(661,285,90));
    }
    else if (B<=W::Whisper)
    {
        if (B==W::Door) {Aim({665,138,112});if(T>3.2) Shot("04-Door");}
        else if (B==W::Whisper)
        {
            Aim(Mani);
            if (T>1.4) {Shot("08-Whisper");Test(Line.Contains(TEXT("Shit, man...")),TEXT("quiet warning"));}
        }
        else
        {
            if (Take && B==W::Rise && T<3.7) Aim({688,34,126});
            else Aim(Arun+FVector(0,0,B==W::Look?124.:91.));
            if (B==W::Rise && T>4.29) {Shot("05-Float"); Test(Arun.Z>40,TEXT("elevated above floor"));}
            if (B==W::Landing && T>.5) {Shot("06-Landing");Test(Arun.Z==0,TEXT("landed before head turn"));}
            if (B==W::Look && T>3.1) Shot("07-Turn");
        }
    }
    else if (B<=W::Turn)
    {
        Aim(Arun+FVector(0,0,B==W::Reach?48.:102.));
        if (B==W::Crossing)
        {
            if (Take)
            {
                // Clear the bedroom centre line. Wait for both feet to pass the kitchen jamb.
                if (T<7.8) Go({803,243,90});
                else if (T<8.8) Go({665,245,90});
                else if (T<9.75) Go({665,421,90});
                else Go({659,544,90});
            }
            else
            {
                if (T>4.4 && T<8) Go({665,405,90});
                if (T>8) Go({656,469,90});
            }
            if (T>8.6) Shot("09-Walk");
        }
        if (B==W::Reach && T>1.65) Shot("10-Pickup");
        if (B==W::Turn)
        {
            if (T>.65) Test(Tool->GetActorLocation().Z>30 && FVector::Dist2D(Tool->GetActorLocation(),Arun)<95,TEXT("same prop held"));
            if (T>2.6) Shot("11-Knife");
            if (T>2.85 && !Probe && !Take) Go(R.Here().Y>381?FVector(665,351,90):R.Here().Y>278?FVector(665,240,90):FVector(790,245,90));
        }
    }
    else if (B==W::Attack && T>.085) Shot("12-Rush");
    else if (B==W::Struggle)
    {
        if (T>.16) Test(FVector::Dist2D(R.Here(),FVector(933,245,90))<30 && Stationary() && F.Marks==6,TEXT("alive inside hallway window before death"));
        if (T>.16) Shot("13-Impact");
        if (T>1.33) Shot("14-Struggle");
        if (T>4.89) Shot("15-Fall");
        if (Probe && T>1.9) Test(D->Settings->Reduced && Ritual->Lamps[0]->IsVisible(),TEXT("reduced flashes retain silhouette"));
    }
    else if (B==W::Black && T>1.25)
    {
        Shot("16-Black");
        Test(D->Fade==1 && !Stationary() && D->RoomGain==0 && !Call->SoundMode && F.Marks==7,TEXT("black and silent before reset"));
    }
    else if (B>=W::Return)
    {
        Aim({666,255,B==W::Drop?52.:110.});
        if (B==W::Return && T>1.8)
        {
            Shot("17-Restored");
            bool Fan=false,Hum=false;
            for (auto& Layer:D->Layers)
            {
                if (Layer.Id=="Fan") Fan=Layer.Audio->VolumeMultiplier>0;
                if (Layer.Id=="Ballast") Hum=Layer.Audio->VolumeMultiplier>0;
            }
            Test(Fan && Hum && Call->SoundMode==2 && D->RoomGain==1 && Ritual->Lamps[0]->IsVisible(),TEXT("radio fan hum and lamps return"));
        }
        if (B==W::Drop && T>.605) Shot("18-Drop");
        if (B==W::Question && T>1.5)
        {
            Shot("19-Arun");
            Test(!Stationary() && Line.StartsWith(TEXT("Arun")) && Translation.Contains(TEXT("what happened")) &&
                Tool->GetActorLocation().Z<4,TEXT("released tool and confused Arun"));
        }
        if (B==W::Still)
        {
            if (Take && FilmFrame>=0)
            {
                UAudioMixerBlueprintLibrary::StopRecordingOutput(this,EAudioRecordingExportType::WavFile,TEXT("Wake"),TEXT(""));
                FilmFrame=-1;
            }
            Test(!Props["Face0"]->IsHidden() && !Props["Face1"]->IsHidden() && !Props["Face2"]->IsHidden() &&
                Props["Face3"]->IsHidden() && Props["Face4"]->IsHidden() && !Stationary() &&
                F.Night==ENight::Trapped && !D->Finish && !D->Outage && F.Marks==7,TEXT("only Mani Ravi Selva lost and no ending"));
            if (T<.35) {Go({792,245,90});return true;}
            Test(R.Here().X<927,TEXT("movement restored after displacement"));
            if (Probe)
            {
                if (T<.52) {Pawn->GetCharacterMovement()->StopMovementImmediately();Pawn->SetActorLocation({154,344,90});}
                PC->SetControlRotation((Props["Portrait"]->GetActorLocation()-R.Here()-FVector(0,0,80)).Rotation());
                if (T>1.65) Shot("20-Photo");
                if (T<2.1) return true;
            }
            if (T<1.15) return true;
            UE_LOG(LogTemp,Display,TEXT("WAKE captures=%d peakVoices=%d"),Wake->Captures,R.Peak);
            if (Take || Probe) {End();return true;}
            Delay=0;return false;
        }
    }
#endif
    return true;
}
