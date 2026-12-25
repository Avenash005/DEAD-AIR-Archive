#include "Awakening.h"
#include "Broadcast.h"
#include "Horror.h"
#include "Components/PoseableMeshComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Materials/MaterialInstanceDynamic.h"

namespace
{
using W=EWake;
double EaseAt(double T,double Start,double End){return FMath::SmoothStep(Start,End,T);}
const FVector Rest(842,623,2), ManiMark(645,214,0), Contact(670,275,0);
void ResetRig(FFriendRig& Rig)
{
    for (auto& Bone:Rig.Pose) Bone=FTransform::Identity;
    Rig.Joint("spoon",0,0,0,FVector::ZeroVector,FVector(.001));
}
FTransform Grip(const FFriendRig& Rig,double Pitch)
{
    auto Wrist=Rig.Pose[Rig.Bones["wristR"]];
    FVector Hand=Wrist.TransformPositionNoScale({1,0,-6});
    return FTransform(FRotator(Pitch,0,0),Hand)*Rig.Body->GetComponentTransform();
}

// Shared by the actual struggle, its final tableau and the intercepted signal.
void Strain(FFriendRig& Rig,bool Mani,double Time)
{
    ResetRig(Rig);
    const double U=FMath::Clamp(Time,0.,5.);
    double Down=EaseAt(U,3.5,4.95);
    double Lurch=(sin(U*5.7)+.47*sin(U*11))*EaseAt(U,0,.5)*(1-Down);
    double Lean=Mani?Down:0;
    FVector Root=Mani?ManiMark:Contact;
    Root+=FVector(Lurch*6,3*Lurch-8*Lean,0);
    Rig.Body->SetWorldLocationAndRotation(Root,FRotator(0,Mani?65:-111,0));
    Rig.Joint("hips",0,0,0,{0,0,-68*Lean});
    Rig.Joint("chest",(Mani?5:-12)+9*Lurch-56*Lean,7*Lurch,32*Lean);
    Rig.Joint("head",6+16*Lurch-39*Lean,Mani?-26:18,11*Lurch+21*Lean);
    Rig.Joint("curlR",0,0,Mani?-18:-51);
    Rig.Joint("browR",0,0,Mani?12:-9,{0,0,Mani?.63:-.32});
    if (Mani) Rig.Joint("eyes",0,0,0,FVector::ZeroVector,FVector(1,1,1-.96*Down));
    for (bool Right:{true,false})
    {
        double Side=Right?1:-1;
        Rig.Joint(Right?"thighR":"thighL",Lean*(83+Side*5),Lean*Side*21);
        Rig.Joint(Right?"shinR":"shinL",-65*Lean);
        Rig.Joint(Right?"armR":"armL",(Mani?59:67)+Side*(15*Lurch+8)-58*Down,0,-Side*14);
        Rig.Joint(Right?"elbowR":"elbowL",36+Side*15*Lurch-24*Down,-Side*15);
    }
    Rig.Commit();
}
struct FStep { double At; FVector Place; double Yaw; };
const FStep WakePath[]={
    {0,{665,12,0},156},{.8,{665,12,0},90},{3.68,{665,182,0},90},
    {4.45,{665,182,0},90},{8.35,{665,420,0},90},{9.62,{740,453,0},24},
    {10.08,{740,453,0},53},{11.6,{807,523,0},65},{13,{820,584,0},90}
};
FVector March(double T,double& Yaw,double& Stride)
{
    double Length=0;
    for (int i=1;i<UE_ARRAY_COUNT(WakePath);++i)
    {
        auto& A=WakePath[i-1];auto& B=WakePath[i];
        double Delta=(B.Place-A.Place).Size();
        if (T<=B.At)
        {
            double U=(T-A.At)/(B.At-A.At);
            Yaw=FMath::Lerp(A.Yaw,B.Yaw,EaseAt(U,0,.69));
            Stride=Delta>0?sin((Length+U*Delta)*PI/43)*FMath::Min(1.,(13-T)*3):0;
            return FMath::Lerp(A.Place,B.Place,U);
        }
        Length+=Delta;
    }
    return WakePath[UE_ARRAY_COUNT(WakePath)-1].Place;
}
}

