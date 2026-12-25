#include "Home.h"
#include "UnrealClient.h"
#include "Awakening.h"
#include "Ending.h"
#include "Ritual.h"
#include "Horror.h"
#include "LineStory.h"
#include "Friends.h"
#include "Broadcast.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"

bool UHomeOpening::Stationary() const {return Sat || (Ending && Ending->Held()) || (Wake && Wake->Held()) || (Call && Call->Held());}

FString UHomeOpening::Slot() const
{
    if (D->ActorHasTag("Line"))
    {
        FString Prefix=D->FinalRoute?TEXT("FinalAir"):D->WakeRoute?TEXT("Wake"):TEXT("Minsaram");
        if (!D->bTest) return Prefix+TEXT("_v1");
        if (D->RunMode=="Recall")
        {
            int32 Beat=0;
            FParse::Value(FCommandLine::Get(),TEXT("RecallBeat="),Beat);
            return Prefix+FString::Printf(TEXT("_Proof_%d"),Beat);
        }
        return Prefix+TEXT("_QA_")+(D->RunMode=="Recover"?FString("Walk"):D->RunMode);
    }
    if (D->ActorHasTag("Echo"))
    {
        if (D->bTest && D->RunMode=="Take") return TEXT("Osai_Take_v1");
        if (D->bTest && D->RunMode=="Study") return TEXT("Osai_Study_v1");
        return D->bTest?TEXT("Osai_QA_v1"):TEXT("Osai_Night_v1");
    }
    if (D->ActorHasTag("Ritual")) return D->bTest?TEXT("Iravu_QA_v1"):TEXT("Iravu_Night_v1");
    if (D->ActorHasTag("Cast")) return D->bTest?TEXT("Kootam_QA_v1"):TEXT("Kootam_Evening_v1");
    if (D->ActorHasTag("Evening")) return D->bTest?TEXT("Marina_QA_v1"):TEXT("Marina_Evening_v1");
    return D->bTest ? TEXT("Home_QA_v1") : TEXT("Home_Evening_v1");
}

void UHomeOpening::Start(ABroadcastDirector* Owner,bool Resume)
{
    D=Owner;
    PC=GetWorld()->GetFirstPlayerController();
    D->Title=!Resume && (!D->bTest || UGameplayStatics::HasOption(GetWorld()->GetAuthGameMode()->OptionsString,TEXT("AfterCredits")))
        && !UGameplayStatics::HasOption(GetWorld()->GetAuthGameMode()->OptionsString,TEXT("NewAir"));
    D->Fade=1;
    Props=D->Objects;
    for (TActorIterator<AActor> It(GetWorld());It;++It)
    {
        if (D->ActorHasTag("Ritual") && (It->ActorHasTag("RitualProp") || It->ActorHasTag("EveningProp"))) Props.Add(It->Tags[1],*It);
        if (It->ActorHasTag("EchoProp"))
        {
            FName Id=It->Tags[1];
            if (Id!="Drape" || !Props.Contains(Id) || (*It)->GetActorLocation().X<Props[Id]->GetActorLocation().X)
                Props.Add(Id,*It);
        }
        if (It->ActorHasTag("HomeProp")) Props.Add(It->Tags[1],*It);
        if (It->ActorHasTag("HomeStack")) Props.Add("Stack",*It);
    }
    for (auto& Pair:Props) Base.Add(Pair.Key,Pair.Value->GetActorTransform());
#if !UE_BUILD_SHIPPING
    if (D->Signal && D->bTest) FParse::Value(FCommandLine::Get(),TEXT("AirLines="),ReviewLines);
#endif
    if (Resume) Facts=Cast<UHomeSave>(UGameplayStatics::LoadGameFromSlot(Slot(),0));
    if (!Facts) Facts=NewObject<UHomeSave>(this);
    else
    {
        Resuming=Seated();
        PC->GetPawn()->SetActorLocation(Facts->Position,false,nullptr,ETeleportType::TeleportPhysics);
        PC->SetControlRotation(Facts->Look);
        Tell(TEXT("Evening restored"));
    }
    D->State->bPower=Facts->TV;
    D->Circuit();
    D->SetDoor(Facts->Open?1:0);
    if (D->ActorHasTag("Cast"))
    {
        CastTeam=MakeShared<FFriends>(*this);
        CastTeam->Start();
    }
    if (D->ActorHasTag("Ritual") && !CastTeam->Studio)
    {
        Ritual=MakeShared<FRitual>(*this);
        Ritual->Start();
        if (D->ActorHasTag("Echo"))
        {
            Horror=MakeShared<FHorror>(*this);
            Horror->Init();
            if (D->ActorHasTag("Line"))
            {
                Call=MakeShared<FLineStory>(*this);
                Call->Init();
                if (D->WakeRoute) Wake=MakeShared<FAwakening>(*this);
                if (D->FinalRoute)
                {
                    Ending=MakeShared<FEnding>(*this);
                    Ritual->Flick=Facts->Final.Ignition;
                    if (EndingBeat()!=EFinalBeat::Recovery) Remaining=0;
                }
            }
        }
    }
    StartSignal();
    Present(0);
    if (Ritual && Seated()) Ritual->Tick(0);
    if (CastTeam) CastTeam->Tick(0);
}

