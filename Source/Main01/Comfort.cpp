#include "Horror.h"
#include "LineStory.h"
#include "Ritual.h"
#include "Broadcast.h"
#include "Friends.h"
#include "Components/AudioComponent.h"
#include "GameFramework/PlayerController.h"

namespace
{
using Phase=ERespite;
double Soft(double T) {return FMath::SmoothStep(0.,1.,T);}
FVector Path(const TArray<FVector>& Points,double Progress)
{
    double U=FMath::Clamp(Progress,0.,1.)*(Points.Num()-1);
    int I=FMath::Min(int(U),Points.Num()-2);
    return FMath::Lerp(Points[I],Points[I+1],U-I);
}
const FVector Corner(863,650,0);
const FVector Landing(738,540,0);
}
void FHorror::Talk(const TCHAR* Words,const TCHAR* Translation,float Duration)
{
    H.Ritual->Speak(Words,Translation,Duration);
}
void FHorror::Chapter(Phase To)
{
    if (!Q.Active.IsNone()) Finish(true);
    Q.Stage=To;Q.Time=0;
    Q.Nearby=0;
    Q.HintAt=Q.Clock+18;
    if (To==Phase::Chair)
    {
        if (D.bTest) UE_LOG(LogTemp,Display,TEXT("HUMAN slide starts mani=%s"),*Q.Mani.ToString());
        Q.Next=Q.Clock+36;
        Q.Interest=Landing;
        Q.ListenUntil=Q.Clock+7;
        Q.Tension=.08f;
        Sound("Skid",H.Base["HallChair"].GetLocation(),.66f,1);
    }
    if (D.bTest) UE_LOG(LogTemp,Display,TEXT("OSAI story=%d clock=%.2f room=%d water=%d"),int(To),Q.Clock,Room(),int(Q.GaveWater));
    H.Save();
}
bool FHorror::Interact(FName Key)
{
    if (auto* R=Find(Q.Active))
    {
        if (!R->CanInterrupt) return true;
        Finish(true);
    }
    if (H.Call && Q.Stage==Phase::Office) return H.Call->Use(Key);
    if (Q.Stage==Phase::Listen || Q.Stage==Phase::Calm || Q.Stage==Phase::Chair) return true;
    Freeze=3;
    if (Key=="Friend")
    {
        if (Q.Stage==Phase::Distress)
        {
            Q.SawChair=true;
            Chapter(Phase::Listen);
        }
        else if (Q.Stage==Phase::Water && Q.HasWater)
        {
            Q.GaveWater=true;
            Q.HasWater=false;
            Sound("Chink",Q.Selva,.24f,2);
            Chapter(Phase::Calm);
        }
        else if (H.Remaining<=0)
        {
            if (Q.Stage==Phase::Explore) Talk(TEXT("Selva   /   Naan inga irukken. Enna koopdaadha."),TEXT("I'm staying here. Don't make me go back."));
            else if (Q.Stage==Phase::Water) Talk(TEXT("Selva   /   Konjam kooda iru da."),TEXT("Stay a little longer."));
            else if (Q.Stage==Phase::Office) Talk(TEXT("Mani   /   Namma EB-ku pesalaam."),TEXT("Let's call the electricity office."));
        }
    }
    else if (Key=="Water")
    {
        Q.HasWater=true;
        Sound("Chink",Here(),.24f,2);
        H.Tell(TEXT("A steel cup of water."));
    }
    else if (Key=="Latch") {Sound("Snap",H.Props[Key]->GetActorLocation(),.32f);H.Tell(TEXT("Still no power."));}
    else if (Key=="Ash") H.Tell(TEXT("Charcoal. It still points to Ravi's corner."));
    else if (Key=="Leaf") H.Tell(TEXT("Empty tins. No candles."));
    else if (Key=="Copper") H.Tell(TEXT("The rim's dented."));
    else if (Key=="HallChair")
    {
        Q.SawChair=Q.Stage>=Phase::Distress;
        H.Tell(Q.SawChair?TEXT("That chair was beside the dining table."):TEXT("Deep scratches on the floor."));
    }
    else if (Key.ToString().StartsWith(TEXT("Pane")))
        Talk(TEXT("Mani   /   Grill-a asaikka mudiyala da."),TEXT("The bars won't budge."));
    else return false;
    H.Save();
    return true;
}
void FHorror::Story(float Dt)
{
    double T=Q.Time;
    auto At=[&](double Edge){return T-Dt<Edge && T>=Edge;};
    auto* Chair=H.Props["HallChair"];
    if (Q.Stage==Phase::Locks && T>7.8)
    {
        Chapter(Phase::Retreat);
        Talk(TEXT("Selva   /   Anga nikka mudiyala da..."),TEXT("I can't stand here looking at him..."));
        return;
    }
    if (Q.Stage==Phase::Retreat)
    {
        Q.Selva=Path({{56,319,0},{137,247,0},{302,223,0},{457,240,0},{660,245,0},{664,410,0},{768,538,0},Corner},(T-.8)/8.4);
        if (At(4)) Talk(TEXT("Mani   /   Jannal vazhiya paakalaama?"),TEXT("Could we get out through a window?"));
        if (T>=10) Chapter(Phase::Explore);
    }
    if (Q.Stage==Phase::Explore && Q.Time>=55)
    {
        Chapter(Phase::Chair);
        T=0;
    }
    if (Q.Stage>=Phase::Chair)
    {
        double U=Q.Stage==Phase::Chair?Soft(T/3.12):1;
        auto P=Path({H.Base["HallChair"].GetLocation(),{331,227,0},{510,242,0},{665,245,0},{667,413,0},Landing},U);
        P.Z+=8*sin(PI*U);
        Chair->SetActorEnableCollision(false);
        Chair->SetActorLocationAndRotation(P,FRotator(8*sin(U*PI),-85+U*132,7*sin(PI*U)));
        if (Q.Stage==Phase::Chair)
        {
            Voices[1]->SetWorldLocation(P);
            if (T>=3.12 && !Q.Screamed)
            {
                Q.Screamed=true;
                Sound("Fall",Landing,.69f,1);
                Sound("Cry",Corner+FVector(0,0,94),.75f,0);
                Talk(TEXT("Selva   /   Aiyayo! Mani!"),TEXT("Mani! Help!"),2.2f);
                H.Save();
            }
            if (At(5.5)) Talk(TEXT("Karthik   /   Selva! Enna aachu?"),TEXT("Selva! What happened?"),2.6f);
            if (T>8.3)
            {
                Chapter(Phase::Distress);
                Talk(TEXT("Mani   /   Kitchen-la irukkaan. Vaa da!"),TEXT("He's in the kitchen. Come on!"));
            }
        }
    }
    if (Q.Stage>=Phase::Explore)
    {
        H.Props["Friend"]->SetActorLocation(Corner+FVector(0,0,134));
        if (Q.Clock>PantAt && Q.Active.IsNone() && Q.Stage!=Phase::Chair && Q.Stage<Phase::Calm)
        {
            Sound("Pant",Corner+FVector(0,0,79),Q.Stage>=Phase::Distress?.47f:.27f,2);
            PantAt=Q.Clock+4.6;
        }
    }
    if (Q.Stage==Phase::Listen)
    {
        if (At(.1)) Talk(TEXT("Karthik   /   Dei, enna paaru. Naan dhaan."),TEXT("Hey, look at me. It's me."),2.9f);
        if (At(3.2)) Talk(TEXT("Selva   /   Andha naarkaali... thaana vandhuchu da."),TEXT("That chair... it came in by itself."),3.7f);
        if (At(7)) Talk(TEXT("Mani   /   Methuva moochu vidu. Thanni venuma?"),TEXT("Breathe slowly. Want some water?"));
        if (T>10.6) Chapter(Phase::Water);
    }
    if (Q.Stage==Phase::Water)
    {
        if (FVector::Dist2D(Here(),Corner)<164) Q.Nearby+=Dt;
        else Q.Nearby=0;
        if (Q.Nearby>13) Chapter(Phase::Calm);
    }
    if (Q.Stage==Phase::Calm)
    {
        if (At(.12))
        {
            if (Q.GaveWater) Talk(TEXT("Karthik   /   Indha, konjam kudi."),TEXT("Here. Just a sip."));
            else Talk(TEXT("Karthik   /   Naan un kooda dhaan irukken."),TEXT("I'll stay right here."));
        }
        if (At(3.8)) Talk(TEXT("Selva   /   Enna thaniya vidaadheenga da."),TEXT("Please don't leave me alone."));
        if (At(7.6)) Talk(TEXT("Mani   /   Engayum pola. Namma moonu perum inge dhaan."),TEXT("We're staying. All three of us."));
        if (T>=11.4) Chapter(Phase::Office);
    }
    if (!H.Call && Q.Stage==Phase::Office && At(.1))
        Talk(TEXT("Mani   /   EB office-ku phone pannalaam. Vera vazhi theriyala."),TEXT("Let's call the electricity office. I don't know what else to do."),6);
    if (Q.Clock>Q.HintAt && H.Remaining<=0 && Q.Active.IsNone())
    {
        if (Q.Stage==Phase::Distress)
            Talk(TEXT("Mani   /   Inga vaa, Selva kitta pesu."),TEXT("Come talk to Selva, by the kitchen window."));
        else if (Q.Stage==Phase::Water)
            Talk(TEXT("Mani   /   Tumbler anga irukku. Illa, avan kooda iru."),TEXT("There's water on the counter. Or just sit with him."));
        else if (Q.Stage==Phase::Explore)
        {
            if (!F.ReadPhoto && F.Marks && Q.Hints==0)
                Talk(TEXT("Mani   /   Namma photo-la Raviya paaru."),TEXT("Look at Ravi in our photo. Beside the table."));
            else if (!F.ReadPaper && F.Warning)
                Talk(TEXT("Mani   /   Paper-la enna ezhuthirukku paaru."),TEXT("Look at the headline on the table."));
            else Talk(TEXT("Selva   /   Innum satham kekkudhu da."),TEXT("I can still hear it."));
            ++Q.Hints;
        }
        Q.HintAt=Q.Clock+26;
    }
}
void FHorror::Follow(float Dt)
{
    if (Q.Stage==Phase::Locks) return;
    // Route around the two jambs before correcting personal space.
    FVector Target=Here();
    // Keep the line between the player and the apparition clear. He can turn in place.
    if (Q.Active=="Bars" || Q.Active=="Approach") {Walk=0;return;}
    // Do not run ahead of the sliding chair or anticipate the kitchen impact.
    if (Q.Stage==Phase::Chair && (!Q.Screamed || (H.CastTeam->Human && Q.Time<3.48)))
    {
        Walk=0;
        if (D.bTest && Q.Time-Dt<3.12 && Q.Time>=3.12)
            UE_LOG(LogTemp,Display,TEXT("HUMAN chair strike time=%.3f screamed=%d walk=%.1f mani=%s"),Q.Time,int(Q.Screamed),Walk,*Q.Mani.ToString());
        return;
    }
    bool Later=H.Call && Q.Stage==Phase::Office;
    // Exploration can take Karthik into the kitchen before the impact.
    // Stop beside the clear doorway so this cannot start the rescue early.
    bool WaitAtDoor=H.CastTeam->Human && Q.Stage==Phase::Explore && Target.Y>366;
    bool BesideSelva=(!Later && Q.Stage>=Phase::Chair) ||
        (!H.CastTeam->Human && Q.Stage==Phase::Explore && FVector::Dist2D(Target,Corner)<230);
    if (Later) Target=H.Call->Lead();
    else if (WaitAtDoor) Target={754,383,0};
    else if (BesideSelva) Target={757,646,0};
    else if (Q.Clock<Q.ListenUntil) Target=Q.Interest;
    else if (Q.Stage==Phase::Explore && Q.Time<16 && (!F.ReadPhoto || !F.ReadPaper)) Target={187,318,0};
    Target.Z=0;
    Target.X=FMath::Clamp(Target.X,86.,900.);
    Target.Y=FMath::Clamp(Target.Y,92.,BesideSelva?646.:615.);
    if (Target.X<540) Target.Y=FMath::Min(Target.Y,309.);
    auto& P=Q.Mani;
    FVector Goal=Target;
    bool Across=(Target.Y>332)!=(P.Y>332);
    bool HallCross=(Target.X>537)!=(P.X>537);
    if (Across)
    {
        if (P.Y>332) Goal={665,P.Y>445?409.:249.,0};
        else if (P.X<520) Goal={P.X<421?451.:660.,243,0};
        else if (FMath::Abs(P.X-665)>16) Goal={665,248,0};
        else Goal={665,412,0};
    }
    else if (HallCross) Goal={Target.X>537?619.:450.,244,0};
    if (H.CastTeam->Human && BesideSelva && !Across && P.Y<602)
    {
        // Keep left of the chair at (738,540) and pass behind the seated friend.
        if (P.Y<474) Goal={648,497,0};
        else Goal={661,622,0};
    }
    FVector V=Goal-P;
    bool FollowPlayer=Later?(Goal==Target && H.Call->Follows()):(!WaitAtDoor && !BesideSelva && Q.Clock>=Q.ListenUntil && Goal==Target);
    double Stop=FollowPlayer?118.:Goal==Target && !BesideSelva?12.:3.;
    double Speed=Q.Stage==Phase::Chair?171:121;
    double Distance=FMath::Clamp(V.Size()-Stop,0.,Dt*Speed);
    if (H.CastTeam->Human)
    {
        // Brake before the destination. A crossing friend waits at the jamb.
        double Gap=FMath::Max(0.,V.Size()-Stop);
        Speed=FMath::Min(Speed,FMath::Sqrt(2.*475.*Gap));
        double Limit=Walk*171.+Dt*540.;
        Distance=FMath::Min(Distance,Dt*FMath::Min(Speed,Limit));
        FVector Away=P-Here();
        Away.Z=0;
        double Closing=-FVector::DotProduct(V.GetSafeNormal(),Away.GetSafeNormal());
        if (Closing>.01 && !BesideSelva && (Across || HallCross || FollowPlayer || WaitAtDoor))
            Distance=FMath::Min(Distance,FMath::Max(0.,Away.Size()-76.)/Closing);
        Speed=171;
    }
    P+=V.GetSafeNormal()*Distance;
    Walk=Dt>0 && Distance>.0001?Distance/(Speed*Dt):0;
    Turn=V.Rotation().Yaw;
    if (P.ContainsNaN() || P.X<0 || P.X>1010) P={451,244,0};
}
FVector FHorror::ActorPose(int K,float& Pace,float& Facing) const
{
    FVector P=K==0?Q.Mani:Q.Selva;
    FVector Goal=Q.Clock<Q.ListenUntil?Q.Interest:Here();
    if (K==0)
    {
        Pace=Walk;
        if (Q.Stage==Phase::Chair && !Q.Screamed) Goal=H.Props["HallChair"]->GetActorLocation();
        else if (Q.Stage>=Phase::Chair) Goal=Corner;
        Facing=Walk>.1?Turn:(Goal-P).Rotation().Yaw;
    }
    else
    {
        Pace=Q.Stage==Phase::Retreat?Soft((Q.Time-.7)*2)*Soft((9.5-Q.Time)*2):0;
        if (Q.Stage==Phase::Retreat) Goal=Q.Time<5.6?FVector(665,244,0):Corner;
        else if (Q.Stage==Phase::Listen && Q.Time>6) Goal=Q.Mani;
        else if (Q.Stage==Phase::Chair) Goal=Landing;
        Facing=(Goal-P).Rotation().Yaw;
    }
    if (H.Call && Q.Stage==Phase::Office) H.Call->Face(K,Facing);
    return P;
}
void FHorror::Gesture(int K,FFriendRig& R) const
{
    double T=Q.Time;
    if (H.Call && Q.Stage==Phase::Office && H.Call->Pose(K,R)) return;
    if (K==2)
    {
        float Down=Q.Stage==Phase::Retreat?1-Soft(T/.85)+Soft((T-8.9)/1.1):1;
        float Shiver=(Q.Stage>=Phase::Calm?.19f:Q.Stage==Phase::Distress?1.9f:.88f)*sin(Q.Clock*28);
        R.Joint("hips",0,0,0,FVector(0,0,-43*Down));
        R.Joint("chest",-18*Down+Shiver,0,4);
        R.Joint("head",-8+Shiver,Q.Stage==Phase::Retreat?-72*Soft(T-2)*Soft(5-T):Shiver*3,4);
        if (Down>.01)
        {
            R.Joint("thighL",63*Down);R.Joint("thighR",63*Down);
            R.Joint("shinL",-121*Down);R.Joint("shinR",-121*Down);
        }
        if (R.Bones.Contains("browL"))
        {
            float Look=sin(Q.Clock*1.6)*Soft(2*sin(Q.Clock*.8))*(Q.Stage>=Phase::Calm?6:19);
            R.Joint("browL",0,0,14,{0,0,.58});
            R.Joint("browR",0,0,-14,{0,0,.54});
            R.Joint("head",-8+Shiver+Down*5,Q.Stage==Phase::Retreat?-72*Soft(T-2)*Soft(5-T):Look+Shiver*3,6+Shiver);
            R.Joint("chest",-18*Down+Shiver+2*sin(Q.Clock*4.7),Look*.28,4);
            R.Joint("wristL",Q.Stage>=Phase::Calm?0:24,0,-33);
            R.Joint("footL",58*Down); R.Joint("footR",58*Down);
        }
        R.Joint("armR",39+Down*22,0,-12);
        R.Joint("armL",38+Down*24,0,14);
        R.Joint("elbowR",Q.Stage>=Phase::Calm?29:83+Shiver);
        R.Joint("elbowL",Q.Stage>=Phase::Calm?36:92);
    }
    else
    {
        float Lean=Q.Stage>=Phase::Listen?1:0;
        R.Joint("chest",-16*Lean+sin(Q.Clock*3),0,3);
        R.Joint("head",-21*Lean+sin(Q.Clock*3),Q.Clock<Q.ListenUntil?14:0);
        if (R.Bones.Contains("browL"))
        {
            float Listen=Q.Stage==Phase::Chair && !Q.Screamed?Soft(T*3):0;
            R.Joint("head",-21*Lean+sin(Q.Clock*3)-9*Listen,Q.Clock<Q.ListenUntil?14:6*Listen,-8*Listen);
            R.Joint("browR",0,0,0,{0,0,.66*Listen});
            R.Joint("wristR",15*Lean,-14*Lean,23*Lean);
        }
        R.Joint("armR",30+24*Lean,0,-13);
        R.Joint("elbowR",27+12*sin(Q.Clock*2));
    }
}