bool FAwakening::Perform(int Index,FFriendRig& Rig)
{
    if (F.WireStory.Beat!=ELineBeat::Power || (Index!=0 && Index!=3)) return false;
    W B=S.Beat;
    double T=S.Time;
    bool Mani=Index==0;
    auto* Tool=H.Props["KitchenTool"];
    if (B>=W::Struggle && (Mani || B<=W::Black))
    {
        Strain(Rig,Mani,B==W::Struggle?T:5.);
        if (!Mani) {Arun=Rig.Body->GetComponentLocation();Tool->SetActorTransform(Grip(Rig,58));}
        return true;
    }
    ResetRig(Rig);
    if (Mani)
    {
        double Move=R.Walk;
        double Gait=sin(F.Echo.Clock*9)*Move;
        double Fright=B==W::Relief?1-EaseAt(T,0,4):B==W::Signal?.32:B==W::Prediction?EaseAt(T,.3,2.2):1;
        double Breath=sin(F.Echo.Clock*5)*Fright;
        double Guard=B==W::Attack?EaseAt(T,.1,.9):0;
        FVector Goal=B<W::Recognition?FVector(460,92,100):Arun;
        if (B==W::Recognition && T<3.2) Goal=R.Here();
        if (B==W::Door || (B==W::Recognition && T>=3.2)) Goal={665,60,0};
        double Yaw=Move>.1?R.Turn:(Goal-F.Echo.Mani).Rotation().Yaw;
        if (B>=W::Look && B<=W::Whisper) Yaw=-83;
        double Glance=B==W::Recognition?39*sin(T*2.22):B==W::Turn?13*sin(T*4):0;
        FVector Root=F.Echo.Mani;
        if (B==W::Attack) Root=FMath::Lerp(Root,ManiMark,Guard);
        Rig.Body->SetWorldLocationAndRotation(Root,FRotator(0,Yaw,0));
        Rig.Joint("chest",-4+8*Fright+Breath,0,-3*Fright);
        Rig.Joint("head",-9+8*Fright+Breath,Glance,5*Fright);
        for (bool Right:{true,false})
        {
            double Side=Right?1:-1;
            Rig.Joint(Right?"armR":"armL",9-15*Side*Gait+14*Fright+38*Guard,0,-Side*(7+8*Fright));
            Rig.Joint(Right?"elbowR":"elbowL",13+Fright*(Right?51:32)+Breath*2);
            Rig.Joint(Right?"thighR":"thighL",Side*Gait*23);
            Rig.Joint(Right?"shinR":"shinL",-19*FMath::Max(0.,Side*Gait));
        }
        Rig.Commit();
        return true;
    }
    if (F.Final.Beat>=EFinalBeat::Reveal)
    {
        // Reconstruct the still figure and dropped prop even on a fresh load.
        Arun={670,275,53};
        Tool->SetActorLocationAndRotation({706,298,2},FRotator(90,48,0));
        Rig.Body->SetWorldLocationAndRotation(Arun,FRotator(0,-7,0));
        Rig.Joint("chest",-7,0,4);
        Rig.Joint("head",-42,-14,12);
        Rig.Joint("eyes",0,0,0,FVector::ZeroVector,FVector(1,1,.04));
        Rig.Joint("pupils",0,0,0,FVector::ZeroVector,FVector(.01));
        Rig.Joint("armL",3,0,7);Rig.Joint("armR",2,0,-4);
        Rig.Joint("thighL",-4);Rig.Joint("shinR",-9);
        Rig.Commit();
        return true;
    }
    Arun={893,-77,-15};
    if (B<W::Rise) return false;
    double Yaw=156,Stride=0,Float=0,Lie=0,Crouch=0,GripWeight=0,Glance=-8;
    double Awake=B==W::Return?EaseAt(T,.08,.59):B>W::Return?1:0;
    if (B==W::Rise)
    {
        Lie=1-EaseAt(T,.92,3.97);
        Float=EaseAt(T,.68,2.75)*(1-EaseAt(T,4.58,6));
        Arun=FMath::Lerp(Arun,FVector(665,12,0),EaseAt(T,1.25,4.65));
        Arun.Z+=Float*47;
        Yaw=156+24*Lie;
    }
    else if (B<=W::Whisper)
    {
        Arun={665,12,0};
        Glance-=B==W::Look?55*EaseAt(T,.33,3.12):B==W::Whisper?55:0;
    }
    else if (B==W::Crossing)
    {
        Arun=March(T,Yaw,Stride);Glance=-63+55*EaseAt(T,0,1.2);
    }
    else if (B<=W::Turn)
    {
        Arun={820,584,0};
        Crouch=B==W::Reach?EaseAt(T,.12,1.49)*(1-EaseAt(T,1.74,3.18)):0;
        GripWeight=B==W::Reach?EaseAt(T,1.48,1.65):1;
        Yaw=90+(B==W::Turn?161*EaseAt(T,.51,4.04):0);
        if (B==W::Turn) Glance+=36*sin(PI*EaseAt(T,0,3.6));
    }
    else if (B==W::Attack)
    {
        double U=EaseAt(T,0,1.15);
        FVector Bend(669,392,0);
        Arun=U<.33?FMath::Lerp(FVector(820,584,0),FVector(804,452,0),U/.33):
            U<.7?FMath::Lerp(FVector(804,452,0),Bend,(U-.33)/.37):FMath::Lerp(Bend,Contact,(U-.7)/.3);
        Yaw=251-39*sin(U*PI)+3*U;Stride=1.8*sin(U*6*PI);GripWeight=1;
    }
    else
    {
        Arun=Contact;
        Yaw=-111+(B==W::Return?104*EaseAt(T,.44,2.58):104);
        Glance=B==W::Return?35*sin(T*2.9):B==W::Question?27*sin(T*1.39):5*sin(F.Echo.Clock);
        GripWeight=1;
    }
    double Land=B==W::Rise?EaseAt(T,5.72,6)*(1-EaseAt(T,6,6.48)):0;
    if (Rig.Bones.Contains("curlR"))
    {
        Arun.Z-=3.14*Land;
        if (B==W::Rise && T<=FApp::GetDeltaTime()+.001) H.CastTeam->Mark(3,"Possession");
        if (B==W::Look) Glance-=9*EaseAt(T,.15,.47)*(1-EaseAt(T,.5,2.7));
        if (B==W::Return) Glance+=13*sin(T*4.4)*(1-EaseAt(T,.25,2.2));
        Rig.Joint("curlR",0,0,-49*GripWeight*(B==W::Drop?1-EaseAt(T,.14,.37):B>W::Drop?0:1));
        Rig.Joint("wristL",-22*Float+13*Awake,0,26*(1-Awake));
        Rig.Joint("browL",0,0,-9+18*Awake,{0,0,-.33+.91*Awake});
        Rig.Joint("browR",0,0,7-16*Awake,{0,0,-.38+.62*Awake});
        Rig.Joint("pupils",0,0,0,{0,.28*sin(Glance*.05),0},{1,1,1-.95*Lie});
    }
    Rig.Body->SetWorldLocationAndRotation(Arun,FRotator(0,Yaw,0));
    double Lean= B==W::Attack?-24:-8+5*Awake;
    Rig.Joint("hips",90*Lie,0,0,{0,0,-50*Crouch});
    Rig.Joint("chest",Lean*(1-Lie)-52*Crouch,0,Float*7);
    Rig.Joint("head",-12-12*Float+14*Awake,Glance,13*(1-Awake)+6*Lie);
    Rig.Joint("eyes",0,0,0,FVector::ZeroVector,FVector(1,1,1-.95*Lie));
    if (B==W::Question) Rig.Joint("lip",0,0,0,FVector::ZeroVector,FVector(1,1,1+1.7*FMath::Abs(sin(T*10))));
    for (bool Right:{true,false})
    {
        double Side=Right?1:-1;
        Rig.Joint(Right?"thighR":"thighL",17*Stride*Side+16*Land+68*Crouch+Float*(Right?12:-6));
        Rig.Joint(Right?"shinR":"shinL",-135*Crouch-32*Land-18*FMath::Max(0.,Stride*Side)-Float*13);
        if (Rig.Bones.Contains("curlR")) Rig.Joint(Right?"footR":"footL",16*Land+67*Crouch-16*Float-10*Stride*Side);
        double Reach=Right?Crouch:0;
        Rig.Joint(Right?"armR":"armL",8+52*Reach+Float*(Right?-13:15)+
            (B==W::Attack?52:Right?17*GripWeight:0),0,-Side*(6+12*Float));
        Rig.Joint(Right?"elbowR":"elbowL",8+Float*8+Awake*(Right?5:41));
    }
    // Solve the remaining hand offset in parent space at the floor contact.
    if (Crouch>0)
    {
        auto LocalPose=Rig.Pose;
        Rig.Commit();
        auto Wrist=Rig.Pose[Rig.Bones["wristR"]];
        FVector Error=Rig.Body->GetComponentTransform().InverseTransformPosition(Rest)-Wrist.TransformPositionNoScale({1,0,-6});
        auto Shift=Rig.Pose[Rig.Bones["elbowR"]].InverseTransformVectorNoScale(Error);
        Rig.Pose=MoveTemp(LocalPose);
        Rig.Pose[Rig.Bones["wristR"]].AddToTranslation(Shift*FMath::Pow(Crouch,4.));
    }
    Rig.Commit();
    if (GripWeight>0)
    {
        FTransform Pose;
        Pose.Blend(FTransform(FRotator(89,31,0),Rest),Grip(Rig,75+85*(1-Crouch)),GripWeight);
        if (B>=W::Drop)
        {
            double Fall=B==W::Drop?FMath::Clamp((T-.29)/.4,0.,1.):1;
            FTransform Ground(FRotator(90,48,0),FVector(706,298,2));
            FTransform Start=Pose;
            Pose.Blend(Start,Ground,Fall*Fall);
            Pose.AddToTranslation({0,0,B==W::Drop?3*sin(PI*EaseAt(T,.69,.87)):0});
        }
        Tool->SetActorTransform(Pose);
    }
    return true;
}

void FAwakening::Picture(double At)
{
    Strain(Future[0],true,At);
    Strain(Future[1],false,At);
    Prop->SetWorldTransform(Grip(Future[1],58));
}
