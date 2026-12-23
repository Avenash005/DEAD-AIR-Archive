#include "Horror.h"
#include "LineStory.h"
#include "Ritual.h"
#include "Broadcast.h"
#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Sound/SoundWave.h"

namespace
{
using FX=EEffect;
using Sight=EEchoSight;
using Recovery=EReturn;
using Stage=ERespite;
constexpr int Hall=1, Passage=2, Kitchen=4, All=7;
// Rooms select the listener. Stages 1/2/4 mean exploring, waiting for help, seeking water.
// Id, source, audio, presentation, rooms, intensity, cap, weight, cooldown, length, range, optional gates.
const FEchoRule Rules[]={
    {"Dogs","PaneHall","Yard",FX::Bark,All,1,24,9,32,2.4f,0,1400},
    {"Wall","Latch","Tap",FX::Audio,All,1,4,3,52,1.5f,100,720},
    {"Bedroom","Door","Knot",FX::Audio,All,1,5,4,53,2,95,760},
    {"Entrance","Exit","Tap",FX::Audio,Hall|Passage,1,4,3,67,1.6f,120,805},
    {"Steps","PaneEnd","Steps",FX::Audio,All,1,4,4,52,2.8f,160,980},
    {"Whisper","Portrait","Susurrus",FX::Audio,All,1,3,3,73,3,125,800},
    {"Empty","Door","Room",FX::Audio,All,1,3,3,59,2,115,780},
    {"Curtains","Drape","Cloth",FX::Curtain,Hall,1,4,4,48,2.5f,97,419,Sight::InFrame},
    {"SeatShift","Seat","Scrape",FX::Shift,Hall,1,1,5,75,1.3f,125,530,Sight::Unseen,Recovery::Settle},
    {"Vanish","Glide","Chink",FX::Shift,All,1,1,5,66,1,106,825,Sight::Unseen,Recovery::Settle},
    {"Cupboard","Leaf","Hinge",FX::Hinge,Kitchen,1,1,6,58,1.5f,70,441,Sight::Clear,Recovery::Settle},
    {"Steel","Drop","Clatter",FX::Fall,Kitchen|Passage,2,1,6,72,1.4f,85,550,Sight::Any,Recovery::Settle},
    {"Tumbler","Copper","Clatter",FX::Toss,Hall,2,1,6,75,1.7f,113,490,Sight::InFrame,Recovery::Settle},
    {"PrintFall","Family","Fall",FX::Fall,Hall,2,1,7,56,1.35f,80,530,Sight::Clear,Recovery::Settle},
    {"Bars","PaneHall","Cloth",FX::Window,Hall,2,2,16,102,13,160,520,Sight::Unseen,Recovery::Dismiss,true,false,7,true,false,true},
    {"Approach","Visitor","Wail",FX::Rush,Hall|Passage|Kitchen,3,1,60,160,4.8f,195,455,Sight::InFrame,Recovery::Dismiss,false,true,7,true,true,true}
};
}
FHorror::FHorror(UHomeOpening& In):H(In),F(*In.Facts),Q(F.Echo),D(*In.D){}
void FHorror::Init()
{
#if !UE_BUILD_SHIPPING
    if (D.bTest && (D.RunMode=="Study" || (D.RunMode=="Take" || D.RunMode=="Probe")))
    {
        // Separate fixture. Walk always starts on the landing.
        F.Served=F.Delivered=F.Cable=F.Entered=F.Plates=F.TV=F.Front=F.Bedroom=F.Lit=F.Lighter=true;
        F.SleepTime=6;F.DinnerTime=5;F.Prep=EPrep::Wrapped;
        F.Night=ENight::Trapped;F.Elapsed=10;F.Marks=2;F.Warning=true;F.ArrowYaw=-33;
        Q.Stage=Stage::Explore;Q.Selva={863,650,0};Q.Mani={173,304,0};Q.Clock=40;
        Q.Time=(D.RunMode=="Take" || D.RunMode=="Probe")?47.:0.;
        Q.Next=(D.RunMode=="Take" || D.RunMode=="Probe")?100.:0.;
        H.Resuming=true;
        H.PC->GetPawn()->SetActorLocation(FVector(342,239,90));
        H.PC->SetControlRotation(FRotator(-8,0,0));
    }
#endif
    if (!Q.Seed)
    {
        int32 Seed=1998;
        if (D.bTest) FParse::Value(FCommandLine::Get(),TEXT("EchoSeed="),Seed);
        else Seed=FMath::RandRange(1,1000000000);
        Q.Stream=Q.Seed=Seed?Seed:1998;
    }
    for (int i=0;i<3;++i)
    {
        auto* A=NewObject<UAudioComponent>(&D);
        A->bAutoActivate=false;
        A->bAutoDestroy=false;
        A->bOverrideAttenuation=true;
        A->AttenuationOverrides.bSpatialize=true;
        A->AttenuationOverrides.bAttenuate=true;
        A->AttenuationOverrides.AttenuationShapeExtents=FVector(75,0,0);
        A->RegisterComponent();
        Voices.Add(A);
    }
    GhostLight=NewObject<UPointLightComponent>(&D);
    GhostLight->SetIntensity(0);
    GhostLight->SetCastShadows(false);
    GhostLight->SetLightColor({.52f,.74f,1});
    GhostLight->SetAttenuationRadius(183);
    GhostLight->RegisterComponent();
    for (auto& Pair:Q.Moved)
        if (auto* A=H.Props.FindRef(Pair.Key)) A->SetActorTransform(Pair.Value);
    PendingRestore=!Q.Active.IsNone();
    if (PendingRestore)
    {
        const auto* Rule=Find(Q.Active);
        if (!Rule) Q.Active=NAME_None;
        else if (Rule->Recovery!=Recovery::Resume) Finish(true);
    }
    if (D.bTest) UE_LOG(LogTemp,Display,TEXT("OSAI init seed=%d stream=%d stage=%d barks=%d settled=%d"),Q.Seed,Q.Stream,int(Q.Stage),Q.Barks,Q.Moved.Num());
}

