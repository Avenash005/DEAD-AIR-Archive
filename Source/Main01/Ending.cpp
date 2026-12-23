#include "Ending.h"
#include "Broadcast.h"
#include "Friends.h"
#include "Horror.h"
#include "Ritual.h"
#include "LineStory.h"
#include "Components/AudioComponent.h"
#include "Components/BoxComponent.h"
#include "Components/DynamicMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

namespace
{

const FVector FriendAt(670,275,165), Front(4,123,107);
}
FEnding::FEnding(UHomeOpening& Owner):
    H(Owner),F(*H.Facts),S(F.Final),D(*H.D),R(*H.Horror),Ritual(*H.Ritual) {}

bool FEnding::Held() const
{
    return S.Beat==EFinalBeat::Blackout || S.Beat>=EFinalBeat::Slam;
}

void FEnding::CutSound()
{
    for (auto* V:R.Voices) V->Stop();
    for (auto& Pair:D.OneShots) if (auto* V=Pair.Key.Get()) V->Stop();
    for (auto& L:D.Layers) L.Audio->SetVolumeMultiplier(0);
    D.RoomGain=0;
    Ritual.Carrier->SetVolumeMultiplier(0);
}

void FEnding::Enter(EFinalBeat Beat)
{
    S.Beat=Beat;
    S.Time=S.Seen=0;
    H.Target=NAME_None;
    H.Remaining=0;
    H.Prompt.Reset();
    switch (Beat)
    {
    case EFinalBeat::Blackout:
        CutSound();
        Ritual.SetFlame(false);
        R.Sound("Trip",FriendAt,.46f);
        break;
    case EFinalBeat::Reveal:
        // Both the new pose and the fourth mark are installed behind black.
        F.Marks|=8;
        break;
    case EFinalBeat::Alone: R.Sound("Breath",R.Here(),.32f,2);break;
    case EFinalBeat::Rattle: R.Sound("Scrape",{392,191,39},.42f);break;
    case EFinalBeat::Opening: R.Sound("Hinge",Front,.56f);break;
    case EFinalBeat::Slam: R.Sound("Rush",Front,.38f);break;
    case EFinalBeat::Silence:
        Ritual.SetFlame(false);
        CutSound();
        R.Sound("DropRoom",Front,.93f);
        R.Sound("Knot",Front,.58f,1);
        S.Origin=R.Here();
        // Look into clear floor space even if the approach came along a wall.
        S.Direction=FRotator(-6,(FVector(278,187,90)-S.Origin).Rotation().Yaw,0);
        break;
    case EFinalBeat::Extinguished:
        Figures[0]->SetVisibility(false);
        Ritual.SetFlame(false);
        break;
    case EFinalBeat::Flight:
        R.Sound("Rush",R.Here(),.83f);
        break;
    case EFinalBeat::Snow: CutSound();R.Sound("Arc",{361,-450,-158},.36f);break;
    case EFinalBeat::EndTitle: CutSound();R.Sound("Snap",{361,-450,-158},.25f);break;
    case EFinalBeat::Credits:
        CutSound();
        S.Complete=true;
        if (!D.bTest) UGameplayStatics::SaveGameToSlot(&F,TEXT("FinalAir_Completed_v1"),0);
        break;
    default: break;
    }
    H.Save();
    if (D.bTest) UE_LOG(LogTemp,Display,TEXT("FINAL beat=%d time=%.3f marks=%d player=%s"),int(Beat),H.Age,F.Marks,*R.Here().ToString());
}

