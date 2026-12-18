#include "Horror.h"
#include "Broadcast.h"
#include "Ritual.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "UnrealClient.h"

void FHorror::Study(float Dt)
{
#if !UE_BUILD_SHIPPING
    using Stage=ERespite;
    if (Q.Stage==Stage::Explore) Q.Time=4;
    Q.HintAt=Q.Clock+10;
    H.EchoDelay-=Dt;
    if (H.EchoDelay>0) return;
    auto Move=[&](FVector P,double Yaw,double Pitch=-6)
    {
        H.PC->GetPawn()->SetActorLocation(P);
        H.PC->SetControlRotation(FRotator(Pitch,Yaw,0));
    };
    auto Shot=[&](FString Name)
    {
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/(H.Call?TEXT("Phase2F/Shots"):TEXT("Phase2E/Shots"))/(Name+TEXT(".png"))),false,false,false);
    };
    auto Prepare=[&]()
    {
        H.Remaining=0;H.Target=NAME_None;Freeze=0;
        Q.Next=Q.Major=Q.Moderate=0;
        Q.Recent=Q.Older=NAME_None;Q.Tension=.92f;
    };
    int I=H.EchoCase++;
    H.EchoDelay=.3;
    switch (I)
    {
    case 0:
        Move({237,257,90},90);
        H.EchoDelay=1;
        break;
    case 1:
    {
        Prepare();
        D.Check(Allowed(*Find("Dogs")),TEXT("eligible after blackout"));
        H.Remaining=1;
        D.Check(!Pick(),TEXT("dialogue suppresses events"));
        Prepare();
        H.Target="Friend";
        D.Check(!Pick(),TEXT("interaction suppresses events"));
        Prepare();
        Interact("Friend");
        D.Check(Q.Stage==Stage::Explore && !Q.SawChair,TEXT("early comfort refused"));
        Prepare();
        F.ReadPhoto=false;Q.Hints=0;Q.HintAt=0;Story(.01f);
        D.Check(H.Line.Contains(TEXT("photo")),TEXT("missed photo hint"));
        Prepare();
        F.ReadPaper=false;Q.HintAt=0;Story(.01f);
        D.Check(H.Line.Contains(TEXT("Paper")),TEXT("missed paper hint"));
        Prepare();
        auto Trace=[&](int Seed)
        {
            FString Events;
            auto Save=Q;
            Q.Stream=Seed;
            for (int J=0;J<12;++J)
            {
                const auto* Event=Pick();
                if (!Event) break;
                Q.Older=Q.Recent;Q.Recent=Event->Id;
                ++Q.Counts.FindOrAdd(Event->Id);
                Q.Until.Add(Event->Id,Q.Clock+Event->Cooldown);
                Q.Clock+=25;
                Events+=Event->Id.ToString()+TEXT(" ");
            }
            Q=Save;
            return Events;
        };
        TSet<FString> Unique;
        for (int Seed:{1998,4071,870312})
        {
            FString Events=Trace(Seed);
            Unique.Add(Events);
            D.Check(!Events.IsEmpty() && Events==Trace(Seed),FString::Printf(TEXT("seed %d repeatable"),Seed));
            UE_LOG(LogTemp,Display,TEXT("OSAI replay seed=%d %s"),Seed,*Events);
        }
        D.Check(Unique.Num()==3,TEXT("different seeded draws"));
        Begin(*Find("Dogs"));
        D.Check(!Pick(),TEXT("active event exclusive"));
        H.EchoDelay=2.6;
        break;
    }
    case 2:
        D.Check(Q.Active.IsNone() && Q.Next>Q.Clock && !Pick(),TEXT("quiet gap"));
        Prepare();
        D.Check(!Allowed(*Find("Dogs")),TEXT("individual cooldown"));
        Q.Clock+=40;
        Q.Older="Dogs";
        D.Check(!Allowed(*Find("Dogs")),TEXT("two event history"));
        Prepare();
        D.Check(Allowed(*Find("Dogs")),TEXT("cooldown expires"));
        Begin(*Find("Dogs"));H.EchoDelay=2.6;break;
    case 3:
        Prepare();Q.Clock+=40;
        D.Check(Q.Barks==2 && FVector::Dist2D(Q.Origin,Here())>250,TEXT("two exterior barks"));
        Begin(*Find("Dogs"));
        D.Check(Q.Barks==3 && FVector::Dist2D(Q.Origin,Here())<54 &&
            FVector::DotProduct(Q.Origin-Here(),H.PC->GetControlRotation().Vector())<0,TEXT("third bark behind listener"));
        H.EchoDelay=.45;break;
    case 4: Shot("Spatial");H.EchoDelay=2.25;break;
    case 5:
        Prepare();Begin(*Find("Wall"));H.EchoDelay=.5;break;
    case 6:
        D.Check(Q.Active=="Wall" && Q.Origin==H.Props["Latch"]->GetActorLocation(),TEXT("wall knock anchor"));
        Shot("Debug");H.EchoDelay=1.25;break;
    case 7:
        Move({237,257,90},-90);H.EchoDelay=.95;break;
    case 8:
        Prepare();
        D.Check(!Allowed(*Find("Bars")) && Notice({237,1,144},32)==ENotice::Inspected,TEXT("window observed"));
        D.Check(Allowed(*Find("Vanish")),TEXT("hidden endpoints eligible"));
        Begin(*Find("Vanish"));H.EchoDelay=1.3;break;
    case 9:
        D.Check(Q.Moved.Contains("Glide") && H.Props["Glide"]->GetActorLocation().Equals({424,387,2},.01) && Q.Moved.Num()==1,TEXT("only approved prop moved"));
        Move({419,268,90},87,-52);H.EchoDelay=1;break;
    case 10:
        if (!H.Observed.Contains("before turn"))
        {
            Shot("Displaced");H.Observed.Add("before turn");--H.EchoCase;return;
        }
        Prepare();
        D.Check(Allowed(*Find("Bars")),TEXT("unobserved window eligible"));
        Begin(*Find("Bars"));break;
    case 11: case 15: Move({237,257,90},-90);H.EchoDelay=.6;break;
    case 12:
        D.Check(!H.Props["Watcher"]->IsHidden(),TEXT("window appears"));
        Shot("Window");break;
    case 13: Move({237,83,90},-90);break;
    case 14:
        if (H.Observed.Contains("return")) { Prepare();Begin(*Find("Bars"));break; }
        D.Check(H.Props["Watcher"]->IsHidden() && !Q.WindowStartle,TEXT("approach dismisses watcher"));
        Move({237,257,90},90);
        Q.Clock+=105;Prepare();H.EchoDelay=.85;
        --H.EchoCase;
        H.Observed.Add("return");
        break;
    case 16: Shot("Stare");H.EchoDelay=1.55;break;
    case 17:
        D.Check(Q.WindowStartle && Q.Active.IsNone(),TEXT("stare triggers knock"));
        if (!Q.Active.IsNone()) Finish(true);
        Move({575,244,90},0);
        H.EchoDelay=1;break;
    case 18: case 23:
        Prepare();
        D.Settings->Reduced=I==23;
        D.Check(Allowed(*Find("Approach")),I==18?TEXT("passage clear"):TEXT("hall clear"));
        Begin(*Find("Approach"));H.EchoDelay=1.1;break;
    case 19: case 24:
        D.Check(D.RoomGain==0 && H.Props["Visitor"]->IsHidden(),TEXT("silence before appearance"));
        Shot(I==19?"Quiet":"ReducedQuiet");H.EchoDelay=.91;break;
    case 20: case 25:
        D.Check(!H.Props["Visitor"]->IsHidden(),TEXT("visitor arrives"));
        Shot(I==20?"Visitor":"ReducedVisitor");H.EchoDelay=1.02;break;
    case 21: case 26:
        D.Check(!Find("Approach")->CanInterrupt && Interact("Friend") && Q.Active=="Approach",TEXT("rush uninterrupted"));
        Shot(I==21?"Approach":"ReducedRush");H.EchoDelay=2.1;break;
    case 22: case 27:
    {
        Prepare();
        D.Check(D.RoomGain==1 && H.Props["Visitor"]->IsHidden() && !Allowed(*Find("Approach")),TEXT("room restored and major capped"));
        auto* Loaded=Cast<UHomeSave>(UGameplayStatics::LoadGameFromSlot(H.Slot(),0));
        D.Check(Loaded && Loaded->Echo.Barks==3 && Loaded->Echo.Moved.Contains("Glide") &&
            Loaded->Echo.Until.FindRef("Approach")>Q.Clock && Loaded->Echo.Stream==Q.Stream,TEXT("saved counters damage cooldown stream"));
        if (I==22)
        {
            Move({160,220,90},0);
            Q.Counts.Remove("Approach");Q.Until.Remove("Approach");
        }
        else Shot("Restored");
        H.EchoDelay=.8;break;
    }
    case 28: case 30: case 32:
        Move(I==28?FVector(209,239,90):I==30?FVector(785,246,90):FVector(771,449,90),I==28?39:180);
        Q.Screamed=false;
        Chapter(Stage::Chair);Q.Time=3.02;
        D.Check(!Pick(),TEXT("no optional event during chair"));break;
    case 29: case 31: case 33:
        D.Check(Q.Screamed && H.Props["HallChair"]->GetActorLocation().Equals({738,540,0},1),
            FString::Printf(TEXT("chair recovery room %d"),Room()));break;
    case 34:
        Move({818,543,90},65);
        Chapter(Stage::Water);
        Q.Nearby=12.9;
        break;
    case 35:
        D.Check(Q.Stage==Stage::Calm && !Q.GaveWater,TEXT("stay nearby alternative"));
        Q.Stage=Stage::Distress;
        Move({300,230,90},0);
        H.EchoDelay=.5;
        break;
    case 36:
    {
        Prepare();
        D.Check(Q.WindowStartle && Q.Counts.FindRef("Bars")==2,TEXT("stare and approaches counted"));
        D.Check(Notice({760,42,141},6)==ENotice::Occluded,TEXT("closed bedroom occludes sample"));
        int Volume=D.Settings->Scares;
        D.Settings->Scares=0;
        Sound("Tap",Here(),1);
        D.Check(Voices[0]->VolumeMultiplier==0,TEXT("scare volume zero"));
        D.Settings->Scares=Volume;
        for (FName Id:{FName("Cupboard"),FName("Steel"),FName("Tumbler"),FName("PrintFall"),FName("SeatShift")})
        {
            Begin(*Find(Id));
            Play(.35f);
            Finish(true);
        }
        D.Check(Q.Moved.Num()==6 && !Q.Moved.Contains("News") && !Q.Moved.Contains("Portrait") &&
            !Q.Moved.Contains("Lighter") && !Q.Moved.Contains("Phone") && !Q.Moved.Contains("HallChair"),TEXT("interrupted props settle safely"));
        Q.Clock+=220;
        Prepare();
        D.Check(Pick()!=nullptr,TEXT("late exploration still eligible"));
        Q.Mani.X=-50;Follow(.016f);
        D.Check(Q.Mani.X==451,TEXT("invalid companion position recovers"));
        // A delayed player returns after missing the slide. Exercise the real scheduler.
        Q.Mani={757,646,0};
        Q.Counts.Remove("Approach");
        Q.Until.Remove("Approach");
        Q.HasWater=false;
        Q.Screamed=true;
        Q.Time=0;
        Q.HintAt=Q.Clock+18; // The simulated 220 s jump must not expire the hint immediately.
        Q.Next=Q.Clock+1;
        Q.Moderate=Q.Major=0;
        Q.Stream=Q.Seed;
        Q.Tension=.93f;
        Move({575,244,90},0);
        H.EchoDelay=1;
        break;
    }
    case 37:
        if (Q.Active.IsNone() && Q.Time<10)
        {
            --H.EchoCase;
            H.EchoDelay=.1;
            break;
        }
        D.Check(!Q.Active.IsNone(),TEXT("late player receives a scheduled event"));
        UE_LOG(LogTemp,Display,TEXT("OSAI delayed event=%s focus=%s freeze=%.2f dialogue=%.2f"),
            *Q.Active.ToString(),*H.Target.ToString(),Freeze,H.Remaining);
        H.EchoDelay=5.2;
        break;
    case 38:
        if (!Q.Active.IsNone()) Finish(true);
        D.Check(D.RoomGain==1 && Q.Stage==Stage::Distress,TEXT("late event leaves comfort available"));
        Move({809,533,90},66,-34);
        Interact("Friend");
        H.EchoDelay=1;
        break;
    case 39:
    {
        D.Check(Q.Stage==Stage::Listen && H.Target.IsNone(),TEXT("delayed return starts protected conversation"));
        FVector Feet=Here();Feet.Z=0;
        D.Check(FMath::PointDistToSegment(Q.Mani,Feet,Q.Selva)>53,TEXT("companion stands aside"));
        Shot("Return");
        H.EchoDelay=.65;
        break;
    }
    case 40:
    {
        UE_LOG(LogTemp,Display,TEXT("DEADAIR END errors=%d study=%d"),D.Errors,Selections);
        D.bTest=false;
        FPlatformMisc::RequestExit(false);break;
    }
    }
#endif
}