FVector FHorror::Here() const {return H.PC->GetPawn()->GetActorLocation();}
int FHorror::Room() const
{
    auto P=Here();
    return P.X<537?Hall:P.Y>332?Kitchen:Passage;
}
ENotice FHorror::Notice(FVector Point,float Radius,AActor* Ignore) const
{
    FVector Eye;FRotator Look;
    H.PC->GetPlayerViewPoint(Eye,Look);
    FVector Local=Look.UnrotateVector(Point-Eye);
    double Span=FMath::Max(0.,Local.X)*FMath::Tan(FMath::DegreesToRadians(D.Settings->Fov*.5));
    if (Local.X < -Radius || FMath::Abs(Local.Y)>Span+Radius*2 || FMath::Abs(Local.Z)>Span+Radius*2)
        return ENotice::Outside;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(EchoView),true,H.PC->GetPawn());
    if (Ignore) Query.AddIgnoredActor(Ignore);
    for (FVector Offset:{FVector::ZeroVector,FVector(0,Radius,0),FVector(0,-Radius,0),FVector(0,0,Radius),FVector(0,0,-Radius)})
    {
        FVector To=Point+Look.RotateVector(Offset);
        FHitResult Hit;
        if (!D.GetWorld()->LineTraceSingleByChannel(Hit,Eye,To,ECC_Visibility,Query) || Hit.Distance>(To-Eye).Size()-7)
            return (Ignore && H.Target!=NAME_None && H.Props.FindRef(H.Target)==Ignore) ||
                (Local.X>0 && FMath::Abs(Local.Y)<Local.X*.15 && FMath::Abs(Local.Z)<Local.X*.18)?
                ENotice::Inspected:ENotice::Visible;
    }
    return ENotice::Occluded;
}
bool FHorror::Unseen(FName Key,float Radius,float Dt)
{
    auto* A=H.Props.FindChecked(Key);
    auto V=Notice(A->GetActorLocation(),Radius,A);
    auto& Age=HiddenFor.FindOrAdd(Key);
    Age=V>=ENotice::Visible?0:Age+Dt;
    return Age>.65;
}
FVector FHorror::Source(const FEchoRule& Rule) const
{
    if (Rule.Effect==FX::Rush)
    {
        FVector P=Here();
        auto Dir=H.PC->GetControlRotation().Vector().GetSafeNormal2D();
        P+=Dir*265;
        P.Z=0;
        return P;
    }
    if (Rule.Effect==FX::Bark)
    {
        if ((Q.Barks+1)%3==0)
        {
            auto P=Here()-H.PC->GetControlRotation().Vector().GetSafeNormal2D()*52;
            P.Z=87;
            return P;
        }
        return Room()==Kitchen?FVector(701,819,75):Room()==Passage?FVector(1145,245,48):FVector(230,-163,58);
    }
    if (Rule.Id=="Empty") return {712,28,89};
    if (Rule.Id=="Steps") return {905,240,15};
    if (Rule.Effect==FX::Window) return {237,-32,18};
    FVector P=H.Props.FindChecked(Rule.Anchor)->GetActorLocation();
    if (Rule.Anchor=="Door" || Rule.Anchor=="Exit") P.Z=132;
    return P;
}
const FEchoRule* FHorror::Find(FName Name) const
{
    for (const auto& R:Rules) if (R.Id==Name) return &R;
    return nullptr;
}
bool FHorror::Allowed(const FEchoRule& R) const
{
    bool Search=H.Call && H.Call->Free();
    if (Search && (R.Power>1 || (H.Call->State.Silent && !H.Call->Found()))) return false;
    int Mask=Search?4:Q.Stage==Stage::Explore?1:Q.Stage==Stage::Distress?2:Q.Stage==Stage::Water?4:0;
    if (F.Night!=ENight::Trapped || !(Mask&R.Stages) || !Q.Active.IsNone() || H.Remaining>0 || Freeze>0 ||
        !H.Target.IsNone() || (R.NeedsBlackout && !D.Outage) || !F.Lighter || (R.NeedFlame && !F.Lit)) return false;
    if (!(R.Rooms&Room()) || Q.Clock<Q.Next || Q.Clock<Q.Until.FindRef(R.Id) || Q.Counts.FindRef(R.Id)>=R.Max ||
        R.Id==Q.Recent || R.Id==Q.Older || (R.Power>=2 && Q.Clock<Q.Moderate) || (R.Power==3 && Q.Clock<Q.Major)) return false;
    if (Q.Stage==Stage::Explore && Q.Time+R.Duration+3>55) return false;
    if (Q.Stage>=Stage::Distress && FVector::Dist2D(Here(),Q.Selva)<200) return false;
    const auto* A=H.Props.FindRef(R.Anchor);
    if (!A) return false;
    FVector P=Source(R);
    double Distance=FVector::Dist2D(P,Here());
    if (Distance<R.Min || Distance>R.MaxRange) return false;
    if (R.Effect==FX::Rush)
    {
        if (P.X<60 || P.X>962 || P.Y<44 || P.Y>656 || (P.X>520 && P.Y<188) ||
            (P.X<551 && P.Y>330) || FMath::Abs(H.PC->GetControlRotation().GetNormalized().Pitch)>24) return false;
        for (double Z:{45.,115.})
        {
            FVector L=Here();L.Z=Z;
            if (Notice(P+FVector(0,0,Z),0)<ENotice::Visible ||
                D.GetWorld()->LineTraceTestByChannel(L,P+FVector(0,0,Z),ECC_Visibility,FCollisionQueryParams(SCENE_QUERY_STAT(RushPath),false,H.PC->GetPawn()))) return false;
        }
    }
    if (R.Sight==Sight::Unseen)
    {
        if (HiddenFor.FindRef(R.Anchor)<.65) return false;
        if (R.Effect==FX::Shift && Notice(R.Id=="SeatShift"?FVector(182,414,50):FVector(424,387,8),48)>=ENotice::Visible) return false;
    }
    else if (R.Sight!=Sight::Any && Notice(P+FVector(0,0,R.Effect==FX::Rush?100:0),9,H.Props[R.Anchor])<ENotice::Visible) return false;
    return R.Power==1 || Q.Tension>.29;
}
const FEchoRule* FHorror::Pick()
{
    const FEchoRule* Candidates[UE_ARRAY_COUNT(Rules)];
    int Weights[UE_ARRAY_COUNT(Rules)],Total=0,Count=0;
    for (auto& R:Rules)
    {
        if (!Allowed(R)) continue;
        int Weight=R.Priority;
        if (R.Effect==FX::Bark && Q.Clock-Q.LastBark>68) Weight+=30;
        if (R.Power==3) Weight+=120;
        Total+=Weight;
        Weights[Count]=Total;
        Candidates[Count++]=&R;
    }
    if (!Total) return nullptr;
    FRandomStream Stream(Q.Stream);
    int Draw=Stream.RandRange(1,Total);
    Q.Stream=Stream.GetCurrentSeed();
    for (int i=0;i<Count;++i) if (Draw<=Weights[i]) return Candidates[i];
    return nullptr;
}
void FHorror::Begin(const FEchoRule& R)
{
    Q.Origin=Source(R);
    Q.Destination=Here();
    Q.Destination.Z=0;
    Q.Active=R.Id;
    Q.Playing=Q.Stare=0;
    Q.Older=Q.Recent;
    Q.Recent=R.Id;
    ++Q.Counts.FindOrAdd(R.Id);
    Q.Until.Add(R.Id,Q.Clock+R.Cooldown);
    FRandomStream Stream(Q.Stream);
    Q.Next=Q.Clock+R.Duration+Stream.FRandRange(15,27);
    if (R.Power>=2) Q.Moderate=Q.Clock+Stream.FRandRange(42,70);
    if (R.Power==3) {Q.Major=Q.Clock+145;Q.Next=Q.Clock+36;}
    Q.Stream=Stream.GetCurrentSeed();
    Q.Tension*=R.Power==3?.05f:.57f;
    Q.Interest=Q.Origin;Q.ListenUntil=Q.Clock+4;
    if (R.Effect==FX::Bark)
    {
        Q.LastBark=Q.Clock;
        bool Near=(++Q.Barks%3)==0;
        Sound(Near?"Snarl":"Yard",Q.Origin,Near?.41f:.32f,0,!Near);
        if (D.bTest) UE_LOG(LogTemp,Display,TEXT("OSAI bark=%d near=%d range=%.1f source=%s"),Q.Barks,int(Near),FVector::Dist2D(Here(),Q.Origin),*Q.Origin.ToString());
    }
    else if (R.Effect!=FX::Rush && R.Effect!=FX::Fall && R.Effect!=FX::Toss)
        Sound(R.Sound,Q.Origin,.5f);
    if (D.bTest) UE_LOG(LogTemp,Display,TEXT("OSAI seed=%d time=%.2f room=%d event=%s next=%.1f tension=%.2f"),Q.Seed,Q.Clock,Room(),*R.Id.ToString(),Q.Next,Q.Tension);
    ++Selections;
    H.Save();
}
void FHorror::Sound(FName Key,FVector Point,float Level,int Bus,bool Distant)
{
    auto* A=Voices[Bus];
    A->Stop();
    A->SetWorldLocation(Point);
    A->SetSound(D.Sounds.FindChecked(Key));
    A->AttenuationOverrides.FalloffDistance=Distant?1470:945;
    A->SetLowPassFilterEnabled(Distant);
    if (Distant) A->SetLowPassFilterFrequency(1150);
    A->SetPitchMultiplier(.97f+.05f*FMath::Sin(float(Q.Clock*3)));
    A->SetVolumeMultiplier(Level*D.Settings->Gain()*D.Settings->Scares*.01f);
    A->Play();
    int Playing=0;
    for (auto* V:Voices) Playing+=V->IsPlaying()?1:0;
    Peak=FMath::Max(Peak,Playing);
}
void FHorror::Mood(float Level)
{
    D.RoomGain=Level;
    auto* Eye=CastChecked<AApartmentVisitor>(H.PC->GetPawn())->Eye.Get();
    auto& PP=Eye->PostProcessSettings;
    PP.bOverride_ColorGain=Level<1;
    float Floor=D.Signal?.105f:.055f;
    float Light=Floor+(1-Floor)*Level;
    PP.ColorGain=FVector4(Light,Light,Light,1);
    H.Ritual->Carrier->SetVolumeMultiplier(.17f*D.Settings->Gain(true)*Level);
    if (Level==0)
    {
        for (auto& L:D.Layers) L.Audio->SetVolumeMultiplier(0);
        D.Flash=0;
    }
}
