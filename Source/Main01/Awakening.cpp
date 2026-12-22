#include "Awakening.h"
#include "Broadcast.h"
#include "LineStory.h"
#include "Ritual.h"
#include "Horror.h"
#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"

namespace
{
using W=EWake;
constexpr double Durations[]={12,24,6.7,9,5,6,1.8,3.5,3,13,3.2,5,1.15,5,3.3,2.6,1.6,6.8,0};
static_assert(UE_ARRAY_COUNT(Durations)==int(W::Still)+1);
const FVector LandingPoint(933,245,90.15);
const FVector Tube(464,92,101);
}
FAwakening::FAwakening(UHomeOpening& Opening):
    H(Opening),F(*H.Facts),S(F.Wake),D(*H.D),R(*H.Horror)
{
#if !UE_BUILD_SHIPPING
    if (D.bTest && (D.RunMode=="Take" || D.RunMode=="Probe"))
    {
        F.WireStory.Beat=ELineBeat::Power;
        F.WireStory.Empty=F.WireStory.Silent=F.WireStory.ReadBoth=true;
        F.WireStory.Time=.1;F.Marks=6;F.Lit=false;
        F.Echo.Mani={728,291,0};
        H.PC->GetPawn()->SetActorLocation({843,247,90});
        H.PC->SetControlRotation({-4,178,0});
        if (D.RunMode=="Probe") D.Settings->Reduced=true;
        if (D.FinalRoute)
        {
            F.Marks=7;S.Beat=W::Question;F.WireStory.Time=89;
            H.PC->SetControlRotation({-9,171,0});
            if (D.RunMode=="Probe") H.PC->GetPawn()->SetActorLocation({843,245,90});
        }
    }
#endif
}

void FAwakening::Tick(float Dt)
{
    double Last=S.Time;
    S.Time+=Dt;
    double Duration=Durations[int(S.Beat)];
    // Give an absent viewer time to return. Losing sight never restarts a scene.
    if (S.Beat==W::Signal)
    {
        bool Watching=FVector::Dist2D(R.Here(),Tube)<215 && R.Here().X<448 &&
            R.Notice(Tube,14,H.Props["TV"])>=ENotice::Visible;
        S.Seen=Watching?S.Seen+Dt:0;
        if (S.Seen>.65 && S.Time>1.4) Duration=S.Time;
    }
    if (S.Beat==W::Door && S.Time>=5)
    {
        if (R.Notice({670,53,126},25)<ENotice::Visible) Duration=17;
    }
    bool Changed=Duration>0 && S.Time>=Duration;
    if (Changed)
    {
        S.Beat=W(int(S.Beat)+1);
        S.Seen=S.Time=0;
        Last=-1;
        H.Prompt.Reset();H.Target=NAME_None;H.Remaining=0;
        if (S.Beat==W::Attack)
        {
            S.Origin=H.PC->GetPawn()->GetActorLocation();
            S.Direction=H.PC->GetControlRotation();
        }
        if (D.bTest) UE_LOG(LogTemp,Display,TEXT("WAKE beat=%d marks=%d player=%s"),int(S.Beat),F.Marks,*R.Here().ToString());
    }
    D.LineQuiet=S.Beat>=W::Signal && S.Beat<W::Still;
    if (D.LineQuiet) D.Flash=0;
    if (S.Beat>=W::Door)
    {
        D.SetDoor(S.Beat==W::Door?FMath::Min(1.,S.Time/4.85):1);
    }
    if (S.Beat==W::Prediction || Camera) Broadcast();
    if (Held()) Throw();
    if (S.Beat==W::Black)
    {
        D.Outage=true;
        D.Fade=1;
        R.Mood(0);
        if (Changed)
        {
            for (auto* V:R.Voices) V->Stop();
            for (auto& Pair:D.OneShots) if (auto* V=Pair.Key.Get()) V->Stop();
        }
        // The whole viewport is opaque before the hidden photograph changes.
        if (S.Time>.8 && F.Marks==6) {F.Marks|=1;H.Save();}
    }
    if (S.Beat==W::Return)
    {
        D.Outage=false;
        R.Mood(1);
        D.Fade=1-FMath::SmoothStep(0.,D.Settings->Reduced?1.45:.55,S.Time);
    }
    Cues(Last);
    Restore=false;
    if (Changed) H.Save();
#if !UE_BUILD_SHIPPING
    if (D.bTest && D.RunMode=="Walk" && Last<.49 && S.Time>=.49)
    {
        H.Save();
        H.Call->Proof(100+int(S.Beat));
    }
#endif
}