void UHomeOpening::Tell(FString Text,FString English)
{
    if (Ritual)
    {
        Text.ReplaceInline(TEXT("Meena"),TEXT("Mani"));
        Text.ReplaceInline(TEXT("lamp pakkam"),TEXT("kattil pakkam"));
        English.ReplaceInline(TEXT("By the bedroom lamp"),TEXT("On the end of the bed"));
        English.ReplaceInline(TEXT("Look beside the lamp"),TEXT("Look on the quilt"));
    }
    if (CastTeam && Line==Text && Remaining>.25f) return;
    Line=Text;
    Translation=English;
    Remaining=English.IsEmpty()?3.5f:5.5f;
    if (CastTeam)
    {
        FString Name,Words;
        if (!English.IsEmpty() && Text.Split(TEXT("   /   "),&Name,&Words))
        {
            CastTeam->Speaker=Name=="Mani"?FName("Meena"):FName(*Name);
            Remaining=FMath::Clamp(1.5f+English.Len()*.078f,3.2f,6.f);
        }
        else CastTeam->Speaker=NAME_None;
        CastTeam->Spoken=Age;
    }
    Quiet=0;
}

void UHomeOpening::Save()
{
    if (D->RunMode=="Record" || (D->bTest && D->RunMode=="Recall")) return;
    if (Ending) Facts->Final.Ignition=Ritual->Flick;
    Facts->Position=PC->GetPawn()->GetActorLocation();
    Facts->Look=PC->GetControlRotation();
    if (!UGameplayStatics::SaveGameToSlot(Facts,Slot(),0)) Tell(TEXT("Could not save this evening."));
}

void UHomeOpening::Help()
{
    if (Facts->Served) Tell(TEXT("Meena   /   Saapdalaam, vaa."),TEXT("Come eat with us."));
    else if (Facts->Prep<=EPrep::Asked)
        Tell(TEXT("Meena   /   Kitchen-la irukken. Kaai kazhuvi thariya?"),TEXT("I'm in the kitchen. Rinse the vegetables by the window?"));
    else if (Facts->Prep==EPrep::Washed)
        Tell(TEXT("Meena   /   Board-la vechu narukku."),TEXT("Chop them on the board beside me."));
    else if (Facts->Prep==EPrep::Hurt)
        Tell(TEXT("Meena   /   Aiyo! Bedroom-la first aid box irukku."),TEXT("You're bleeding! By the bedroom lamp, there's a first-aid box."));
    else if (Facts->Prep==EPrep::Dressing)
        Tell(TEXT("Meena   /   Viral-la suthu da."),TEXT("Wrap it around your finger. Press F."));
    else if (!Facts->Cable)
        Tell(TEXT("Ravi   /   En charger enga da? Paper pakkathula paaru."),TEXT("Seen my charger? Look beside the newspaper."));
    else if (!Facts->Delivered)
        Tell(TEXT("Ravi   /   Inga kudu da, TV pakkam."),TEXT("Pass it here, by the TV."));
    else if (!Facts->Plates)
        Tell(TEXT("Meena   /   Jannal pakkam steel thattu irukku."),TEXT("Grab the steel plates by the kitchen window."));
    else Tell(TEXT("Meena   /   Paayila vai. Naalu per dhaan."),TEXT("Set four places on the mat near the TV."));
}

