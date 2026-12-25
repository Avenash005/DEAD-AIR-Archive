#include "LineStory.h"
#include "Friends.h"
#include "Horror.h"
#include "Broadcast.h"
#include "GameFramework/PlayerController.h"

namespace
{
double Rise(double T) {return FMath::SmoothStep(0.,1.,T);}
double Paper(double T){return Rise((T-5.65)/.77)*Rise((9.7-T)/.84);}
}
void FLineStory::Props()
{
    auto V=State.Beat;
    double T=State.Time;
    FVector Eye;FRotator Look;
    H.PC->GetPlayerViewPoint(Eye,Look);
    double S=FMath::Tan(FMath::DegreesToRadians(D.Settings->Fov*.5));
    auto InView=[&](double X,double Y,double Z){return Eye+Look.RotateVector({X,S*Y,S*Z});};
    auto& A=H.Props;
    auto* Phone=A["Phone"];
    auto* Set=A["Receiver"];
    bool OffHook=V>=B::Lift && (V<B::Cut || (V==B::Cut && T<1.1));
    Phone->SetActorHiddenInGame(OffHook);
    A["Cradle"]->SetActorHiddenInGame(!OffHook);
    A["Flex"]->SetActorHiddenInGame(!OffHook);
    Set->SetActorHiddenInGame(!OffHook);
    if (OffHook)
    {
        FTransform Start=Phone->GetActorTransform();
        A["Cradle"]->SetActorTransform(Start);
        double Lift=V==B::Lift?Rise(T):V==B::Cut?Rise(1-T/1.1):1;
        double Listen=V==B::Connect?Rise(T/1.7):V==B::Lift || V==B::Cut?0:1;
        FQuat Q=Look.Quaternion()*FRotator(0,8,-62-12*Listen).Quaternion();
        FVector Center=InView(34,-11-2.7*Listen,-3+sin(F.Echo.Clock*3)*.32);
        FVector Local(6,0,13);
        FTransform End(Q,Center-Q.RotateVector(Local*S*.68),FVector(S*.68));
        FTransform X;
        X.Blend(Start,End,Lift);
        X.AddToTranslation(FVector(0,0,12*sin(PI*Lift)));
        Set->SetActorTransform(X);
        FVector P=Start.TransformPosition(FVector(5,11,6));
        FVector Delta=X.TransformPosition(FVector(6,11,12))-P;
        A["Flex"]->SetActorTransform(FTransform(Delta.Rotation(),P,FVector(Delta.Size(),1,1)));
    }
    FTransform Drawer=H.Base["Drawer"];
    double Open=V==B::Drawer?Rise(T/.85):V>=B::Return?1.:0.;
    Drawer.AddToTranslation(FVector(21*Open,0,0));
    A["Drawer"]->SetActorTransform(Drawer);
    auto* Part=A["Rosette"];
    bool Take=V==B::Drawer && T>.55;
    Part->SetActorHiddenInGame(!(Take || V>=B::Fit));
    if (Take || V>=B::Fit)
    {
        FTransform Hand(Look,InView(39,-5,-3),FVector(S*.77));
        FTransform Source(FRotator(0,180,0),Drawer.GetLocation()+FVector(5,0,7));
        FTransform Final(FRotator(0,-90,0),A["Socket"]->GetActorLocation()+FVector(0,4,0));
        FTransform Pose;
        if (Take) Pose.Blend(Source,Hand,Rise((T-.55)/.7));
        else Pose.Blend(Hand,Final,V==B::Power?1.:Rise((T-.25)/1.35));
        Part->SetActorTransform(Pose);
    }
    if (State.Silent && F.Wake.Beat<=EWake::Reach)
        A["KitchenTool"]->SetActorLocationAndRotation({842,623,2},FRotator(89,31,0));
}
void FLineStory::Hands(FFriendRig& Rig)
{
    auto V=State.Beat;
    double T=State.Time;
    bool Dinner=F.Night==ENight::Dinner && F.Served && H.Seated();
    double Lift=Dinner?Paper(F.Elapsed):0;
    auto* Note=H.Props["Fifty"];
    Note->SetActorHiddenInGame(Lift<=0 || State.Empty);
    if (Lift>0 && !State.Empty)
    {
        FVector Eye;FRotator Look;
        H.PC->GetPlayerViewPoint(Eye,Look);
        double S=FMath::Tan(FMath::DegreesToRadians(D.Settings->Fov*.5));
        FVector At=Eye+Look.RotateVector(FVector(34,(10-7*Lift)*S,(-30+26*Lift)*S));
        Note->SetActorTransform(FTransform(Look.Quaternion()*FRotator(2,6,6-12*Lift).Quaternion(),At,FVector(1.04*S)));
        Rig.Joint("Right",11+24*Lift,-19,-38,FVector(0,-2*Lift,13*Lift));
        Rig.Joint("Left",13+18*Lift,18,16,FVector(0,6*Lift,11*Lift));
    }
    if (V>=B::Lift && V<=B::Cut)
    {
        double Hold=V==B::Lift?Rise(T):V==B::Cut?Rise(1-T/1.1):1;
        Rig.Joint("curlLeft",-53*Hold);
        Rig.Joint("Left",16+31*Hold,20,-41*Hold,FVector(0,-5*Hold,10*Hold));
        double Dip=V==B::Payment?Rise((T-2.5)/.7):V==B::Pocket?1-Rise((T-2.2)/1.15):0;
        double Palm=V==B::Pocket?Rise((T-2.2)/1.15)*Rise((15-T)/1.5):0;
        Rig.Joint("Right",8+23*Palm,-12-14*Palm,-41+140*Palm,FVector(0,3-3*Palm,-18*Dip+10*Palm));
    }
    if (V==B::Drawer || V==B::Fit)
    {
        double U=sin(PI*FMath::Min(T/2.2,1.));
        Rig.Joint("curlLeft",-18-28*U);
        Rig.Joint("Left",13+25*U,16,-16,FVector(12*U,3*U,7*U));
    }
}
bool FLineStory::Follows() const
{
    return State.Beat>=B::Search && State.Beat<B::Power && State.Beat!=B::Grief &&
        FVector::Dist2D(R.Here(),F.Echo.Selva)>225;
}
FVector FLineStory::Lead() const
{
    if (State.Beat==B::Available && State.Time<6) return {757,646,0};
    if (State.Beat<=B::Cut) return {127,222,0};
    if (D.WakeRoute && State.Beat==B::Power)
        return F.Wake.Beat>EWake::Recognition || (F.Wake.Beat==EWake::Recognition && F.Wake.Time>=3.45)?FVector(596,231,0):FVector(394,190,0);
    if (State.Beat==B::Power) return {733,298,0};
    if (State.Beat==B::Grief || FVector::Dist2D(R.Here(),F.Echo.Selva)<225) return {698,594,0};
    auto P=R.Here();
    if (Found() && P.Y<332 && F.Echo.Mani.Y>363 && State.Time<6)
        return {666,380,0};
    return P;
}
void FLineStory::Face(int K,float& Facing) const
{
    if (K==2)
    {
        if (State.Silent) Facing=-129;
        else if (State.Beat>=B::Missing) Facing=-105+8*sin(F.Echo.Clock*.81);
    }
    else if (R.Walk<.1)
    {
        auto Goal=State.Beat==B::Power && D.WakeRoute?
            (F.Wake.Beat<EWake::Recognition?FVector(460,92,100):FVector(670,50,90)):
            State.Beat==B::Grief?F.Echo.Selva:R.Here();
        if (F.Echo.Clock<F.Echo.ListenUntil && !Found()) Goal=F.Echo.Interest;
        Facing=(Goal-F.Echo.Mani).Rotation().Yaw;
    }
}
bool FLineStory::Pose(int K,FFriendRig& Rig)
{
    double T=F.Echo.Clock;
    if (K==2)
    {
        if (State.Silent) Rig.Joint("eyes",0,0,0,FVector::ZeroVector,FVector(1,1,.05));
        double Weight=State.Beat>=B::Missing?1:.38;
        double Shake=State.Silent?0:sin(T*26)*.95;
        Rig.Joint("hips",0,0,0,FVector(0,0,State.Silent?-61:-43));
        Rig.Joint("chest",State.Silent?-61:-22-15*Weight+Shake,0,State.Silent?24:3);
        Rig.Joint("head",State.Silent?-41:-16-9*Weight,State.Silent?0:18*sin(T*1.5),State.Silent?34:0);
        for (bool Left:{true,false})
        {
            Rig.Joint(Left?"thighL":"thighR",State.Silent?79:62);
            Rig.Joint(Left?"shinL":"shinR",State.Silent?-63:-118);
            Rig.Joint(Left?"armL":"armR",State.Silent?4:60+Shake,0,Left?16:-15);
            Rig.Joint(Left?"elbowL":"elbowR",State.Silent?8:85);
        }
        return true;
    }
    double Shock=State.Beat==B::Grief?Rise(State.Time/1.2):0;
    double Uneasy=Found()?1:State.Beat>=B::Payment?.55:.22;
    if (State.Beat==B::Power) Uneasy=.24;
    Rig.Joint("chest",-6-19*Shock+Uneasy*sin(T*6),0,-3);
    Rig.Joint("head",-8-14*Shock,Uneasy*52*FMath::Pow(FMath::Max(0.,sin(T*1.11)),7.),5*Uneasy);
    Rig.Joint("armR",18+42*Uneasy,0,-14);
    Rig.Joint("elbowR",28+75*Uneasy);
    return true;
}
