#include "LineStory.h"
#include "Ending.h"
#include "Awakening.h"
#include "Horror.h"
#include "Ritual.h"
#include "Broadcast.h"
#include "Components/AudioComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundWave.h"

namespace
{
using Beat=ELineBeat;
struct FExchange {Beat At; double Delay; const TCHAR *Spoken,*English; float Length;};
const FExchange Lines[]={
{Beat::Lift,0,TEXT("Karthik   /   Oru nimisham, Mani."),TEXT("Hang on, Mani."),1.8f},
{Beat::Speak,0,TEXT("Karthik   /   Anna, enga veetla current poiduchu. Konjam vandhu paaka mudiyuma?"),TEXT("We've lost power. Could you come take a look?"),4.6f},
{Beat::Visit,0,TEXT("Electrician   /   Enna thambi? Ippo dhaane unga veetukku vandhuttu ponen?"),TEXT("What? I was just at your flat."),4.6f},
{Beat::Visit,4.85,TEXT("Karthik   /   Enna na solreenga?"),TEXT("What do you mean?"),2.4f},
{Beat::Visit,7.5,TEXT("Electrician   /   Neenga dhaane enakku phone panneenga? Vandhu fuse repair pannitten."),TEXT("You called me, remember? I came over and fixed the fuse."),5.2f},
{Beat::Visit,13,TEXT("Karthik   /   Anna, neenga eppo vandheenga?"),TEXT("When did you come here?"),2.7f},
{Beat::Payment,0,TEXT("Electrician   /   Neeye enakku ambadhu rooba kudutha."),TEXT("You paid me fifty rupees yourself."),3.1f},
{Beat::Payment,3.25,TEXT("Electrician   /   Ippo dhaan unga veetla irundhu kelambunen."),TEXT("I've only just left your place."),3.3f},
{Beat::Pocket,0,TEXT("Karthik   /   Anna... naanga yaarume ungala paakalaye."),TEXT("But none of us saw you here..."),3.4f},
{Beat::Pocket,3.75,TEXT("Karthik   /   Dei Mani... kaasu kaanom da."),TEXT("Mani... my money's gone."),2.9f},
{Beat::Pocket,6.95,TEXT("Mani   /   Enna da solra?"),TEXT("What are you saying?"),2.2f},
{Beat::Pocket,9.5,TEXT("Karthik   /   En pocket-la ambadhu rooba irundhuchu da. Ippo illa."),TEXT("I had fifty rupees in my pocket. It's gone."),4.5f},
{Beat::Pocket,15,TEXT("Karthik   /   Hello? Anna? Hello?"),TEXT("Hello? Are you there?"),2.2f},
{Beat::Search,0,TEXT("Mani   /   Naan kathavu pakkathula dhaane irundhen. Yaarume varala da."),TEXT("I was right by the door. Nobody came in."),4.7f},
{Beat::Search,5.2,TEXT("Mani   /   Avan repair pannitten nu solraan. Aana current varave illa."),TEXT("He says he fixed it. We've still got no power."),4.4f},
{Beat::Search,10,TEXT("Mani   /   Line-um pochu... vaa, fuse box-a poi paapom."),TEXT("The line's dead too. Let's check the fuse box."),4},
{Beat::Missing,0,TEXT("Karthik   /   Andha poo maadhiri irukkume... inga kaanome."),TEXT("There used to be a little flower here. It's missing."),4},
{Beat::Missing,4.4,TEXT("Mani   /   Innoru piece phone keezha drawer-la vechen da."),TEXT("I put the spare in the drawer under the phone."),4.2f},
{Beat::Drawer,.9,TEXT("Karthik   /   Idhu dhaan. Adhe poo."),TEXT("Here. The same flower."),2.7f},
{Beat::Return,4,TEXT("Mani   /   Selva? ... Dei, oru vaartha pesu da."),TEXT("Selva? ... Say something, please."),3.8f},
{Beat::Grief,1.5,TEXT("Karthik   /   Selva... dei, enna paaru."),TEXT("Selva... look at me."),3.3f},
{Beat::Grief,5,TEXT("Mani   /   Ippo dhaane pesinaan... Selva!"),TEXT("He was talking to us just now... Selva!"),3.9f},
{Beat::Grief,10,TEXT("Karthik   /   Moochu illa, Mani... avan poittaan."),TEXT("He's not breathing, Mani... he's gone."),4.1f},
{Beat::Grief,15,TEXT("Mani   /   Arun... avan ulla thaniya irukkaan da."),TEXT("Arun... he's in there all alone."),4},
{Beat::Ready,.4,TEXT("Mani   /   Enna vittu pogaadha. Velicham venum da."),TEXT("Stay with me. We need the lights back."),4.1f},
{Beat::Power,.25,TEXT("Mani   /   Vandhuduchu... appaadaa. Konjam iru da."),TEXT("It's back... thank God. Just give me a minute."),5}
};
// Zero means wait for the player. No automatic crossing of the discovery gate.
constexpr double LineSpan[]={0,1,2.9,4.85,16,6.65,17.25,5.8,0,0,2.2,0,20,0,2.3,0};
static_assert(UE_ARRAY_COUNT(LineSpan)==int(Beat::Power)+1);
}
FLineStory::FLineStory(UHomeOpening& O):H(O),F(*O.Facts),State(F.WireStory),D(*O.D),R(*O.Horror){}