void FAwakening::Cues(double Last)
{
    auto Edge=[&](double Time){return Last<Time && S.Time>=Time;};
    auto Say=[&](double At,float Duration,const TCHAR* Words,const TCHAR* English)
    {
        if ((Restore || Edge(At)) && S.Time>=At && S.Time<At+Duration)
            R.Talk(Words,English,At+Duration-S.Time);
    };
    auto Sound=[&](double At,FName SoundId,FVector Source,float Volume,int Bus=0)
    {
        if (Edge(At)) R.Sound(SoundId,Source,Volume,Bus);
    };
    FVector Mani=F.Echo.Mani+FVector(0,0,140);
    FVector Door(665,157,120);
    switch (S.Beat)
    {
    case W::Signal:
        Sound(0,"Arc",Tube,.26f);
        Say(.1,3.1f,TEXT("Mani   /   Dei, inga vaa... TV-a paaru."),TEXT("Come here... look at the TV."));
        Say(12,3,TEXT("Mani   /   Karthik... seekiram da."),TEXT("Karthik... hurry."));
        break;
    case W::Prediction:
        Sound(0,"LineTone",Tube,.2f);Sound(1.4,"Cloth",Tube,.33f,1);
        Sound(2.9,"Arc",Tube,.22f);Sound(3.3,"Gasp",Tube,.32f,1);Sound(6.2,"CutLine",Tube,.29f);
        break;
    case W::Recognition:
        Sound(0,"AirCatch",Mani,.52f,2);
        Say(.3,3,TEXT("Mani   /   Dei... adhu naan dhaane?"),TEXT("Hey... that's me, isn't it?"));
        Say(3.65,3.6f,TEXT("Mani   /   Avan room-la thoongittu irukkaan la?"),TEXT("He's asleep in the bedroom, right?"));
        break;
    case W::Door:
        Sound(0,"Hinge",Door,.31f);Sound(2.7,"Knot",Door,.2f,1);
        Say(6,3,TEXT("Mani   /   Arun...?"),TEXT("Arun...?"));break;
    case W::Rise: Sound(.84,"Cloth",{785,-65,111},.24f);Sound(3,"Room",Door,.15f,1);break;
    case W::Landing: Sound(0,"Heel",Arun,.38f);break;
    case W::Whisper:
        Sound(0,"AirCatch",Mani,.23f,2);
        Say(.35,2.45f,TEXT("Mani   /   Shit, man..."),TEXT("Shit, man..."));break;
    case W::Crossing:
        for (double At:{1.1,1.92,2.74,3.56,5.1,5.92,6.74,7.56,8.38,9.2,10.48,11.3,12.12})
            Sound(At,"Heel",Arun,.18f);
        break;
    case W::Reach: Sound(1.58,"Chink",{842,623,2},.32f);break;
    case W::Turn: Sound(.6,"Pant",Mani,.38f,2);Sound(3.9,"AirCatch",Mani,.47f,2);break;
    case W::Attack: Sound(0,"Rush",Arun,.49f);Sound(.86,"DropRoom",LandingPoint,.69f,1);break;
    case W::Struggle:
        Sound(.31,"Arc",Door,.29f);Sound(.76,"Gasp",Mani,.5f,2);
        Sound(1.58,"Cloth",Mani,.43f,1);Sound(2.31,"Arc",Door,.24f);
        Sound(3.22,"AirCatch",Mani,.31f,2);Sound(4.63,"Fall",Mani,.54f,1);break;
    case W::Return: Sound(0,"ReturnFan",{725,224,228},.55f);Sound(1.1,"AirCatch",Arun,.3f,2);break;
    case W::Drop: Sound(.69,"Chink",Arun,.63f);Sound(.87,"Inlay",Arun,.31f,1);break;
    case W::Question:
        Say(0,3,D.FinalRoute?TEXT("Arun   /   Dei Karthik... enna aachu da?"):TEXT("Arun   /   Dei... enna aachu da?"),TEXT("Hey... what happened?"));
        Say(3.34,3.45f,TEXT("Arun   /   Enna nadandhuchu?"),TEXT("What happened here?"));break;
    default: break;
    }
}

void FAwakening::Throw()
{
    auto* Pawn=CastChecked<AApartmentVisitor>(H.PC->GetPawn());
    Pawn->GetCharacterMovement()->StopMovementImmediately();
    bool Reduced=D.Settings->Reduced;
    double T=S.Beat==W::Attack?S.Time:1.15+S.Time;
    double U=FMath::SmoothStep(0.,.86,T);
    // A direct sweep in the passage. From side rooms use an occluded cut
    // to the clear centre lane, never pass a visible camera through masonry.
    bool Across=S.Origin.Y<212 || S.Origin.Y>280 || S.Origin.X<553;
    bool Cut=Across || Reduced || FMath::Abs(FMath::FindDeltaAngleDegrees(S.Direction.Yaw,180.))>100;
    double Blink=FMath::SmoothStep(0.,.18,T)*(1-FMath::SmoothStep(.36,Reduced?1.1:.59,T));
    if (Cut)
    {
        D.Fade=Blink;
        if (T<.23) return;
        U=FMath::SmoothStep(.26,.86,T);
    }
    FVector Start=Cut?FVector(Reduced?923:706,245,90.15):S.Origin;
    FVector Goal=FMath::Lerp(Start,LandingPoint,U);
    FHitResult Hit;
    Pawn->SetActorLocation(Goal,!Cut || T>.42,&Hit);
    if (Hit.bBlockingHit && U>=1 && FVector::Dist2D(Pawn->GetActorLocation(),LandingPoint)>28)
    {
        D.Fade=1;
        Pawn->TeleportTo(LandingPoint,Pawn->GetActorRotation());
    }
    auto Look=FRotator(-11,180,0);
    double Blend=FMath::SmoothStep(0.,Cut?.35:1.13,T);
    H.PC->SetControlRotation(FQuat::Slerp(S.Direction.Quaternion(),Look.Quaternion(),Blend).Rotator());
    double Sink=FMath::SmoothStep(.8,1.18,T)*(1-FMath::SmoothStep(1.35,2.65,T));
    Pawn->Eye->SetRelativeLocation({0,0,80-(Reduced?3:35)*Sink});
}
