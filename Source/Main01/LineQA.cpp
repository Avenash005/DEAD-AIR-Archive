#include "LineStory.h"
#include "Horror.h"
#include "Ritual.h"
#include "Broadcast.h"
#include "AudioMixerBlueprintLibrary.h"
#include "Components/AudioComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/LocalPlayer.h"
#include "Engine/GameViewportClient.h"
#include "InputKeyEventArgs.h"
#include "UnrealClient.h"

bool UHomeOpening::VerifyLine(float Dt)
{
#if !UE_BUILD_SHIPPING
    using B=ELineBeat;
    auto& F=*Facts;
    auto& Q=F.Echo;
    auto& S=F.WireStory;
    const B V=S.Beat;
    const double T=S.Time;
    const bool Take=D->RunMode=="Take";
    auto& R=*Horror;
    auto Test=[&](bool Ok,FString Label)
    {
        if (!Observed.Contains(Label)) {D->Check(Ok,Label);Observed.Add(Label);}
    };
    auto End=[&]()
    {
        UE_LOG(LogTemp,Display,TEXT("DEADAIR END errors=%d line=%d"),D->Errors,int(V));
        D->bTest=false;
        FPlatformMisc::RequestExit(false);
    };
    auto CheckRoom=[&]()
    {
        Test(F.Night==ENight::Trapped && F.Front && F.Bedroom && D->DoorAlpha==0 &&
             Props["Exit"]->GetActorEnableCollision(),TEXT("both doors stay locked"));
        Test(F.TV && F.Warning && !Props["Pool"]->IsHidden() && !Props["Shards"]->IsHidden() &&
             !Props["Ash"]->IsHidden() && Props["China"]->IsHidden(),TEXT("CRT headline and first death damage persist"));
        Test(FVector::Dist2D(Props["HallChair"]->GetActorLocation(),FVector(738,540,0))<2,TEXT("chair persists"));
        Test(!Props["KitchenTool"]->GetActorEnableCollision(),TEXT("kitchen tool stays scenery"));
        Test(F.Marks==(S.Silent?6:2) && !Props["Face1"]->IsHidden() &&
            Props["Face2"]->IsHidden()!=S.Silent && Props["Face0"]->IsHidden() &&
            Props["Face3"]->IsHidden() && Props["Face4"]->IsHidden(),TEXT("only expected faces crossed"));
        Test(F.Lighter && D->Outage==(V!=B::Power) && (Ritual->Pilot->Intensity>0)==F.Lit,TEXT("lighter and circuit agree"));
        if (V==B::Power)
        {
            bool Lights=Ritual->Lamps.Num()>0;
            for (auto* L:Ritual->Lamps) Lights&=L->IsVisible();
            bool Fan=false,Hum=false;
            for (auto& L:D->Layers)
            {
                if (L.Id=="Fan" && L.Audio->VolumeMultiplier>0) Fan=true;
                if (L.Id=="Ballast" && L.Audio->VolumeMultiplier>0) Hum=true;
            }
            Test(Lights && Fan && Hum && !F.Lit && Call->SoundMode==2 && !Props["Rosette"]->IsHidden(),
                 TEXT("lights fan hum radio and fitted flower"));
            Test(Q.Active.IsNone() && !R.Pick() && !Call->HasPart(),TEXT("no further chapter or duplicate part"));
        }
    };
    if (Ending && F.Final.Beat!=EFinalBeat::Recovery) return VerifyEnding(Dt);
    if (Wake && V==B::Power && (T>=6 || D->RunMode=="Recover" || D->RunMode=="Recall" || Take || D->RunMode=="Probe"))
        return VerifyWake(Dt);
    if (D->RunMode=="Recover" || D->RunMode=="Recall")
    {
        int32 Id=15;
        if (D->RunMode=="Recall") FParse::Value(FCommandLine::Get(),TEXT("RecallBeat="),Id);
        if (Age<.16) return true;
        Test(Resuming && S.Shown && Props["Fifty"]->IsHidden(),TEXT("single note setup restored"));
        if (Id==90) Test(F.Night==ENight::Dinner && !S.Empty && !D->Outage,TEXT("ordinary dinner restored"));
        else
        {
            int Expected=Id==91?int(B::Return):Id;
            Test(int(V)==Expected && S.Empty==(V>=B::Pocket),TEXT("beat and pocket state restored"));
            Test(S.Silent==(Id==91 || V>=B::Grief) && Call->HasPart()==(V>=B::Return && V<B::Power),
                 TEXT("offscreen transition and part ownership restored"));
            Test(Props["Phone"]->IsHidden()==(V>=B::Lift && V<=B::Cut),TEXT("receiver reconstructed"));
            Test(Q.Seed!=0 && Q.Screamed && Q.Counts.Num()>0,TEXT("director history and chair restored"));
            if (Id!=91) CheckRoom();
        }
        End();return true;
    }
    auto Shot=[&](FString Name)
    {
        if ((D->RunMode!="Test" && D->RunMode!="Probe") || Observed.Contains(Name) || FScreenshotRequest::IsScreenshotRequested()) return;
        Observed.Add(Name);
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/TEXT("Phase2F/Shots")/(Name+TEXT(".png"))),false,false,false);
    };
    auto Aim=[&](FVector Point,float Speed=5)
    {
        FVector Eye;FRotator Look;
        PC->GetPlayerViewPoint(Eye,Look);
        PC->SetControlRotation(FMath::RInterpTo(PC->GetControlRotation(),(Point-Eye).Rotation(),Dt,Speed));
    };
    auto Key=[&](bool Down)
    {
        PC->InputKey(FInputKeyEventArgs(PC->GetLocalPlayer()->ViewportClient->Viewport,INPUTDEVICEID_NONE,EKeys::E,
            Down?IE_Pressed:IE_Released,FPlatformTime::Cycles64()));
        Release=Down?EKeys::E:FKey();
    };
    if (Release.IsValid()) Key(false);
    LegTime+=Dt;
    auto Next=[&](){++LineLeg;LegTime=0;};
    auto Go=[&](double X,double Y)
    {
        FVector Goal(X,Y,145),Delta=Goal-R.Here();
        Aim(Goal);
        if (Delta.Size2D()<15) {Next();return;}
        PC->GetPawn()->AddMovementInput(Delta.GetSafeNormal2D(),FMath::Min(1.,Delta.Size2D()/48));
    };
    auto Use=[&](FName Id,double Z=0)
    {
        Aim(Props[Id]->GetActorLocation()+FVector(0,0,Z),8);
        if (LegTime>.8 && Target==Id) {Key(true);Next();}
    };
    if (LegTime>85 || (LegTime>15 && (V==B::Available || V==B::Power)))
    {
        Test(false,FString::Printf(TEXT("line timeout leg %d beat %d near %s target %s"),LineLeg,int(V),*R.Here().ToString(),*Target.ToString()));
        End();return true;
    }
    if (Call->Locked() && (!Q.Active.IsNone() || !Target.IsNone() || R.Pick()))
        Test(false,TEXT("critical sequence interrupted"));
    if (V>=B::Lift && V<=B::Cut)
    {
        Test(S.Shown && F.Front && F.Bedroom && D->Outage,TEXT("phone begins after money and both locks"));
        if (V>=B::Speak && V<B::Cut) Aim(Q.Mani+FVector(0,0,139),2);
        if (V==B::Lift && T>.5) Shot("Pickup");
        if (V==B::Speak && T>1) {Shot("Phone");Test(Call->Held() && Props["Phone"]->IsHidden() && !Props["Receiver"]->IsHidden(),TEXT("receiver lifted"));}
        if (V==B::Visit && T>1 && T<4) {Shot("Visit");Test(Translation.Contains(TEXT("flat")),TEXT("ordinary visitor claim"));}
        if (V==B::Visit && T>8 && T<12) Test(Translation.Contains(TEXT("called")) && Translation.Contains(TEXT("fixed")),TEXT("prior call and repair"));
        if (V==B::Payment && T>.6 && T<3) {Shot("Payment");Test(!S.Empty && Translation.Contains(TEXT("fifty")),TEXT("personal payment before pocket check"));}
        if (V==B::Payment && T>4 && T<6) Test(Translation.Contains(TEXT("just left")),TEXT("just left claim"));
        if (V==B::Pocket && T>4 && T<6) {Shot("Empty");Test(S.Empty && Props["Fifty"]->IsHidden() && Props["Lighter"]->IsHidden(),TEXT("empty pocket revealed"));}
        if (V==B::Pocket && T>7.4 && T<9) {Shot("Reaction");Test(Line.StartsWith(TEXT("Mani")) && FVector::Dist2D(Q.Mani,R.Here())<220,TEXT("Mani hears and reacts"));}
        if (V==B::Pocket && T>15.5) Shot("Hello");
        if (V==B::Cut)
        {
            Aim(Props["Phone"]->GetActorLocation()+FVector(0,0,9),3);
            if (T>2) {Shot("Cut");Test(!Props["Phone"]->IsHidden() && Call->SoundMode==0 && Remaining<=0 && D->LineQuiet,TEXT("disconnect and silence"));}
        }
        return true;
    }
    if (Take && V==B::Search)
    {
        if (FilmFrame>=0)
        {
            UAudioMixerBlueprintLibrary::StopRecordingOutput(this,EAudioRecordingExportType::WavFile,TEXT("Minsaram"),TEXT(""));
            FilmFrame=-1;
            EchoFrames.Sort();
            int N=EchoFrames.Num(),Tail=FMath::CeilToInt(.01*N);
            double Slow=0;
            for (int I=N-Tail;I<N;++I) Slow+=EchoFrames[I];
            if (N) UE_LOG(LogTemp,Display,TEXT("LINE recording n=%d fps=%.2f low1=%.2f median=%.2f p95=%.2f p99=%.2f worst=%.2f"),
                N,N/(FPlatformTime::Seconds()-FilmStart),1000*Tail/Slow,EchoFrames[N/2],EchoFrames[N*95/100],EchoFrames[N*99/100],EchoFrames.Last());
        }
        if (T>2) End();
        return true;
    }
    if (V==B::Available && (Take || D->RunMode=="Probe") && LineLeg==0) LineLeg=5;
    if (V==B::Search && T<14.1) {Aim(Q.Mani+FVector(0,0,141));return true;}
    if (V==B::Missing && T<9) {if(T>1) Shot("Panel");return true;}
    if (V==B::Drawer) {if(T>1.42) Shot("Flower");return true;}
    if (V==B::Grief)
    {
        if (T<3.5)
        {
            FVector Delta=FVector(843,553,90)-R.Here();
            if (Delta.Size2D()>12) PC->GetPawn()->AddMovementInput(Delta.GetSafeNormal2D(),.56f);
        }
        Aim(T>7 && T<14?Q.Mani+FVector(0,0,136):Q.Selva+FVector(0,0,50),3);
        if (T>4 && T<6) Shot("Still");
        if (T>9 && T<13) Shot("Grief");
        if (T>2) Test(S.Silent && F.Marks==6 && D->Outage && S.Empty,TEXT("discovery precedes power with two marks"));
        return true;
    }
    if (V==B::Fit) {if(T>1) Shot("Fit");return true;}
    if (V==B::Power)
    {
        if (T>1) {Aim({328,245,138},3);CheckRoom();}
        if (T>3) Shot("Power");
        if (T<6) return true;
        Test(S.ReadBoth && S.Empty && S.Silent && S.Shown,TEXT("final story checkpoint"));
        UE_LOG(LogTemp,Display,TEXT("LINE complete seed=%d selections=%d peakVoices=%d"),Q.Seed,R.Selections,R.Peak);
        if (D->RunMode=="Probe") {End();return true;}
        Delay=0;return false;
    }
    if (!Q.Active.IsNone()) {Shot("Disturbance");Test(R.Find(Q.Active) && R.Find(Q.Active)->Power==1,TEXT("quiet investigation event"));}
    switch (LineLeg)
    {
    case 0: Go(814,466);break;
    case 1: Go(665,423);break;
    case 2: Go(665,244);break;
    case 3: Go(388,244);break;
    case 4: Go(165,244);break;
    case 5: Go(159,313);break;
    case 6: if(Take) Next();else Use("Drawer");break;
    case 7: if (!Take && LegTime>.3) Test(V==B::Available && !Call->HasPart(),TEXT("early drawer cannot grant spare"));Use("Phone",10);break;
    case 8: Use("Phone",10);break;
    case 9: if (LegTime>.4) {Test(V==B::Search && S.Empty && Line.Contains(TEXT("dial tone")),TEXT("no repeat call"));Next();}break;
    case 10: Go(214,242);break;
    case 11: Go(661,244);break;
    case 12: Go(854,269);break;
    case 13: Use("Socket");break;
    case 14: Go(663,244);break;
    case 15: Go(366,244);break;
    case 16:
        Aim({357,143,208});
        if (LegTime>24 || D->RunMode=="Probe") Next();
        break;
    case 17: Go(160,244);break;
    case 18: Go(159,313);break;
    case 19: Use("Drawer");break;
    case 20:
        if (T>1.1) Test(S.Silent && R.Room()!=4 && Call->HasPart(),TEXT("Selva transition offscreen after pickup"));
        if (T>2) Next();
        break;
    case 21: Go(203,240);break;
    case 22: Go(665,244);break;
    case 23: Go(851,266);break;
    case 24: Use("Socket");break;
    case 25: if(LegTime>.4) {Test(V==B::Return && D->Outage,TEXT("premature restoration refused"));Next();}break;
    case 26: Go(665,244);break;
    case 27: Go(665,425);break;
    case 28: if (V==B::Ready) Next();else Go(D->RunMode=="Probe"?827:800,483);break;
    case 29: Aim(Q.Selva+FVector(0,0,48));if(V==B::Ready && T>6) Next();break;
    case 30: Go(665,425);break;
    case 31: Go(665,244);break;
    case 32: Go(211,244);break;
    case 33: Go(154,344);break;
    case 34: Use("Portrait");break;
    case 35: if(LegTime>.6) {Shot("TwoFaces");Test(S.ReadBoth,TEXT("changed photograph inspected"));Next();}break;
    case 36: Go(214,244);break;
    case 37: Go(665,244);break;
    case 38: Go(851,266);break;
    case 39: Use("Socket");break;
    }
#endif
    return true;
}
