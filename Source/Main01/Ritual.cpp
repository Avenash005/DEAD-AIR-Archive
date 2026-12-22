#include "Ritual.h"
#include "Horror.h"
#include "LineStory.h"
#include "Broadcast.h"
#include "Friends.h"
#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInterface.h"

namespace
{
using N=ENight;
struct FLine { N Stage; double At; const TCHAR *Text,*English; float Length; };
const FLine Script[]={
{N::Dinner,3,TEXT("Selva   /   Naalaikku college irukkuma da?"),TEXT("Think college will open tomorrow?"),3},
{N::Dinner,6,TEXT("Ravi   /   Bus vandhaa dhaane! Innum konjam rasam, Mani."),TEXT("Only if the bus floats! More rasam, Mani?"),3.6f},
{N::Dinner,10,TEXT("Mani   /   Poda, moonu vaatti vaangitta!"),TEXT("You've had three helpings already!"),3},
{N::Dinner,13,TEXT("Karthik   /   Nethu current pochu. Innikku indha mazhai."),TEXT("Power cut yesterday. Today it's pouring."),3.6f},
{N::Dinner,17,TEXT("Selva   /   Indha block-ku saabam nu solraanga da."),TEXT("People say this block's cursed."),3.2f},
{N::Dinner,21,TEXT("Mani   /   Mottai maadiyila irundhu oruthan vizhundhu sethaane..."),TEXT("That guy who fell off the terrace died, remember?"),4},
{N::Dinner,25.5,TEXT("Ravi   /   Saabam illa da. EB bill kattala!"),TEXT("Curse, my foot. Someone forgot the power bill!"),3.4f},
{N::Dinner,29,TEXT("Ravi   /   Andha Ouija board eduppoma? Avankitteye kekkalaam."),TEXT("Get the Ouija board? Let's ask him ourselves."),3.8f},
{N::Dinner,33,TEXT("Mani   /   Seri, thatta nagarthu. Arun thoongaraan, methuva."),TEXT("Move the plates. Quietly, Arun's asleep."),3.7f},
{N::Ready,0,TEXT("Ravi   /   Karthik, viral vai da."),TEXT("Karthik, put your finger on it."),3},
{N::Questions,0,TEXT("Mani   /   Inga yaaraavadhu irukkeengala?"),TEXT("Is anyone here?"),3},
{N::Questions,4,TEXT("Ravi   /   Thoongittaanga pola. Kaiya edu."),TEXT("They must be asleep. Hands off."),2.8f},
{N::Questions,8.2,TEXT("Selva   /   Dei... yaarum thodalaye?"),TEXT("Hey... nobody's touching it."),2.6f},
{N::Retreat,0,TEXT("Mani   /   Pinnadi po!"),TEXT("Get back!"),2},
{N::Fire,2.6,TEXT("Ravi   /   Enna da... en pakkam?"),TEXT("Why's it pointing at me?"),2.4f},
{N::Relief,.12,TEXT("Ravi   /   Bill naan kattanuma?"),TEXT("So I'm paying the bill?"),2.35f},
{N::Dark,0,TEXT("Selva   /   Aiyo! Light podu da!"),TEXT("Find a light!"),2.3f},
{N::Dark,2.5,TEXT("Mani   /   Un pocket-la lighter irukke!"),TEXT("Your lighter! Check your pocket."),3.2f},
{N::Search,0,TEXT("Mani   /   Ravi? Dei, Ravi enga?"),TEXT("Ravi? Where's Ravi?"),2.9f},
{N::Search,3,TEXT("Selva   /   Andha pakkam... kaal satham."),TEXT("Footsteps... down the passage."),3},
{N::Dance,1,TEXT("Karthik   /   Ravi... enna panra da?"),TEXT("Ravi... what are you doing?"),3},
{N::Drag,.2,TEXT("Mani   /   Ravi! Kaiya kudu!"),TEXT("Ravi! Give me your hand!"),2.7f},
{N::After,1,TEXT("Selva   /   Avan... moochu vidala da."),TEXT("He's... he's not breathing."),3.3f},
{N::After,5,TEXT("Mani   /   Veliya polaam. Vaasal kathava thora!"),TEXT("Let's get out. Try the front door!"),3.5f},
{N::Trapped,0,TEXT("Selva   /   Rendu kathavum... ippo enna da panradhu?"),TEXT("Both doors? What do we do now?"),3.4f},
{N::Trapped,3.6,TEXT("Mani   /   Namma maattikittom da."),TEXT("We're trapped."),4}
};
constexpr double Lengths[]={37,0,11,4,7,5.2,4,0,0,0,1.65,3.4,0,0};
static_assert(Lengths[int(N::Relief)]==4.0);
}
void FRitual::Speak(const TCHAR* Line,const TCHAR* Subtitle,float Seconds)
{
    H.Tell(Line,Subtitle);
    H.Remaining=Seconds;
}
void FRitual::Enter(ENight Stage,double Excess)
{
    F.Night=Stage;
    F.Elapsed=Excess;
    F.Witness=0;
    Last=-1;
    SfxAt=0;
    Hint=0;
    H.Quiet=H.Remaining=0;
    H.Prompt.Reset();
    UE_LOG(LogTemp,Display,TEXT("IRAVU stage=%d age=%.6f residual=%.6f"),int(Stage),H.Age,Excess);
    H.Save();
}
bool FRitual::Watching(FVector Point,float Radius,bool Trace) const
{
    FVector Eye; FRotator Look;
    H.PC->GetPlayerViewPoint(Eye,Look);
    FVector Local=Look.UnrotateVector(Point-Eye);
    double Span=FMath::Max(0.,Local.X)*FMath::Tan(FMath::DegreesToRadians(D.Settings->Fov*.5));
    if (Local.X < -Radius || FMath::Abs(Local.Y)>Span+Radius*2 || FMath::Abs(Local.Z)>Span*(Trace?.52:1.)+Radius*2) return false;
    if (!Trace) return true;
    FHitResult Hit;
    return !D.GetWorld()->LineTraceSingleByChannel(Hit,Eye,Point,ECC_Visibility,FCollisionQueryParams(SCENE_QUERY_STAT(IravuSight),true,H.PC->GetPawn()))
        || Hit.Distance>Local.Size()-18;
}
void FRitual::Television()
{
    Carrier->SetVolumeMultiplier(F.TV?.08f*D.Settings->Gain(true):0);
}
void FRitual::SetFlame(bool On)
{
    if (!F.Lighter || F.Lit==On) return;
    F.Lit=On;
    Flick=On?.39f:.24f;
    H.CastTeam->Act("Flick");
    D.Sound(On?"Strike":"Snap",H.PC->GetPawn(),.55f);
    H.Save();
}
void FRitual::Focus()
{
    H.Target=NAME_None;
    H.Prompt.Reset();
    if (H.Horror && F.Night==N::Trapped)
    {
        if (H.Call && H.Call->Locked()) return;
        const auto& Echo=F.Echo;
        if (Echo.Active=="Approach" || Echo.Stage==ERespite::Chair ||
            Echo.Stage==ERespite::Listen || Echo.Stage==ERespite::Calm) return;
    }
    if (F.Night==N::Dark && F.Elapsed>2.4)
        H.Prompt=TEXT("F    Reach into pocket");
    if (F.Lighter && !F.Lit && F.WireStory.Beat!=ELineBeat::Power && H.Quiet>6) H.Prompt=TEXT("F    Strike lighter");
    FVector Eye; FRotator Look;
    H.PC->GetPlayerViewPoint(Eye,Look);
    auto Try=[&](FName Key,double Z,double Width,const TCHAR* Verb)
    {
        auto* A=H.Props[Key];
        FVector P=A->GetActorLocation()+FVector(0,0,Z);
        FVector L=Look.UnrotateVector(P-Eye);
        if (L.X<=0 || L.Size()>203 || FMath::Sqrt(L.Y*L.Y+L.Z*L.Z)>Width+L.X*.06) return;
        FHitResult Hit;
        if (D.GetWorld()->LineTraceSingleByChannel(Hit,Eye,P,ECC_Visibility,FCollisionQueryParams(SCENE_QUERY_STAT(IravuUse),true,H.PC->GetPawn()))
            && Hit.GetActor()!=A && Hit.Distance<L.Size()-12) return;
        H.Target=Key;
        H.Prompt=FString(TEXT("E    "))+Verb;
    };
    if (H.Horror && F.Night>=N::After)
    {
        Try("Latch",0,17,TEXT("Try switch"));
        Try("Ash",1,32,TEXT("Examine ashes"));
        Try("Leaf",0,22,TEXT("Check cupboard"));
        Try("Copper",5,12,TEXT("Inspect tumbler"));
        Try("HallChair",50,31,TEXT("Inspect chair"));
        for (FName K:{FName("PaneHall"),FName("PaneEnd"),FName("PaneKitchen")}) Try(K,0,55,TEXT("Look outside"));
        if (!F.Echo.HasWater && !F.Echo.GaveWater) Try("Water",6,19,TEXT("Take water"));
        if (F.Echo.Stage>=ERespite::Explore)
            Try("Friend",-55,43,F.Echo.HasWater && F.Echo.Stage>=ERespite::Water?TEXT("Offer water"):TEXT("Talk to Selva"));
    }
    if (F.Night==N::Ready) Try("Spirit",3,39,TEXT("Touch pointer"));
    if (F.Night>=N::Dark)
    {
        if (F.Wake.Beat<EWake::Door) Try("Door",128,60,TEXT("Try bedroom"));
        Try("Exit",120,61,TEXT("Try front door"));
        Try("News",1,24,TEXT("Read paper"));
        Try("Portrait",0,31,TEXT("Inspect photograph"));
        Try("TV",25,30,TEXT("Check television"));
        if (H.Call && F.Echo.Stage==ERespite::Office)
        {
            Try("Phone",10,18,TEXT("Pick up receiver"));
            Try("Drawer",0,10,TEXT("Open drawer"));
            Try("Socket",0,22,H.Call->State.Beat==ELineBeat::Ready?TEXT("Set flower in place"):TEXT("Examine fuse box"));
            if (H.Call->State.Silent && H.Target=="Friend") H.Prompt=TEXT("E    Selva?");
        }
    }
}
void FRitual::Act()
{
    FName K=H.Target;
    if (K.IsNone()) return;
    if (H.Horror && F.Night>=N::After && H.Horror->Interact(K)) return;
    if (F.Night==N::Ready && K=="Spirit") {Enter(N::Questions);return;}
    if (F.Night<N::Dark) return;
    if (K=="Exit" || K=="Door")
    {
        D.Sound("Scrape",H.Props[K],.52f);
        H.CastTeam->Act("Door");
        if (F.Night>=N::After)
        {
            if (K=="Exit") F.Front=true; else F.Bedroom=true;
            if (F.Bedroom && F.Front && F.Night==N::After) {Enter(N::Trapped);return;}
        }
        if (K=="Exit") Speak(TEXT("Mani   /   Vaasal pootirukku!"),TEXT("The front door's locked!"));
        else Speak(TEXT("Selva   /   Arun! Kathava thora da!"),TEXT("Arun! The bedroom's locked!"));
    }
    if (K=="TV") H.Tell(TEXT("The TV's still on."));
    if (K=="Portrait")
    {
        H.Tell(F.Marks?TEXT("A red cross over Ravi."):TEXT("Marina Beach, May '98."));
        F.ReadPhoto|=F.Marks!=0;
    }
    if (K=="News")
    {
        H.Tell(F.Warning?TEXT("YOU ALL ARE GOING TO DIE"):TEXT("MORE RAIN AHEAD"));
        F.ReadPaper|=F.Warning;
    }
    H.Save();
}
void FRitual::HintPlayer()
{
    if (H.Horror && F.Night==N::Trapped) return;
    if (Hint>=5 && F.Night==N::Trapped) return;
    if (H.Quiet<14+FMath::Min(Hint,3)*7) return;
    if (F.Night==N::Ready) Speak(TEXT("Ravi   /   Keela paaru da."),TEXT("Look down at the pointer."));
    else if (F.Night==N::Dark) Speak(TEXT("Mani   /   Pocket-la paaru!"),TEXT("Feel in your pocket for the lighter!"));
    else if (F.Night==N::Search || F.Night==N::Dance || F.Night==N::Still)
        Speak(TEXT("Selva   /   Bedroom pakkam paaru!"),TEXT("Look down the passage past the TV!"));
    else if (F.Night>=N::After)
    {
        if (!F.ReadPhoto && F.Marks && Hint%3==0) Speak(TEXT("Mani   /   Inga vaa! Namma photo..."),TEXT("Come here! Our photo, beside the table..."));
        else if (!F.ReadPaper && F.Warning && Hint%3==1) Speak(TEXT("Mani   /   Paper-a paaru da."),TEXT("Look at the paper on the table."));
        else if (!F.Front) Speak(TEXT("Mani   /   Vaasalukku vaa."),TEXT("Try the door where you came in."));
        else if (!F.Bedroom) Speak(TEXT("Mani   /   Aruna ezhuppu!"),TEXT("Try Arun's bedroom, off the passage!"));
        else H.Quiet=0;
    }
    ++Hint;
}
void FRitual::Perform()
{
    const N S=F.Night;
    const double T=F.Elapsed;
    for (const auto& L:Script)
        if (!(H.Call && S==N::Dinner && L.At<=10) && L.Stage==S && Last<L.At && T>=L.At)
            Speak(L.Text,L.English,L.Length);
    auto At=[&](double When){return Last<When && T>=When;};
    auto Play=[&](FName Key,FName Prop,float Level){D.Sound(Key,H.Props[Prop],Level);};
    if (S==N::Dinner && (At(1)||At(8)||At(16)||At(23)||At(34))) Play("Chink","Mat",.31f);
    if (S==N::Dinner && At(10)) Play("Chuckle","Mat",.16f);
    if (S==N::Questions && At(7)) Play("Grind","Spirit",.48f);
    if (S==N::Retreat && At(0)) {Play("Gasp","Mat",.51f);Play("Grind","Mat",.68f);}
    if (S==N::Storm && (At(.1)||At(2.4)||At(4.7))) {Play("Arc","TV",.54f);Play("Grind","Mat",.71f);}
    if (S==N::Fire && At(0)) Play("Burn","Mat",.82f);
    if (S==N::Relief && At(2.48)) Play("Chuckle","Mat",.53f);
    if (S==N::Dark && At(0)) {Play("Trip","TV",.94f);Play("Gasp","Mat",.58f);}
    if ((S==N::Search || S==N::Dance) && T>=SfxAt)
    {
        Play(S==N::Dance?"Jolt":"Heel","Door",.72f);
        SfxAt=T+(S==N::Dance?2.35:3.4);
    }
    if (S==N::Still && At(0)) {Play("Near","Door",1);D.Flash=D.Settings->Reduced?0:.56f;}
    if (S==N::Drag && At(0)) Play("Haul","Door",.9f);
    if (S==N::Drag && At(2.15)) {Play("Fall","Pool",1);Play("Gasp","Mat",.76f);}
    if (!(H.Horror && S==N::Trapped) && S>=N::After && T>3 && T>=SfxAt) {D.Sound("Breath",H.PC->GetPawn(),.26f);SfxAt=T+4.5;}
}
void FRitual::Tick(float Dt)
{
    const double Begin=FPlatformTime::Seconds();
    if (!Started)
    {
        Started=true;
        F.Open=false;
        D.SetDoor(0);
        auto* A=H.Props["Exit"];
        A->SetActorLocationAndRotation(FVector(4,123,0),FRotator(0,180,0));
        A->SetActorEnableCollision(true);
        if (H.Resuming) Last=F.Elapsed;
    }
    Flick=FMath::Max(0.f,Flick-Dt);
    F.Elapsed+=Dt;
    double Length=Lengths[int(F.Night)];
    if (Length>0 && F.Elapsed>=Length && F.Night!=N::Still)
        Enter(N(int(F.Night)+1),F.Elapsed-Length);
    auto* Pawn=CastChecked<AApartmentVisitor>(H.PC->GetPawn());
    H.Sat=F.Night<N::Retreat;
    double Rise=F.Night==N::Retreat?FMath::SmoothStep(0.,1.,F.Elapsed):H.Sat?0.:1.;
    Pawn->Eye->SetRelativeLocation(FVector(0,0,-5+80*Rise));
    if (F.Night>=N::Search && F.Night<=N::Still)
    {
        FVector P=Victim()+FVector(0,0,104);
        bool Seen=Watching(P,0,true) && FVector::Dist(P,Pawn->GetActorLocation())<419;
        if (F.Night==N::Search && F.Elapsed>=3 && Seen) Enter(N::Dance);
        else if (F.Night==N::Dance && Seen)
        {
            F.Witness+=Dt;
            if (F.Witness>=8) Enter(N::Still);
        }
        else if (F.Night==N::Still && F.Elapsed>=Length && Seen) Enter(N::Drag);
    }
    if (F.Night>=N::After)
    {
        bool Changed=false;
        if (!F.Marks && (H.Horror?H.Horror->Unseen("Portrait",51,Dt):!Watching(H.Props["Portrait"]->GetActorLocation(),51))) {F.Marks|=1<<1;Changed=true;}
        if (!F.Warning && (H.Horror?H.Horror->Unseen("News",32,Dt):!Watching(H.Props["News"]->GetActorLocation(),32))) {F.Warning=true;Changed=true;}
        if (Changed) H.Save();
    }
    if (H.Call && F.Night==N::Dinner) H.Call->Tea(Last,F.Elapsed);
    Present();
    Focus();
    Perform();
    HintPlayer();
    Last=F.Elapsed;
    if (H.PC->WasInputKeyJustPressed(EKeys::E)) Act();
    if (H.PC->WasInputKeyJustPressed(EKeys::F))
    {
        if (F.Night==N::Dark && F.Elapsed>=2.4)
        {
            F.Lighter=true;
            Enter(N::Search);
            SetFlame(true);
        }
        else if (F.Lighter && F.WireStory.Beat!=ELineBeat::Power && !(H.Call && H.Call->Locked())) SetFlame(!F.Lit);
    }
    if (H.Horror && F.Night>=N::After) H.Horror->Tick(Dt);
    PeakSounds=FMath::Max(PeakSounds,D.OneShots.Num());
    ++Samples;
    WorkUs+=(FPlatformTime::Seconds()-Begin)*1e6;
}