void FEnding::Tick(float Dt)
{
    const double Last=S.Time;
    S.Time+=Dt;
    const double T=S.Time;
    auto Edge=[&](double At){return Last<At && T>=At;};
    auto* Pawn=CastChecked<AApartmentVisitor>(H.PC->GetPawn());
    auto Here=R.Here();
    double Range=FVector::Dist2D(Here,FriendAt);
    double Distance=FVector::Dist2D(Here,Front);
    if (S.Beat==EFinalBeat::Recovery)
    {
        if (S.Time<1.4 || Range>151 || Here.Y<165 || Here.Y>326 ||
            F.Marks!=7 || !F.Warning || !F.Lighter || !F.WireStory.Empty || !F.WireStory.Silent) return;
        Enter(EFinalBeat::Blackout);
    }
    if (!Prepared) Stage();
    D.LineQuiet=true;
    D.Flash=0;
    D.Outage=true;
    if (Held()) Pawn->GetCharacterMovement()->StopMovementImmediately();
    H.Prompt.Reset();
    bool Strike=(S.Beat==EFinalBeat::Blackout && S.Time>=1.4) || (S.Beat==EFinalBeat::Silence && S.Time>=3.1);
    bool Explore=S.Beat>=EFinalBeat::Reveal && S.Beat<=EFinalBeat::Threshold;
    if (Strike || Explore)
    {
        if (!F.Lit && (Strike || S.Time>2)) H.Prompt=TEXT("F    Strike lighter");
        if (H.PC->WasInputKeyJustPressed(EKeys::F) && Ritual.Flick<=0)
            Ritual.SetFlame(!F.Lit);
    }
    switch (S.Beat)
    {
    case EFinalBeat::Blackout:
        if (F.Lit && Ritual.Flick<=.22f) Enter(EFinalBeat::Reveal);
        break;
    case EFinalBeat::Reveal:
        if (F.Lit && Ritual.Flick<.19f && Range<167 && R.Notice(FriendAt,26)>=ENotice::Visible) S.Seen+=Dt;
        if (S.Seen>=2.2 && T>=3.8) Enter(EFinalBeat::Alone);
        else if (int(T/5)>int(Last/5)) R.Sound("Cloth",FriendAt,.34f);
        break;
    case EFinalBeat::Alone: if (T>=6) Enter(EFinalBeat::Rattle);break;
    case EFinalBeat::Rattle:
        for (int I=0;I<3;++I) if (Edge(2.2+I*.37)) R.Sound("Chink",{380.,181.+I*25,6.},.44f,I);
        if (T>=4.1) Enter(EFinalBeat::Opening);
        break;
    case EFinalBeat::Opening: if (T>=2.45) Enter(EFinalBeat::Threshold);break;
    case EFinalBeat::Threshold:
        // A player waiting on the threshold has already made the approach.
        if (T>=2.15 && Distance<139 && Here.X>0) Enter(EFinalBeat::Slam);
        break;
    case EFinalBeat::Slam: if (T>=.29) Enter(EFinalBeat::Silence);break;
    case EFinalBeat::Silence:
        if (Edge(1.05)) CutSound();
        if (F.Lit && Ritual.Flick<=.19f) Enter(EFinalBeat::Encounter);
        break;
    case EFinalBeat::Encounter:
        if (Edge(2.63)) R.Sound("Pant",Here+S.Direction.Vector()*65,.53f,2);
        if (T>=3.24) Enter(EFinalBeat::Extinguished);
        break;
    case EFinalBeat::Extinguished: if (T>=.31) Enter(EFinalBeat::Flight);break;
    case EFinalBeat::Flight:
        if (Edge(.69)) R.Sound("Smash",{237,-7,155},.63f,1);
        if (T>=2.45) Enter(EFinalBeat::Street);
        break;
    case EFinalBeat::Street:
        if (Edge(3.1)) R.Sound("Susurrus",{216,-270,-320},.22f,2);
        if (T>=9.6) Enter(EFinalBeat::Balcony);
        break;
    case EFinalBeat::Balcony: if (T>=4.5) Enter(EFinalBeat::Departure);break;
    case EFinalBeat::Departure: if (T>=4.9) Enter(EFinalBeat::Snow);break;
    case EFinalBeat::Snow: if (T>=1.34) Enter(EFinalBeat::EndTitle);break;
    case EFinalBeat::EndTitle: if (T>=4.6) Enter(EFinalBeat::Credits);break;
    default: break;
    }
    if (S.Beat>=EFinalBeat::Silence) H.PC->SetControlRotation(S.Direction);
    if (S.Beat>=EFinalBeat::Flight) Outside();
    Interior();
#if !UE_BUILD_SHIPPING
    if (D.bTest && D.RunMode=="Walk" && Last<.14 && S.Time>=.14)
    {
        H.Save();
        H.Call->Proof(200+int(S.Beat));
    }
#endif
}

void FEnding::Interior()
{
    EFinalBeat Beat=S.Beat;
    double T=S.Time;
    // Reapply after the earlier presentation pass on the transition frame.
    if (Ritual.PreviousLight!=1 || Beat==EFinalBeat::Extinguished || Beat==EFinalBeat::Silence) Ritual.Present();
    Ritual.Carrier->SetVolumeMultiplier(0);
    for (auto* L:D.Flashes) L->SetIntensity(0);
    H.Props["TV"]->FindComponentByClass<UStaticMeshComponent>()->SetMaterial(3,D.Feeds[0]);
    if (Beat<EFinalBeat::Flight)
    {
        D.RoomGain=Beat>=EFinalBeat::Opening && Beat<=EFinalBeat::Slam?.34f:0;
        D.Fade=(Beat==EFinalBeat::Blackout || (Beat==EFinalBeat::Silence && !F.Lit) || Beat==EFinalBeat::Extinguished ||
            (Beat==EFinalBeat::Reveal && T<.09) || (!F.Lit && Beat<EFinalBeat::Opening))?1:0;
    }
    double U=Beat==EFinalBeat::Opening?FMath::SmoothStep(0.,2.45,T):Beat==EFinalBeat::Threshold?1:
        Beat==EFinalBeat::Slam?1-FMath::Square(FMath::Min(1.,T/.29)):0;
    Aperture=U;
    auto* Door=H.Props["Exit"];
    // The outward arc never enters the walkable half-space. Keep an independent stop at the jamb.
    Door->SetActorEnableCollision(U==0);
    FRotator Rotation(0,180+90*U,0);
    Door->SetActorLocationAndRotation(FVector(4,70.5,0)+Rotation.RotateVector({0,-52.5,0}),Rotation);
    Landing->SetIntensity((D.Signal?112000:37000)*U);
    if (Beat>=EFinalBeat::Rattle) Disturb();
    if (Beat==EFinalBeat::Encounter)
    {
        double Lean=FMath::SmoothStep(.82,2.87,T);
        FVector Pos=S.Origin+S.Direction.RotateVector({102-10*Lean,11*Lean,0});
        Pos.Z=-14+1.4*sin(T*2);
        Figure(0,Pos,{0,S.Direction.Yaw+180,0},Lean);
    }
}

void FEnding::Disturb()
{
    double T=S.Beat==EFinalBeat::Rattle?S.Time:5;
    for (int I=0;I<3;++I)
    {
        auto* A=H.Props[FName(*FString::Printf(TEXT("Meal%d"),3-I))];
        double U=FMath::SmoothStep(.37*I,1.8+.37*I,T);
        double V=FMath::Clamp((T-1.8-.37*I)/.4,0.,1.);
        FVector P(387,191,15-4*I);
        P+=FVector(-53+I*30,28*I-32,(111-8*I))*U;
        P.Z=FMath::Lerp(P.Z,3.,V*V);
        A->SetActorEnableCollision(false);
        A->SetActorLocationAndRotation(P,{19*sin(PI*U),U*116,360*V});
    }
}