void FLineStory::Init()
{
    // Also disable actor-level collision so the tool stays scenery under profile changes.
    H.Props["KitchenTool"]->SetActorEnableCollision(false);
    Loop=NewObject<UAudioComponent>(&D);
    Loop->bAutoActivate=false;
    Loop->bAutoDestroy=false;
    Loop->bOverrideAttenuation=true;
    Loop->AttenuationOverrides.bSpatialize=true;
    Loop->AttenuationOverrides.AttenuationShapeExtents=FVector(90,0,0);
    Loop->AttenuationOverrides.FalloffDistance=760;
    Loop->RegisterComponent();
    for (FName Id:{FName("LineBed"),FName("RadioAir")}) D.Sounds.FindChecked(Id)->bLooping=true;
    Rebuilding=H.Resuming;
#if !UE_BUILD_SHIPPING
    if (D.bTest && (D.RunMode=="Take" || D.RunMode=="Probe"))
    {
        F.Echo.Stage=ERespite::Office;
        if (D.RunMode=="Probe" && !D.WakeRoute) UGameplayStatics::SetGlobalTimeDilation(&D,3);
        F.Echo.Screamed=F.Echo.SawChair=F.Echo.GaveWater=true;
        F.Echo.Mani={195,232,0};
        F.Echo.Time=9;
        F.ReadPhoto=F.ReadPaper=true;
        State.Shown=true;State.Time=9;
        H.PC->GetPawn()->SetActorLocation({165,314,90});
        H.PC->SetControlRotation(FRotator(-42,165,0));
    }
#endif
    if (F.Echo.Stage==ERespite::Office)
    {
        H.Props["HallChair"]->SetActorEnableCollision(false);
        H.Props["HallChair"]->SetActorLocationAndRotation(FVector(738,540,0),FRotator(0,47,0));
    }
}
void FLineStory::Proof(int Id)
{
#if !UE_BUILD_SHIPPING
    if (D.bTest && D.RunMode=="Walk")
        UGameplayStatics::SaveGameToSlot(&F,(D.FinalRoute?FString(TEXT("FinalAir")):D.WakeRoute?FString(TEXT("Wake")):FString(TEXT("Minsaram")))+FString::Printf(TEXT("_Proof_%d"),Id),0);
#endif
}
bool FLineStory::Held() const
{
    return (State.Beat>=B::Lift && State.Beat<=B::Cut && !(State.Beat==B::Cut && State.Time>1.2))
        || State.Beat==B::Drawer || State.Beat==B::Fit;
}
bool FLineStory::Locked() const
{
    auto V=State.Beat;
    return F.Final.Beat!=EFinalBeat::Recovery || (H.Wake && F.Wake.Beat>=EWake::Signal && F.Wake.Beat<EWake::Still) || Held() || (V==B::Available && State.Time<5.5 && F.Echo.Stage==ERespite::Office)
        || (V==B::Ready && State.Time<4.6) || (V==B::Return && State.Time<1.5)
        || V==B::Cut || V==B::Grief || (V==B::Search && State.Time<14)
        || (V==B::Missing && State.Time<8.7) || (V==B::Power && State.Time<5.4);
}
bool FLineStory::Free() const
{
    return !Locked() && (State.Beat==B::Search || State.Beat==B::Missing || State.Beat==B::Ready);
}
void FLineStory::Tea(double Before,double T)
{
    auto Cross=[&](double Edge){return Before<Edge && T>=Edge;};
    if (Cross(3)) R.Talk(TEXT("Ravi   /   Dei, naalaikku tea kudikka kaasu irukka?"),TEXT("Got any money left for tea tomorrow?"),2.8f);
    if (Cross(5.8))
    {
        R.Sound("PaperFold",R.Here(),.33f);
        R.Talk(TEXT("Karthik   /   Ambadhu rooba irukku da. Paathukalaam."),TEXT("I've got fifty rupees. We'll manage."),3.6f);
    }
    if (Cross(10)) R.Talk(TEXT("Mani   /   Tea en selavu da. Nee saapdu."),TEXT("Tea's on me. Eat up."),2.8f);
    if (Cross(9.7))
    {
        State.Shown=true;
        H.Save();Proof(90);
    }
}
void FLineStory::Replay(double Last)
{
    for (const auto& L:Lines)
        if (State.Beat==L.At && Last<L.Delay && State.Time>=L.Delay && State.Time<L.Delay+L.Length)
        {
            R.Talk(L.Spoken,L.English,float(L.Length+L.Delay-State.Time));
            if (D.bTest) UE_LOG(LogTemp,Display,TEXT("LINE speech=%d at=%.2f %s"),int(State.Beat),L.Delay,L.English);
        }
}
void FLineStory::Begin(B Next)
{
    if (!F.Echo.Active.IsNone()) R.Finish(true);
    State.Beat=Next;State.Time=0;State.Hint=0;State.Reminder=Next==B::Ready?7:18;
    H.Remaining=0;H.Target=NAME_None;H.Prompt.Reset();
    F.Echo.Next=FMath::Max(F.Echo.Next,F.Echo.Clock+10);
    auto At=[&](FName Key){return H.Props[Key]->GetActorLocation();};
    if (Next==B::Lift) R.Sound("Lift",At("Phone"),.58f);
    if (Next==B::Connect) R.Sound("LineTone",At("Phone"),.29f);
    if (Next==B::Payment) R.Sound("Pocket",R.Here(),.4f,1);
    if (Next==B::Pocket) {State.Empty=true;R.Sound("Pocket",R.Here(),.5f,1);}
    if (Next==B::Cut)
    {
        R.Sound("CutLine",At("Phone"),.52f);
        R.Voices[1]->Stop();R.Voices[2]->Stop();
        for (auto& Item:D.OneShots) if (auto* A=Item.Key.Get()) A->Stop();
    }
    if (Next==B::Missing) R.Sound("Inlay",At("Socket"),.38f);
    if (Next==B::Drawer) R.Sound("DrawerSlide",At("Drawer"),.57f);
    if (Next==B::Return) R.Sound("Inlay",R.Here(),.42f);
    if (Next==B::Grief) {R.Sound("DropRoom",F.Echo.Selva,.35f);H.Props["Friend"]->SetActorLocation(F.Echo.Selva+FVector(0,0,89));}
    if (Next==B::Fit) R.Sound("SeatSeal",At("Socket"),.65f);
    if (Next==B::Power)
    {
        F.Lit=false;D.Outage=false;
        R.Sound("ReturnFan",{725,224,228},.52f);
    }
    if (D.bTest) UE_LOG(LogTemp,Display,TEXT("LINE beat=%d empty=%d silent=%d marks=%d"),int(Next),State.Empty,State.Silent,F.Marks);
    Replay(-1);
    H.Save();Proof(int(Next));
}
bool FLineStory::Use(FName Key)
{
    if (Locked()) return true;
    if (H.Wake && State.Beat==B::Power)
    {
        if (Key=="Exit") {H.Tell(TEXT("Still locked."));return true;}
        if (Key=="Door") {H.Tell(F.Wake.Beat>=EWake::Door?TEXT("The bedroom is open."):TEXT("Still locked."));return true;}
        if (Key=="Portrait" && F.Marks==7) {H.Tell(TEXT("Ravi. Selva. Mani."));return true;}
    }
    B V=State.Beat;
    if (Key=="Phone")
    {
        if (V==B::Available) Begin(B::Lift);
        else {R.Sound("Lift",H.Props[Key]->GetActorLocation(),.33f);H.Tell(TEXT("No dial tone."));}
    }
    else if (Key=="Socket")
    {
        if (V==B::Search) Begin(B::Missing);
        else if (V==B::Ready && F.Marks==6 && F.Warning && State.Silent) Begin(B::Fit);
        else if (V==B::Available) H.Tell(TEXT("Still dark. Mani knows someone who might help."));
        else if (V==B::Missing) H.Tell(TEXT("An empty flower-shaped recess."));
        else if (V==B::Power) H.Tell(TEXT("The fan is turning again."));
        else R.Talk(TEXT("Mani   /   Selva kitta polam da. Avan sathame kaanom."),TEXT("Let's check on Selva. He's gone quiet."),3.6f);
    }
    else if (Key=="Drawer")
    {
        if (V==B::Missing) Begin(B::Drawer);
        else if (V<B::Missing) H.Tell(TEXT("Phone bills and some old keepsakes."));
        else H.Tell(TEXT("Only the bills are left."));
    }
    else if (Key=="Friend")
    {
        if (!State.Silent && V<B::Missing) R.Talk(TEXT("Selva   /   Naan inga dhaan iruppen da."),TEXT("I'm staying here."),2.8f);
        else if (!State.Silent) H.Tell(TEXT("Selva turns away."));
        else if (!Found()) Begin(B::Grief);
        else H.Tell(TEXT("He doesn't answer."));
    }
    else if (Key=="Portrait" && F.Marks==6)
    {
        State.ReadBoth=true;H.Tell(TEXT("Ravi. Selva. Two red crosses."));
    }
    else if (Key=="Latch" && V==B::Power) H.Tell(TEXT("The switchboard hums."));
    else if (Key=="Door") R.Talk(TEXT("Mani   /   Arun... innum thora maattengaraan."),TEXT("Arun still won't open the door."),3.4f);
    else if (Key=="Water" || Key=="HallChair" || Key=="Leaf" || Key=="Ash" || Key=="Copper" || Key=="Latch" || Key.ToString().StartsWith("Pane"))
    {
        if (Key=="Ash") H.Tell(TEXT("The board has burned through."));
        else if (Key=="Latch") H.Tell(TEXT("Still no power."));
        else if (Key=="Leaf") H.Tell(TEXT("Only tins."));
        else if (Key=="HallChair") H.Tell(TEXT("It came all the way from the hall."));
        else if (Key.ToString().StartsWith("Pane")) H.Tell(TEXT("The bars hold fast."));
        else H.Tell(TEXT("A dented steel cup."));
    }
    else return false;
    H.Save();return true;
}
void FLineStory::Tick(float Dt)
{
    double Last=State.Time;
    State.Time+=Dt;
    if (Rebuilding)
    {
        H.Remaining=0;
        Replay(-1);
        Rebuilding=false;
    }
    if (State.Beat==B::Available && Last==0 && Dt>0)
    {
        R.Talk(TEXT("Mani   /   Dei, electrician-ku phone pannu da. Edhavadhu help kidaikkudha nu paapom."),TEXT("Call the electrician. Let's see if he can help."),5.5f);
        H.Save();Proof(0);
    }
    Replay(Last);
    double Duration=LineSpan[int(State.Beat)];
    if (Duration>0 && State.Time>=Duration) Begin(B(int(State.Beat)+1));
    B V=State.Beat;
    D.LineQuiet=V>=B::Lift && V<=B::Cut;
    if (V==B::Return && !State.Silent)
    {
        auto Seen=R.Notice(F.Echo.Selva+FVector(0,0,72),58);
        Unwatched=Seen<ENotice::Visible && R.Room()!=4?Unwatched+Dt:0;
        if (Unwatched>.8)
        {
            State.Silent=true;
            R.Voices[2]->Stop();
            H.Save();Proof(91);
        }
    }
    if (State.Silent && F.Marks==2 && R.Unseen("Portrait",51,Dt))
    {
        F.Marks|=4;
        H.Save();
    }
    if (State.Silent && V==B::Return && R.Room()==4 &&
        FVector::Dist2D(R.Here(),F.Echo.Selva)<280 &&
        R.Notice(F.Echo.Selva+FVector(0,0,42),24)>=ENotice::Visible)
        Begin(B::Grief);
    V=State.Beat;
    H.Props["Friend"]->SetActorLocation(F.Echo.Selva+FVector(0,0,State.Silent?89:134));
    if (!State.Silent && (V==B::Available || V==B::Search || V==B::Missing) && F.Echo.Clock>=BreathAt)
    {
        R.Sound("Pant",F.Echo.Selva+FVector(0,0,80),V==B::Missing?.17f:.32f,2);
        BreathAt=F.Echo.Clock+(V==B::Missing?7:4);
    }
    if (Found() && V<B::Fit && F.Echo.Clock>=ManiAt && F.Echo.Active.IsNone())
    {
        R.Sound("AirCatch",F.Echo.Mani+FVector(0,0,151),.26f,2);
        ManiAt=F.Echo.Clock+5.3;
    }
    if (State.Hint<2 && State.Time>State.Reminder && H.Remaining<=0 && F.Echo.Active.IsNone() && !Locked())
    {
        bool First=State.Hint==0;
        if (V==B::Available && First) R.Talk(TEXT("Mani   /   Hall-la phone irukku da, vilakku pakkam."),TEXT("The phone's in the hall beside the lamp."),4);
        else if (V==B::Search && First) R.Talk(TEXT("Mani   /   Bedroom thaandi paaru da."),TEXT("The panel's just past the bedroom."),3.7f);
        else if (V==B::Missing && First) R.Talk(TEXT("Mani   /   Phone vecha table-la, mela drawer."),TEXT("The top drawer under the phone."),3.5f);
        else if (V==B::Return && First) R.Talk(TEXT("Mani   /   Kitchen-ku vaa da. Bayama irukku."),TEXT("Come to the kitchen. I'm scared."),3.3f);
        else if (V==B::Ready && First && !State.ReadBoth && F.Marks==6)
            R.Talk(TEXT("Mani   /   Namma photo... Ravi maadhiriye Selva melayum irukku."),TEXT("Our photo... Selva's marked too. Just like Ravi."),4.7f);
        else if (V==B::Ready && State.Hint<2) R.Talk(TEXT("Mani   /   Andha poo... fuse box-la vechudalaama?"),TEXT("That little flower... shall we try it in the panel?"),4);
        ++State.Hint;State.Reminder=State.Time+27;
    }
    if (H.Wake && V==B::Power) H.Wake->Tick(Dt);
    if (H.Ending && F.Wake.Beat==EWake::Still) H.Ending->Tick(Dt);
    int Mode=F.Final.Beat!=EFinalBeat::Recovery || F.Wake.Beat==EWake::Black?0:V>=B::Speak && V<=B::Pocket?1:V==B::Power?2:0;
    if (Mode!=SoundMode)
    {
        Loop->Stop();SoundMode=Mode;
        if (Mode)
        {
            Loop->SetSound(D.Sounds.FindChecked(Mode==1?"LineBed":"RadioAir"));
            Loop->SetWorldLocation(H.Props[Mode==1?"Phone":"Radio"]->GetActorLocation());
            Loop->SetLowPassFilterEnabled(Mode==1);
            Loop->SetLowPassFilterFrequency(3100);
            Loop->Play();
        }
    }
    if (Mode) Loop->SetVolumeMultiplier(.08f*D.Settings->Gain(Mode==2,Mode==1));
    Props();
}

