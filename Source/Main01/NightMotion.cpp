#include "Ritual.h"
#include "Horror.h"
#include "Friends.h"

namespace
{
using N=ENight;
double Blend(double X){return FMath::SmoothStep(0.,1.,X);}
const FVector Corners[]={{481,297,0},{450,42,0},{67,54,0}};
const FVector Seats[]={{336,209,0},{346,104,0},{213,106,0}};
}
FVector FRitual::Victim() const
{
    if (F.Night==N::Dark)
    {
        FVector Bend(500,241,0);
        return F.Elapsed<1.2?FMath::Lerp(Corners[1],Bend,Blend(F.Elapsed/1.2)):
            FMath::Lerp(Bend,FVector(799,244,0),Blend((F.Elapsed-1.2)/1.15));
    }
    double Pull=F.Night==N::Drag?Blend(F.Elapsed/2.2):F.Night>N::Drag?1.:0.;
    return FVector(799-411*Pull,244+11*sin(Pull*PI*4),8*sin(Pull*PI));
}
FVector FRitual::Position(int K,float& Sit,float& Pace,float& Facing) const
{
    const N S=F.Night;
    const double T=F.Elapsed;
    double Gather=S==N::Dinner?Blend((T-33)/3):1;
    double Retreat=S<N::Retreat?0:S==N::Retreat?Blend((T-.55-K*.12)/2.9):1;
    Sit=S<N::Retreat?1:S==N::Retreat?1-Blend(T-K*.13):0;
    Pace=sin(PI*Retreat);
    FVector Start[]={FVector(339,222,0),FVector(374,87,0),FVector(188,103,0)};
    FVector P=FMath::Lerp(FMath::Lerp(Start[K],Seats[K],Gather),Corners[K],Retreat);
    FVector Goal=Board();
    if (S==N::Dinner && T<33 && H.Remaining>0)
    {
        if (H.Line.StartsWith(TEXT("Ravi"))) Goal=Start[1];
        if (H.Line.StartsWith(TEXT("Mani"))) Goal=Start[0];
        if (H.Line.StartsWith(TEXT("Selva"))) Goal=Start[2];
        if (H.Line.StartsWith(TEXT("Karthik"))) Goal=FVector(177,252,0);
        if (Goal==P) Goal=Board();
    }
    if ((S==N::Fire && T>2.4)||S==N::Relief) Goal=K==1?Corners[0]:Corners[1];
    if (S>=N::Dark)
    {
        double U=S==N::Dark?Blend(T/2.4):1;
        Pace=sin(PI*U);
        if (K==1)
        {
            P=Victim();
            Goal=FVector(205,245,0);
            if (S==N::Dark) Goal=FVector(799,244,0);
        }
        else
        {
            FVector Search=K==0?FVector(381,307,0):FVector(81,289,0);
            P=FMath::Lerp(P,Search,U);
            Goal=S<N::Dance?FVector(243,410,0):Victim();
            if (S>=N::After)
            {
                double V=S==N::After?Blend((T-3)/3.5):1;
                P=FMath::Lerp(Search,K==0?FVector(101,203,0):FVector(56,319,0),V);
                Pace=sin(V*PI);
                Goal=FMath::Lerp(Goal,FVector(4,123,0),V);
            }
        }
    }
    if (H.Horror && S==N::Trapped && (K==0 || K==2) && F.Echo.Stage!=ERespite::Locks)
        return H.Horror->ActorPose(K,Pace,Facing);
    Facing=(Goal-P).Rotation().Yaw;
    return P;
}
void FRitual::Pose(int K,FFriendRig& R) const
{
    const N S=F.Night;
    const double T=F.Elapsed;
    if (H.Horror && S==N::Trapped && (K==0 || K==2) && F.Echo.Stage!=ERespite::Locks)
    { H.Horror->Gesture(K,R); return; }
    if (S==N::Dinner && T<33 && !(T>10 && T<11.5)) return;
    if (S==N::Relief || (S==N::Dinner && T<12))
    {
        float Beat=sin(16*T+K);
        if (S==N::Dinner || T>2.35+K*.1)
        {
            R.Joint("chest",-5+3*Beat);
            R.Joint("head",9+6*Beat,5*K);
            R.Joint("lip",0,0,0,FVector::ZeroVector,FVector(1,1,2.1));
        }
        return;
    }
    if (S<=N::Questions)
    {
        double Touch=S==N::Questions?Blend(T*1.4)*(1-Blend(T-4)):0;
        R.Joint("chest",-7-27*Touch);
        R.Joint("head",-22+Touch*11);
        R.Joint("armR",30+Touch*44,-15*Touch);
        R.Joint("elbowR",23-18*Touch,-8);
        return;
    }
    if (S>=N::Dance && K==1)
    {
        // Hold on individual poses. Repeat one shoulder snap before the long freeze.
        double U=S==N::Dance?FMath::Fmod(T,2.35):1.18;
        double Snap=Blend((U-.31)*14)-Blend((U-.73)*17)+Blend((U-1.03)*21)-Blend((U-1.67)*10);
        double Bend=Blend((U-.61)*7)-Blend((U-1.83)*18);
        double Fall=S==N::Drag?Blend((T-.08)/.65):S>N::Drag?1.:0.;
        R.Joint("hips",90*Fall,0,0,FVector(0,0,-72*Fall));
        R.Joint("chest",(-31*Bend)*(1-Fall),16*Snap*(1-Fall),22*Snap*(1-Fall));
        R.Joint("head",37*Snap*(1-Fall),-62*Bend-8,32-57*Snap);
        R.Joint("armR",(-38+164*Snap)*(1-Fall)+31*Fall,17,-36);
        R.Joint("armL",(23+12*Bend)*(1-Fall),-30,54-36*Fall);
        R.Joint("elbowL",106-72*Snap);
        R.Joint("elbowR",52-35*Fall);
        if (R.Bones.Contains("curlL"))
        {
            double Lock=Blend((U-.22)*12)-Blend((U-.88)*11)+Blend((U-1.62)*15)-Blend((U-2.14)*9);
            double Weight=1-Fall;
            R.Joint("wristL",Weight*(57*Lock-26),19,-24*Bend);
            R.Joint("wristR",-41*Lock*Weight,0,32*Snap);
            R.Joint("curlR",0,0,-48*Lock);
            R.Joint("browL",0,0,17,{0,0,.51*Snap});
            R.Joint("head",Weight*(37*Snap-12*Lock)-19*Fall,Weight*(-62*Bend-8)+27*Fall,Weight*(32-57*Snap));
            R.Joint("elbowL",(106-72*Snap)*Weight+15*Fall);
            R.Joint("footR",18*Bend*Weight);
        }
        R.Joint("thighR",24*Bend*(1-Fall));
        R.Joint("shinR",-42*Bend*(1-Fall));
        R.Joint("thighL",0);
        R.Joint("shinL",0);
        R.Joint("eyes",0,0,0,FVector::ZeroVector,FVector(1,1,Fall>.9?.05:1.2));
        R.Joint("pupils");
        R.Joint("lip");
        return;
    }
    bool Search=S==N::Dark || S==N::Search;
    float Fear=K==2?1.f:.6f;
    float Tremor=sin(H.Age*27+K)*Fear;
    R.Joint("chest",Search?-12:-6*Fear,4*Tremor,-3*K);
    R.Joint("head",S<N::Dark?-25:Search?-18:-8,Search?24*sin(H.Age*2+K):Tremor*3,5*Fear);
    R.Joint("armR",Search?67:40+29*Fear+Tremor,0,-22);
    R.Joint("elbowR",Search?6:54+20*Fear);
    R.Joint("armL",K==1?22:Search?32:42+Tremor,0,12+12*K);
    R.Joint("elbowL",K==2?105:28);
    if (K==2 && S>=N::After)
    {
        float Down=Blend((T-5)*.8);
        if (S==N::Trapped) Down=1;
        R.Joint("hips",0,0,0,FVector(0,0,-39*Down));
        R.Joint("thighL",58*Down);
        R.Joint("thighR",58*Down);
        R.Joint("shinL",-116*Down);
        R.Joint("shinR",-116*Down);
    }
}
