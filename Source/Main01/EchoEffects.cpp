#include "Horror.h"
#include "LineStory.h"
#include "Ritual.h"
#include "Broadcast.h"
#include "Components/AudioComponent.h"
#include "Components/PointLightComponent.h"
#include "GameFramework/PlayerController.h"

namespace
{
using FX=EEffect;
using Stage=ERespite;
FTransform Destination(FName Key,FTransform From)
{
    if (Key=="Seat") return FTransform(FRotator(0,87,0),FVector(182,414,0));
    if (Key=="Glide") return FTransform(FVector(424,387,2));
    if (Key=="Copper") return FTransform(FRotator(90,40,0),FVector(168,152,6));
    if (Key=="Family") return FTransform(FRotator(90,90,0),FVector(121,426,4));
    if (Key=="Drop") return FTransform(FVector(870,614,2));
    if (Key=="Leaf") From.SetRotation(FRotator(0,84,0).Quaternion());
    return From;
}
}
void FHorror::Finish(bool Interrupted)
{
    auto* R=Find(Q.Active);
    if (!R) return;
    if (R->Recovery==EReturn::Settle)
    {
        FTransform Final=Destination(R->Anchor,H.Base[R->Anchor]);
        Q.Moved.Add(R->Anchor,Final);
        H.Props[R->Anchor]->SetActorTransform(Final);
    }
    if (R->Dim) Mood(1);
    if (R->Effect==FX::Curtain) H.Props[R->Anchor]->SetActorTransform(H.Base[R->Anchor]);
    GhostLight->SetIntensity(0);
    H.Props["Visitor"]->SetActorHiddenInGame(true);
    H.Props["Watcher"]->SetActorHiddenInGame(true);
    if (Interrupted) {Voices[0]->Stop();Voices[1]->Stop();}
    Q.Active=NAME_None;
    Q.Playing=Q.Stare=0;
    if (!PendingRestore) H.Save();
    PendingRestore=false;
}
void FHorror::Play(float Dt)
{
    const auto* R=Find(Q.Active);
    if (!R) return;
    double Old=Q.Playing;
    Q.Playing+=Dt;
    double T=Q.Playing,U=FMath::Clamp(T/R->Duration,0.,1.);
    auto Cue=[&](double At){return Old<At && T>=At;};
    auto* A=H.Props[R->Anchor];
    if (R->Effect==FX::Window)
    {
        auto* Figure=H.Props["Watcher"];
        Figure->SetActorLocationAndRotation(Q.Origin,FRotator(0,90,0));
        Figure->SetActorHiddenInGame(false);
        if (D.Signal)
        {
            GhostLight->SetWorldLocation(Q.Origin+FVector(28,23,155));
            GhostLight->SetAttenuationRadius(86);
            GhostLight->SetIntensity(1900*FMath::SmoothStep(0.,.72,T));
        }
        // Trace to the glazing. The exterior mesh is beyond the window collision.
        auto State=Notice(A->GetActorLocation()+FVector(0,0,10),32,A);
        if (FVector::Dist2D(Here(),Q.Origin)<125) {Finish();return;}
        Q.Stare=State==ENotice::Inspected?Q.Stare+Dt:0;
        if (Q.Stare>=1.85 && !Q.WindowStartle)
        {
            Q.WindowStartle=true;
            Sound("Knot",Q.Origin+FVector(0,28,130),D.Settings->Reduced?.26f:.55f);
            Finish();return;
        }
    }
    if (R->Effect==FX::Rush)
    {
        auto* Girl=H.Props["Visitor"];
        bool Reduced=D.Settings->Reduced && R->Soften;
        if (Old==0)
        {
            for (auto* V:Voices) V->Stop();
            for (const auto& S:D.OneShots) if (auto* V=S.Key.Get()) V->Stop();
        }
        float Fade=Reduced?.95f:.48f;
        Mood(1-FMath::SmoothStep(0.f,Fade,float(T))+FMath::SmoothStep(3.45f,4.8f,float(T)));
        bool Show=T>1.45 && T<3.42;
        Girl->SetActorHiddenInGame(!Show);
        if (Show)
        {
            double Rush=FMath::SmoothStep(2.27,3.42,T);
            auto Dir=(Q.Destination-Q.Origin).GetSafeNormal2D();
            FVector P=FMath::Lerp(Q.Origin,Q.Destination-Dir*62,Rush);
            P.Z=4+21*Rush+sin(T*17)*2;
            Girl->SetActorLocationAndRotation(P,FRotator(4+11*Rush,Dir.Rotation().Yaw,-9+4*sin(19*T)));
            GhostLight->SetAttenuationRadius(183);
            GhostLight->SetWorldLocation(P+Dir*65+FVector(0,0,D.Signal?130.:108.));
            GhostLight->SetIntensity((D.Signal?1.8:1.)*(Reduced?7800:10800)*FMath::SmoothStep(1.45,1.85,T));
            if (Cue(2.21)) Sound("Rush",P,.39f,1);
            if (Cue(2.32)) Sound(R->Sound,P,Reduced?.42f:.64f);
            Voices[0]->SetWorldLocation(P+FVector(0,0,115));
            Voices[1]->SetWorldLocation(P);
        }
        else GhostLight->SetIntensity(0);
    }
    if (R->Effect==FX::Curtain)
    {
        auto X=H.Base[R->Anchor];
        X.AddToTranslation(FVector(sin(T*11)*7,sin(PI*U)*34,6*sin(T*9)));
        A->SetActorTransform(X);
    }
    if (R->Effect==FX::Shift && !Q.Moved.Contains(R->Anchor))
    {
        // Commit both endpoints at selection, after the continuous unseen gate.
        auto Final=Destination(R->Anchor,H.Base[R->Anchor]);
        Q.Moved.Add(R->Anchor,Final);
        A->SetActorTransform(Final);
    }
    if (R->Effect==FX::Toss || R->Effect==FX::Fall || R->Effect==FX::Hinge)
    {
        auto Start=H.Base[R->Anchor], End=Destination(R->Anchor,Start);
        double W=FMath::Clamp(U*1.18,0.,1.);
        FTransform X;
        X.Blend(Start,End,R->Effect==FX::Fall?W*W:FMath::SmoothStep(0.,1.,W));
        if (R->Effect==FX::Toss) X.AddToTranslation(FVector(0,0,117*sin(W*PI)));
        A->SetActorTransform(X);
        if (R->Effect!=FX::Hinge && Cue(R->Duration/1.18)) Sound(R->Sound,A->GetActorLocation(),.58f);
    }
    if (R->Id=="Steps") Voices[0]->SetWorldLocation(Q.Origin-FVector(251*U,0,0));
    if (U>=1) Finish();
}
void FHorror::Tick(float Dt)
{
    if (F.Night!=ENight::Trapped) return;
    PendingRestore=false;
    Q.Clock+=Dt;
    Q.Time+=Dt;
    Freeze=FMath::Max(0.,Freeze-Dt);
    bool Busy=H.Remaining>0 || !H.Target.IsNone() || H.PC->WasInputKeyJustPressed(EKeys::F);
    if (Busy) Freeze=2.2;
    if (Q.HasWater || Q.GaveWater) H.Props["Water"]->SetActorHiddenInGame(true);
    bool Later=H.Call && Q.Stage==Stage::Office;
    if (!Later) Story(Dt);
    if (H.Call && Q.Stage==Stage::Office) H.Call->Tick(Dt);
    Follow(Dt);
    if (Q.Stage==Stage::Chair || Q.Stage==Stage::Listen || Q.Stage==Stage::Calm || (Q.Stage==Stage::Office && !(H.Call && H.Call->Free())))
    {
        if (!Q.Active.IsNone()) Finish(true);
        return;
    }
    Unseen("PaneHall",83,Dt);
    Unseen("Seat",54,Dt);
    Unseen("Glide",17,Dt);
    if (!Q.Active.IsNone()) Play(Dt);
    else
    {
        Q.Tension=FMath::Clamp(Q.Tension+Dt*(Here().Z>0 && H.PC->GetPawn()->GetVelocity().Size2D()>40?.014f:.009f),0.f,1.f);
        if (Q.Clock>=Q.Next && !Busy && Freeze<=0 && !(D.bTest && D.RunMode=="Study" && H.EchoCase!=37))
        {
            if (auto* Rule=Pick()) {Begin(*Rule);Play(Dt);}
            else Q.Next=Q.Clock+.6;
        }
    }
#if !UE_BUILD_SHIPPING
    if (D.bTest && (D.RunMode=="Study" || FParse::Param(FCommandLine::Get(),TEXT("EchoDebug"))))
        H.EchoDebug=FString::Printf(TEXT("OSAI   %d   room %d   tension %.2f   %s   dogs %d   quiet %.1f"),Q.Seed,Room(),Q.Tension,*Q.Active.ToString(),Q.Barks,FMath::Max(0.,Q.Next-Q.Clock));
#endif
}