void UHomeOpening::Use()
{
    if (Target.IsNone()) return;
    auto& F=*Facts;
    const FName Id=Target;
    if (CastTeam) CastTeam->Act(Id);
    D->Sound("Snap",Props[Id],.19f);
    if (Id=="Meena")
    {
        if (F.Prep==EPrep::Waiting) F.Prep=EPrep::Asked;
        Help();
    }
    else if (Id=="Veg" && F.Prep==EPrep::Asked)
    {
        F.Prep=EPrep::Washed;
        D->Sound("Wash",Props[Id],.47f);
        Help();
    }
    else if (Id=="Prep" && F.Prep==EPrep::Washed)
    {
        F.Prep=EPrep::Hurt;
        D->Sound("Chop",Props[Id],.7f);
        Help();
    }
    else if (Id=="Box")
    {
        if (F.Prep==EPrep::Hurt) {F.Prep=EPrep::Dressing; Help();}
        else Tell(TEXT("Cotton, iodine and a roll of gauze."));
    }
    else if (Id=="Wire")
    {
        F.Cable=true;
        Tell(TEXT("Ravi's phone charger. He's watching TV."));
    }
    else if (Id=="Ravi")
    {
        if (F.Cable && !F.Delivered)
        {
            F.Delivered=true;
            Tell(TEXT("Ravi   /   Thanks da. Oru bar dhaan irukku."),TEXT("Thanks. One bar left. Just in time."));
        }
        else if (!F.Delivered)
            Tell(TEXT("Ravi   /   Charger eduthu thariya?"),TEXT("Could you fetch my charger? By the paper."));
        else Tell(TEXT("Ravi   /   Match aarambichiduchaa?"),TEXT("Has the match started yet?"));
    }
    else if (Id=="Selva")
    {
        F.Forecast=true;
        Tell(TEXT("Selva   /   Innum moonu naal mazhaiyaam."),TEXT("Three more days of this rain, they say."));
    }
    else if (Id=="Arun") Tell(TEXT("Arun   /   Konjam fever maadhiri irukku."),TEXT("I feel a little feverish. I'll lie down soon."));
    else if (Id=="News") Tell(TEXT("MADRAS MAIL     /     MORE RAIN AHEAD     /     23 OCT 1998"));
    else if (Id=="Portrait") Tell(TEXT("Marina Beach, May '98. All five of us."));
    else if (Id=="Door")
    {
        F.Open=true;
        D->Sound("Hinge",Props[Id]);
        Tell(TEXT("The bedroom door swings inward."));
    }
    else if (Id=="TV")
    {
        D->State->bPower=F.TV=!F.TV;
        D->Circuit();
        Tell(F.TV?TEXT("Local cable   /   Marina seafront"):TEXT("The television clicks off."));
    }
    else if (Id=="Stack" && F.Prep==EPrep::Wrapped && F.Delivered)
    {
        F.Plates=true;
        D->Sound("Dishes",Props[Id],.6f);
        Help();
    }
    else if (Id=="Mat" && F.Plates && F.SleepTime>=6)
    {
        F.Served=true;
        D->Sound("Dishes",Props[Id],.53f);
        D->State->bPower=F.TV=true;
        D->Circuit();
        Tell(TEXT("Meena   /   Saapadu ready!"),TEXT("Dinner's ready! Leave Arun a little rice."));
    }
    else if (Id=="Mat" && F.Plates) Tell(TEXT("Let Arun get to bed first."));
    else if (F.Prep==EPrep::Waiting) Tell(Ritual?TEXT("Mani is cooking. I should ask if he needs help."):TEXT("Meena is cooking. I should ask if she needs help."));
    else Help();
    Save();
}

