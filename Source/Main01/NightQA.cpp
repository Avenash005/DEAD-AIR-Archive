#include "Ritual.h"
#include "Horror.h"
#include "Broadcast.h"
#include "Friends.h"
#include "AudioMixerBlueprintLibrary.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PoseableMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/GameViewportClient.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "InputKeyEventArgs.h"
#include "UnrealClient.h"
#include "DynamicRHI.h"
#include "RenderTimer.h"
#include "UObject/GarbageCollection.h"

void UHomeOpening::VerifyNight(float Dt)
{
#if !UE_BUILD_SHIPPING
    using N=ENight;
    auto& F=*Facts;
    auto& R=*Ritual;
    auto* Player=CastChecked<AApartmentVisitor>(PC->GetPawn());
    const N S=F.Night;
    double T=F.Elapsed,Now=FPlatformTime::Seconds();
    auto End=[&]()
    {
        UE_LOG(LogTemp,Display,TEXT("DEADAIR END errors=%d seated=%d"),D->Errors,int(Seated()));
        D->bTest=false;
        FPlatformMisc::RequestExit(false);
    };
    auto Test=[&](bool Pass,FString Message)
    {
        if (Observed.Contains(Message)) return;
        Observed.Add(Message);
        D->Check(Pass,Message);
    };
    if (D->RunMode=="Recover")
    {
        if (Horror)
        {
            Test(F.Echo.Stage==ERespite::Office && F.Echo.Screamed,TEXT("chair and decision restored"));
            Test(FVector::Dist2D(Props["HallChair"]->GetActorLocation(),FVector(738,540,0))<2,TEXT("chair still in kitchen"));
            Test(F.Echo.GaveWater && F.Echo.Counts.Num()>0,TEXT("water and optional occurrences restored"));
        }
        Test(S==N::Trapped && F.Front && F.Bedroom && !Sat,TEXT("locked ending restored"));
        Test(F.Lighter && F.Lit && R.Pilot->Intensity>0,TEXT("lighter restored"));
        Test(F.Marks==2 && F.Warning && !Props["Face1"]->IsHidden(),TEXT("clues restored"));
        Test(!Props["Pool"]->IsHidden() && !Props["Shards"]->IsHidden(),TEXT("death and damage restored"));
        End();return;
    }
    if ((!Horror || S!=N::Trapped) && (T>52 || Age>200)) {Test(false,FString::Printf(TEXT("timeout phase %d step %d at %s"),int(S),Step,*Player->GetActorLocation().ToString()));End();return;}
    const bool Film=D->RunMode=="Record", Shots=D->RunMode=="Test";
    if (NightStamp)
    {
        double Ms=(Now-NightStamp)*1000;
        Times.Add(Ms);
        if (Horror && S==N::Trapped) EchoFrames.Add(Ms);
        // Also sample the original Iravu map under identical game settings.
        struct FWindow { int N=0; double GT=0,RT=0,GPU=0,Peak=0; int Sim=0; };
        static FWindow W;
        static int Prev=-1;
        int Phase=int(S)+(Horror && S==N::Trapped?int(F.Echo.Stage):0);
        if (Call && F.Echo.Stage==ERespite::Office)
        {
            auto B=F.WireStory.Beat;
            Phase=22+int(B);
            if (Wake && B==ELineBeat::Power && F.WireStory.Time>=6)
            {
                if (!BeforeWake.Num()) BeforeWake=Times;
                Phase=38+int(F.Wake.Beat);
                WakeFrames.Add(Ms);
                if (F.Final.Beat!=EFinalBeat::Recovery)
                {
                    Phase=60+int(F.Final.Beat);
                    FinalFrames.Add(Ms);
                    if (F.Final.Beat>=EFinalBeat::Street && F.Final.Beat<=EFinalBeat::Departure) StreetFrames.Add(Ms);
                }
                if (F.Wake.Beat==EWake::Prediction) PredictionFrames.Add(Ms);
                if (F.Wake.Beat>=EWake::Door && F.Wake.Beat<=EWake::Turn) AwakeFrames.Add(Ms);
                if (F.Wake.Beat==EWake::Attack || F.Wake.Beat==EWake::Struggle) AttackFrames.Add(Ms);
            }
            else if (B>=ELineBeat::Fit) ReturnFrames.Add(Ms);
            else if (B>=ELineBeat::Search) SearchFrames.Add(Ms);
            else if (B>=ELineBeat::Lift) CallFrames.Add(Ms);
        }
        if (Phase!=Prev && W.N)
        {
            UE_LOG(LogTemp,Display,TEXT("COST stage=%d n=%d gameMs=%.3f renderMs=%.3f gpuMs=%.3f peakGpu=%.3f rigid=%d"),
                Prev,W.N,W.GT/W.N,W.RT/W.N,W.GPU/W.N,W.Peak,W.Sim);
            W=FWindow();
        }
        Prev=Phase;
        if (!W.N)
            for (auto& A:R.Flight) W.Sim+=A.Actor->FindComponentByClass<UStaticMeshComponent>()->IsSimulatingPhysics()?1:0;
        ++W.N;
        W.GT+=FPlatformTime::ToMilliseconds(GGameThreadTime);
        W.RT+=FPlatformTime::ToMilliseconds(GRenderThreadTime);
        double GPU=FPlatformTime::ToMilliseconds(RHIGetGPUFrameCycles());
        W.GPU+=GPU;
        W.Peak=FMath::Max(W.Peak,GPU);
        if (Ms>33) UE_LOG(LogTemp,Display,TEXT("COST hitch stage=%d gameMs=%.2f renderMs=%.2f gpuMs=%.2f"),Phase,
            FPlatformTime::ToMilliseconds(GGameThreadTime),FPlatformTime::ToMilliseconds(GRenderThreadTime),GPU);
        if (S>=N::Questions && S<=N::Dark) StormFrames.Add(Ms);
        if (S>=N::Dance && S<=N::After && (S!=N::After || T<2)) DeathFrames.Add(Ms);
        if (Ms>33) UE_LOG(LogTemp,Display,TEXT("IRAVU slow stage=%d ms=%.3f gcAge=%.3f loading=%d"),int(S),Ms,Now-GetLastGCTime(),int(IsAsyncLoading()));
    }
    NightStamp=Now;
    auto Shot=[&](FString Name)
    {
        if (!Shots || Observed.Contains(Name) || FScreenshotRequest::IsScreenshotRequested()) return;
        Observed.Add(Name);
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/(Call?TEXT("Phase2F/Shots"):Horror?TEXT("Phase2E/Shots"):TEXT("Phase2D/Shots"))/(Name+TEXT(".png"))),false,false,false);
    };
    auto Key=[&](FKey K,bool Down=true)
    {
        PC->InputKey(FInputKeyEventArgs(PC->GetLocalPlayer()->ViewportClient->Viewport,INPUTDEVICEID_NONE,K,Down?IE_Pressed:IE_Released,FPlatformTime::Cycles64()));
        Release=Down?K:FKey();
    };
    if (Release.IsValid()) Key(Release,false);
    auto Aim=[&](FVector Goal,float Speed=5)
    {
        FVector Eye; FRotator Look;
        PC->GetPlayerViewPoint(Eye,Look);
        PC->SetControlRotation(FMath::RInterpTo(PC->GetControlRotation(),(Goal-Eye).Rotation(),Dt,Speed));
    };
    if (Film && !FilmStart && S==N::Dinner && T>34)
    {
        UAudioMixerBlueprintLibrary::StartRecordingOutput(this,80);
        FilmStart=Now;
    }
    if (Film && FilmStart && Step==60 && Now>=FilmNext && !FScreenshotRequest::IsScreenshotRequested())
    {
        FString Name=FString::Printf(TEXT("take%04d.png"),FilmFrame++);
        UE_LOG(LogTemp,Display,TEXT("IRAVU frame=%s at=%.6f"),*Name,Now-FilmStart);
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/TEXT("Phase2D/Shots")/Name),false,false,false);
        FilmNext=Now+.084;
    }
    // Continuous traversal. Use character movement and ordinary key presses.
    // The other passes keep the repositioned fixtures for reproducible inspection.
    if (D->RunMode=="Walk" && (Step<60 || (Step>=61 && Step<72)))
    {
        struct FLeg { double X,Y; const char* Id=nullptr; double Height=0; };
        const FLeg Opening[]={
            {102,123},{169,241},{665,244},{668,423},{764,468,"Meena",130},
            {837,560,"Veg",6},{838,516,"Prep",4},{659,429},{662,253,"Door",136},
            {663,-28},{715,-46,"Box",7},{662,-26},{663,245},
            {413,239},{217,243},{218,302,"Wire",4},{256,201,"Ravi",64},
            {436,239},{664,244},{667,434},{825,579,"Stack",5},{668,425},{665,243},
            {405,244},{226,248,"Mat",2}
        };
        const FLeg LastLegs[]={
            {663,244,"Door",127},{456,244},{205,235},{154,344,"Portrait"},
            {220,303,"News",1},{155,226},{126,125,"Exit",120}
        };
        bool Late=Step>=61;
        int Index=Late?Step-61:Step;
        if (Delay>0) {Delay-=Dt;return;}
        if (Late && Index>=UE_ARRAY_COUNT(LastLegs))
        {
            Test(F.Bedroom && F.Front && F.ReadPhoto && F.ReadPaper && S==N::Trapped,TEXT("continuous traversal through both locks"));
            Step=72;Delay=5;return;
        }
        if (!Late && Index>=UE_ARRAY_COUNT(Opening))
        {
            if (Seated()) {Test(F.Served && F.Delivered && F.Prep==EPrep::Wrapped,TEXT("continuous arrival to dinner"));Step=60;}
            return;
        }
        if (F.Prep==EPrep::Dressing) {Key(EKeys::F);Delay=.35f;return;}
        if (Step==9 && D->DoorAlpha<1) return;
        static int PriorStep=-1;
        static double Since=0;
        if (PriorStep!=Step) {PriorStep=Step;Since=Now;}
        if (Now-Since>10)
        {
            Test(false,FString::Printf(TEXT("walk blocked at leg %d near %s target %s"),Step,*Player->GetActorLocation().ToString(),*Target.ToString()));
            End();return;
        }
        auto Leg=Late?LastLegs[Index]:Opening[Index];
        auto Delta=FVector(Leg.X,Leg.Y,90)-Player->GetActorLocation();
        if (Delta.Size2D()>14)
        {
            Aim({Leg.X,Leg.Y,151},6);
            Player->AddMovementInput(Delta.GetSafeNormal2D(),FMath::Min(1.,Delta.Size2D()/48));
            return;
        }
        if (Leg.Id)
        {
            FName K(Leg.Id);
            Aim(Props[K]->GetActorLocation()+FVector(0,0,Leg.Height),9);
            if (Target!=K || (K=="Mat" && F.SleepTime<6)) return;
            Key(EKeys::E);
            Delay=.45f;
        }
        Test(Player->GetActorLocation().Z>80,FString::Printf(TEXT("walk leg %d %s"),Step,*Player->GetActorLocation().ToString()));
        ++Step;
        return;
    }
    if (S==N::Dinner)
    {
        if (Horror) Test(!Horror->Selections && F.Echo.Barks==0 && !Horror->Pick(),TEXT("director closed during dinner"));
        Test(!D->Outage && Props["Spirit"]->IsHidden() && !F.Marks && !F.Warning && !F.Lighter,TEXT("ordinary dinner without disturbances"));
        if (Call && T>7.2 && T<8)
        {
            Shot("Fifty");
            Test(!Props["Fifty"]->IsHidden() && !F.Warning && !F.Marks,TEXT("ordinary evening showing fifty"));
        }
        if (Call && T>9.02 && T<9.25) Shot("Returning");
        if (Call && T>10) Test(F.WireStory.Shown && !F.WireStory.Empty && Props["Fifty"]->IsHidden(),TEXT("single note pocketed"));
        if (T>6 && T<8) Shot("Dinner");
        if (T>17 && T<19) Test(Line.Contains(TEXT("saabam")),TEXT("block rumour"));
        if (T>21 && T<24) Test(Line.Contains(TEXT("vizhundhu")),TEXT("fatal fall"));
        if (T>32) Aim(R.Board(),2);
        if (Shots && T>24) D->Settings->Reduced=true;
    }
    if (S==N::Ready)
    {
        Aim(R.Board());
        if (T>.6) Shot("Board");
        if (T>1.7 && Target=="Spirit") Key(EKeys::E);
    }
    if (S==N::Questions)
    {
        if (T>2 && T<3) Shot("Touch");
        Test(!Props["Spirit"]->IsHidden() && Sat,TEXT("contextual board interaction"));
        if (T>10) Test(FVector::Dist(Props["Pointer"]->GetActorLocation(),R.Board())>20,TEXT("pointer travels hands free"));
    }
    if (S==N::Retreat || S==N::Storm)
    {
        Aim(S==N::Storm?FVector(325,184,88):FVector(320,145,52),2);
        if (S==N::Retreat && T>2 && T<2.5)
            Test(!Sat && FMath::Abs(Props["Spirit"]->GetActorRotation().Yaw+39)>40,TEXT("board rotates and movement returns"));
        if (S==N::Retreat && T>2.16) Shot("Retreat");
        if (S==N::Retreat && T>3.45)
        {
            Test(CastTeam->People[0].Last.X>460 && CastTeam->People[1].Last.Y<55 && CastTeam->People[2].Last.X<85,TEXT("three distinct retreat positions"));
        }
        if (S==N::Storm && T>2.92 && T<3.5)
        {
            Shot("Flight");
            Test(Props["China"]->GetActorLocation().Z>95 && R.Flight.Num()<=12,TEXT("ceramic plate in bounded flight"));
        }
        if (Shots && S==N::Storm && T>4 && T<4.1) Test(!R.Glitch && !D->Flash,TEXT("reduced flashes"));
    }
    if (S==N::Fire)
    {
        Aim(FVector(317,135,22),3);
        if (T>1 && T<2) Shot("Fire");
        if (T>3)
        {
            Shot("Arrow");
            Test(Props["Ash"]->GetActorForwardVector().Dot((CastTeam->People[1].Last-R.Board()).GetSafeNormal2D())>.999,TEXT("arrow targets Ravi"));
        }
    }
    if (S==N::Relief)
    {
        Aim(FVector(370,119,125),3);
        if (!ReliefStart) ReliefStart=Age-T;
        if (T>1 && T<2.2)
        {
            Shot("Relief");
            Test(!D->Outage && !R.Glitch && Line.Contains(TEXT("Bill")),TEXT("normal power and joke"));
        }
    }
    if (S==N::Dark)
    {
        Aim(FVector(494,92,95),3);
        if (T>.4)
        {
            Shot("Blackout");
            Test(FMath::Abs(Age-T-ReliefStart-4)<.002,TEXT("exact four second story interval"));
            Test(D->Outage && F.TV && R.Glow->Intensity>0 && R.Lamps.Num()>0 && !R.Lamps[0]->IsVisible(),TEXT("blackout except television"));
        }
        if (T>4) Key(EKeys::F);
    }
    if (S==N::Search)
    {
        if (T>.65 && T<1.1)
        {
            Shot("Lighter");
            Test(F.Lighter && F.Lit && R.Pilot->Intensity>0,TEXT("working pocket lighter"));
        }
        if (T>1.3 && T<1.75 && F.Lit && Shots) Key(EKeys::F);
        if (T>2 && !F.Lit && Shots) {Test(R.Pilot->Intensity==0,TEXT("lighter off"));Key(EKeys::F);}
        if (T>2.5)
        {
            Aim({799,244,102},3);
            if (Player->GetActorLocation().X<474)
                Player->AddMovementInput((FVector(512,245,90)-Player->GetActorLocation()).GetSafeNormal2D());
        }
    }
    if (S==N::Dance || S==N::Still)
    {
        bool Away=Shots && T>2 && T<3.4 && S==N::Dance;
        Aim(Away?FVector(401,70,130):FVector(799,244,101),7);
        if (Player->GetActorLocation().X<595) Player->AddMovementInput(FVector::ForwardVector);
        if (S==N::Dance && T>4.5)
        {
            if (Shots) Test(F.Witness<T-.5,TEXT("looking away holds witness clock"));
            if (FMath::Fmod(T,2.35)>1.15 && FMath::Fmod(T,2.35)<1.5) Shot("Dance");
        }
        if (S==N::Still) Test(F.Lit && T<2,TEXT("thunder interrupts witnessed dance"));
    }
    if (S==N::Drag)
    {
        Aim(R.Victim()+FVector(0,0,T<.6?91:19),10);
        if (T>.82 && T<1.3) Shot("Drag");
    }
    if (S==N::After && Step==60)
    {
        Aim(FVector(405,240,19),5);
        if (Player->GetActorLocation().X>541) Player->AddMovementInput(-FVector::ForwardVector);
        if (T>2)
        {
            Shot("Aftermath");
            Test(!Props["Pool"]->IsHidden() && !Props["Shards"]->IsHidden() && Props["China"]->IsHidden(),TEXT("death and lasting damage"));
        }
        if (T>6)
        {
            if (Film) UAudioMixerBlueprintLibrary::StopRecordingOutput(this,EAudioRecordingExportType::WavFile,TEXT("Iravu"),TEXT(""));
            Step=61;Delay=1;
        }
    }
    if (Horror && Step>=72 && VerifyEcho(Dt)) return;
    if (Step<61) return;
    Delay-=Dt;
    if (Delay>0) return;
    auto Inspect=[&](FName K,FVector Pos,float Height)
    {
        Player->GetCharacterMovement()->StopMovementImmediately();
        Player->SetActorLocation(Pos,false,nullptr,ETeleportType::TeleportPhysics);
        PC->SetControlRotation((Props[K]->GetActorLocation()+FVector(0,0,Height)-Pos-FVector(0,0,75)).Rotation());
    };
    auto UseKey=[&](FName K)
    {
        Test(Target==K,FString::Printf(TEXT("target %s hit %s"),*K.ToString(),*Target.ToString()));
        Key(EKeys::E);
    };
    Delay=.75;
    switch (Step++)
    {
    case 61: Inspect("TV",{329,146,90},30);break;
    case 62:
        Test(Props["Face1"]->GetActorLocation().X>150 && Props["Face1"]->GetActorLocation().X<155,TEXT("cross covers second face from left"));
        Test(Props["News"]->FindComponentByClass<UStaticMeshComponent>()->GetMaterial(1)==D->Feeds[7].Get(),TEXT("warning on top printed sheet"));
        Test(F.Marks==2 && F.Warning && !Props["Face1"]->IsHidden() && Props["Face0"]->IsHidden(),TEXT("only Ravi marked and warning present"));
        Inspect("Portrait",{141,385,90},0);break;
    case 63: Shot("Photo");UseKey("Portrait");break;
    case 64: Inspect("News",{247,315,90},1);break;
    case 65: Shot("Warning");UseKey("News");break;
    case 66: Inspect("Door",{664,275,90},128);break;
    case 67: UseKey("Door");break;
    case 68: Shot("Bedroom");Test(F.Bedroom && !F.Front && D->DoorAlpha==0,TEXT("bedroom locked first"));break;
    case 69: Inspect("Exit",{138,128,90},115);break;
    case 70: UseKey("Exit");break;
    case 71: Shot("Locked");Test(F.Front && S==N::Trapped && F.ReadPhoto && F.ReadPaper,TEXT("locked entrance ends slice"));Delay=4;break;
    default:
        CastTeam->Report();
        UE_LOG(LogTemp,Display,TEXT("IRAVU workUs=%.2f peakOneShots=%d"),R.WorkUs/FMath::Max(1,R.Samples),R.PeakSounds);
        auto Stats=[](const TCHAR* Label,TArray<double>& Data)
        {
            int Count=Data.Num();
            if (!Count) return;
            Data.Sort();
            double Sum=0,Slow=0;
            int Tail=FMath::CeilToInt(.01*Count);
            for (int i=0;i<Count;i++) {Sum+=Data[i];if(i>=Count-Tail) Slow+=Data[i];}
            UE_LOG(LogTemp,Display,TEXT("IRAVU %s n=%d fps=%.2f low1=%.2f median=%.2f p95=%.2f p99=%.2f worst=%.2f"),Label,Count,1000*Count/Sum,1000*Tail/Slow,Data[Count/2],Data[Count*95/100],Data[Count*99/100],Data.Last());
        };
        Stats(TEXT("ritual"),StormFrames);
        Stats(TEXT("death"),DeathFrames);
        Stats(TEXT("route"),Times);
        Stats(TEXT("ending"),FinalFrames);
        Stats(TEXT("exterior"),StreetFrames);
        Stats(TEXT("throughFuse"),BeforeWake);
        Stats(TEXT("wake"),WakeFrames);
        Stats(TEXT("prediction"),PredictionFrames);
        Stats(TEXT("possession"),AwakeFrames);
        Stats(TEXT("attack"),AttackFrames);
        Stats(TEXT("explore"),EchoFrames);
        if (Call) {
            Stats(TEXT("telephone"),CallFrames);
            Stats(TEXT("investigation"),SearchFrames);
            Stats(TEXT("restoration"),ReturnFrames);
        }
        if (Ending && F.Final.Complete && !D->Errors)
        {
            D->MenuInput(EKeys::Enter);
            return;
        }
        End();
    }
#endif
}