void UHomeOpening::Advance(float Dt)
{
#if !UE_BUILD_SHIPPING
    // Keep the restored camera, lamp and actors still across light comparisons.
    if (D->bTest && D->Signal && D->RunMode=="LightCosts" && Age>.75f)
    {
        Verify(Dt);
        return;
    }
#endif
    Age+=Dt;
    Quiet+=Dt;
    Remaining-=Dt;
    auto& F=*Facts;
    auto Press=[this](FKey K){return PC->WasInputKeyJustPressed(K);};
    if (CastTeam && CastTeam->Studio)
    {
        CastTeam->Tick(Dt);
        if (D->bTest) Verify(Dt);
        return;
    }
    if (EndingBeat()==EFinalBeat::Recovery && CastTeam && F.Prep==EPrep::Wrapped && Press(EKeys::I)) CastTeam->Act("Inspect");
    if (EndingBeat()==EFinalBeat::Credits && Press(EKeys::R))
    {
        UGameplayStatics::OpenLevel(this,FName(*UGameplayStatics::GetCurrentLevelName(this,true)),true,TEXT("FinalAir?NewAir"));
        return;
    }
    if (Press(EKeys::R)) {D->ReloadPuzzle(false); return;}
    if (Press(EKeys::F9))
    {
        if (UGameplayStatics::DoesSaveGameExist(Slot(),0)) {D->ReloadPuzzle(true);return;}
        Tell(TEXT("No saved evening yet."));
    }
    if (Press(EKeys::F5)) {if (EndingBeat()==EFinalBeat::Recovery && (!Call || Remaining<=0)) Tell(TEXT("Evening saved"));Save();}
    if (!F.Entered && PC->GetPawn()->GetActorLocation().X>22)
    {
        F.Entered=true;
        Tell(TEXT("Meena   /   Vandhutiya? Kitchen-ku vaa, konjam help pannu."),TEXT("You're home! Come give me a hand in the kitchen."));
        Save();
    }
    if (F.Entered && !F.Served)
    {
        Focus();
        if (F.Prep==EPrep::Dressing)
        {
            Prompt=TEXT("F    Wrap finger");
            if (Press(EKeys::F))
            {
                F.Prep=EPrep::Wrapped;
                if (CastTeam) CastTeam->Act("Wrap");
                D->Sound("Snap",Props["Box"],.21f);
                Tell(TEXT("Arun   /   Naan konjam padukkaren."),TEXT("I'm going to lie down. Eat without me."));
                Save();
            }
        }
        else if (Press(EKeys::E)) Use();
        else if (Quiet>(CastTeam?24+FMath::Min(3,Hints)*12:24) || (F.Prep==EPrep::Wrapped && Quiet>5.8f && !GuideShown))
        {
            GuideShown=F.Prep==EPrep::Wrapped;
            ++Hints;
            if (F.Prep==EPrep::Waiting) Tell(TEXT("Meena   /   Inga vaa da."),TEXT("Come to the kitchen, across the hall on your right."));
            else if (Hints>1 && F.Prep==EPrep::Hurt)
                Tell(TEXT("Meena   /   Hall-la left, appuram lamp pakkam."),TEXT("The bedroom is on the left from the living room. Look beside the lamp."));
            else if (Hints>1 && F.Prep==EPrep::Wrapped && !F.Cable)
                Tell(TEXT("Ravi   /   Table-la paaru da."),TEXT("On the dining table. Black cable, just beside the paper."));
            else Help();
        }
    }
    else Prompt.Reset();
    Present(Dt);
    if (Ritual && Seated()) Ritual->Tick(Dt);
    else if (Ritual) Ritual->Television();
    if (CastTeam) CastTeam->Tick(Dt);
    UpdateSignal();
    if (D->bTest)
    {
        Verify(Dt);
#if !UE_BUILD_SHIPPING
        // Silent, fixed-step viewport samples for a short movement study.
        // Preserve priority of every named regression capture.
        if (D->Signal && D->RunMode=="Test" && FParse::Param(FCommandLine::Get(),TEXT("CastReel")))
        {
            static int Frame=0;
            const TCHAR* Clip=nullptr;
            if (Step==10 || Step==11) Clip=TEXT("01Cook");
            if (Step==30 || Step==31) Clip=TEXT("02Walk");
            if (Step>=60 && F.Night==ENight::Dinner && F.Elapsed>7 && F.Elapsed<10) Clip=TEXT("03Dinner");
            if (F.Night==ENight::Dance && F.Elapsed>3.5 && F.Elapsed<7) Clip=TEXT("04Dance");
            if (F.Echo.Stage==ERespite::Chair && F.Echo.Time<4.6) Clip=TEXT("05Chair");
            if (F.Wake.Beat==EWake::Rise && F.Wake.Time<6.5) Clip=TEXT("06Rise");
            if (F.Wake.Beat==EWake::Reach) Clip=TEXT("07Reach");
            if (F.Final.Beat==EFinalBeat::Street && F.Final.Time>1.5 && F.Final.Time<6) Clip=TEXT("08Street");
            if (++Frame%2==0 && Clip && !FScreenshotRequest::IsScreenshotRequested())
            {
                FString File=FPaths::ProjectSavedDir()/TEXT("Phase2B/Shots")/FString::Printf(TEXT("Reel%s%06d.png"),Clip,Frame);
                FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(File),false,false,false);
            }
        }
        if (D->Signal && FScreenshotRequest::IsScreenshotRequested() && !FilmStart)
        {
            FVector Eye; FRotator View;
            PC->GetPlayerViewPoint(Eye,View);
            UE_LOG(LogTemp,Display,TEXT("CAMERA %s %s %s night=%d line=%d wake=%d ending=%d outage=%d flame=%d preset=%d reduced=%d"),
                *FPaths::GetBaseFilename(FScreenshotRequest::GetFilename()),*Eye.ToString(),*View.ToString(),int(F.Night),int(F.WireStory.Beat),
                int(F.Wake.Beat),int(F.Final.Beat),int(D->Outage),int(F.Lit),D->Settings->Picture,int(D->Settings->Reduced));
        }
        if (D->Signal && D->RunMode=="Walk" && Call)
        {
            int Id=F.Night==ENight::Questions?300:F.Night==ENight::Dark?301:F.Night==ENight::Dance?302:F.Night==ENight::Storm?303:0;
            if (Id && F.Elapsed>.2 && !Observed.Contains(FString::FromInt(Id)))
            {
                Observed.Add(FString::FromInt(Id));
                Save();
                Call->Proof(Id);
            }
        }
#endif
    }
}
