#include "Ritual.h"
#include "Broadcast.h"
#include "Components/AudioComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInterface.h"
#include "Sound/SoundWave.h"

void FRitual::Start()
{
    // The old bedside approach is narrower than the player's capsule.
    // Leave first aid on the quilt at the foot of the bed, away from Arun.
    H.Props["Box"]->SetActorLocation(FVector(824,-32,63));
    auto Light=[&](float Radius,FLinearColor Hue,bool Shadow)
    {
        auto* L=NewObject<UPointLightComponent>(&D);
        L->SetIntensity(0);
        L->SetAttenuationRadius(Radius);
        L->SetLightColor(Hue);
        L->SetCastShadows(Shadow);
        L->RegisterComponent();
        return L;
    };
    Fire=Light(345,{1,.23f,.04f},false);
    Pilot=Light(D.Signal?176:204,{1,.46f,.125f},true);
    Pilot->SetSourceRadius(1.5f);
    Glow=Light(D.Signal?428:510,{.26f,.56f,1},false);
    Glow->SetWorldLocation(FVector(431,105,127));
    Carrier=NewObject<UAudioComponent>(&D);
    Carrier->bAutoActivate=false;
    Carrier->bOverrideAttenuation=true;
    Carrier->AttenuationOverrides.FalloffDistance=615;
    Carrier->AttenuationOverrides.AttenuationShapeExtents=FVector(65,0,0);
    Carrier->RegisterComponent();
    Carrier->SetWorldLocation(FVector(460,92,110));
    D.Sounds["Carrier"]->bLooping=true;
    Carrier->SetSound(D.Sounds["Carrier"]);
    Carrier->SetVolumeMultiplier(F.TV?.08f*D.Settings->Gain(true):0);
    Carrier->Play();
    TArray<AActor*> Candidates;
    for (TActorIterator<AActor> It(D.GetWorld());It;++It)
    {
        AActor* A=*It;
        if (A==&D || A==H.Props["TV"]) continue;
        if (auto* L=A->FindComponentByClass<ULightComponent>())
        {
            Lamps.Add(L);
            if (D.Signal)
            {
                L->SetIntensity(L->Intensity*.82f);
                L->SetSpecularScale(.48f);
            }
        }
        if (A->ActorHasTag("Emitter")) Emitters.Add(A);
        // Leave a walkable gap along the bed to the dressing box.
        if (A->ActorHasTag("Movable") && A->GetActorLocation().Equals(FVector(813,99,0),1))
            A->SetActorLocation(FVector(578,65,0));
        if (!A->ActorHasTag("Movable") || A->ActorHasTag("Critical") || A->ActorHasTag("ProtectPath")) continue;
        FVector P=A->GetActorLocation();
        if (P.X<24 || P.X>528 || P.Y<20 || P.Y>472) continue;
        if (A->ActorHasTag("Throwable") || A->ActorHasTag("Falling") || A==H.Props["China"] ||
            (A->ActorHasTag("Floatable") && A->ActorHasTag("EveningProp")) ||
            (P.X>300 && P.Y>330 && !A->ActorHasTag("Floatable") && !A->ActorHasTag("EveningProp")))
            Candidates.Add(A);
    }
    Candidates.Sort([](const AActor& A,const AActor& B){return A.GetName()<B.GetName();});
    FRandomStream R(F.Seed);
    for (auto* A:Candidates)
    {
        if (Flight.Num()>=12) break;
        auto* C=A->FindComponentByClass<UStaticMeshComponent>();
        if (!C || !C->GetStaticMesh()) continue;
        bool Chair=C->GetStaticMesh()->GetName()==TEXT("SM_Chair");
        bool Frame=A->ActorHasTag("Falling");
        bool Ceramic=A==H.Props["China"];
        if (!Chair && !Frame && !Ceramic && !A->ActorHasTag("Throwable") && R.FRand()<.35) continue;
        FVector P=A->GetActorLocation();
        FVector End=Chair?P+FVector(45,-38,0):Frame?FVector(470,350,6):FVector(R.FRandRange(87,384),R.FRandRange(46,304),2);
        Flight.Add({A,A->GetActorTransform(),End,.17f*Flight.Num(),Chair,Ceramic,Frame});
    }
    UE_LOG(LogTemp,Display,TEXT("IRAVU flights=%d lamps=%d emitters=%d"),Flight.Num(),Lamps.Num(),Emitters.Num());
}

void FRitual::Disturb(double Time,double Previous)
{
    for (const auto& Item:Flight)
    {
        const double T=Time-Item.Delay;
        if (T<0) continue;
        AActor* A=Item.Actor;
        A->SetActorEnableCollision(false);
        double U=FMath::SmoothStep(.5,2.4,T);
        double V=FMath::Clamp((T-2.4)/1.65,0.,1.);
        double Lift=Item.Chair||Item.Frame?0:119;
        FVector P=FMath::Lerp(Item.Start.GetLocation(),Item.End,V);
        P.Z+=Lift*(U-V)+Lift*V*(1-V)*1.8;
        // Drift into the circle before the throw, then settle on the floor.
        if (Lift>0)
        {
            double Float=U*(1-V);
            P.X+=(300+52*sin(Item.Delay*9)-Item.Start.GetLocation().X)*Float;
            P.Y+=(167+62*cos(Item.Delay*6)-Item.Start.GetLocation().Y)*Float;
            P.Z+=(132+22*sin(Item.Delay*5)-Lift-Item.Start.GetLocation().Z)*Float;
            P.Z-=Lift*V*(1-V)*.7;
        }
        P.X+=FMath::Sin(37*T)*2.3*(1-U);
        if (Item.Chair) P=FMath::Lerp(Item.Start.GetLocation(),Item.End,U);
        FRotator R=Item.Start.Rotator();
        R.Yaw+=Item.Chair?U*43:V*360;
        R.Pitch+=Item.Frame?90*V:Item.Chair?0:360*V+14*U*(1-V);
        A->SetActorLocationAndRotation(P,R);
        if (Item.Chair && Previous<Item.Delay+.5 && T>=.5) D.Sound("Scrape",A,.52f);
        if (Item.Ceramic)
        {
            A->SetActorHiddenInGame(V>=1);
            H.Props["Shards"]->SetActorLocation(Item.End);
            H.Props["Shards"]->SetActorHiddenInGame(V<1);
        }
        if (Previous<Item.Delay+3.95 && V>=1)
            D.Sound(Item.Ceramic?"Smash":Item.Chair||Item.Frame?"Fall":"Chink",A,Item.Ceramic?.92f:.44f);
    }
}

FVector FRitual::Board() const {return FVector(278,156,2);}
void FRitual::Present()
{
    using N=ENight;
    const N S=F.Night;
    const double T=F.Elapsed;
    auto& Props=H.Props;
    auto Put=[&](FName K,bool Visible,FVector P,FRotator Rotation=FRotator::ZeroRotator,double Scale=1)
    {
        auto* A=Props[K];
        A->SetActorHiddenInGame(!Visible);
        if (Visible) A->SetActorTransform(FTransform(Rotation,P,FVector(Scale)));
    };
    for (int i=0;i<4;++i)
    {
        FName K(*FString::Printf(TEXT("Meal%d"),i));
        auto P=H.Base[K].GetLocation();
        double Move=S==N::Dinner?FMath::SmoothStep(33.+i*.32,35.+i*.32,T):1.;
        Put(K,true,FMath::Lerp(P,FVector(387,191,3+i*4),Move)+FVector(0,0,22*sin(Move*PI)));
    }
    bool Burn=S==N::Fire && T<2.4;
    bool Ash=S>N::Fire || (S==N::Fire && !Burn);
    double Angle=-39;
    if (S==N::Retreat) Angle+=T*T*29;
    if (S==N::Storm) Angle+=464+232*T+T*T*19;
    if (S==N::Fire) Angle+=3019+FMath::Min(T,2.4)*498;
    FVector Center=Board();
    if (S==N::Dinner) Center+=FVector(45,43,28)*(1-FMath::SmoothStep(35.,37.,T));
    FRotator Spin(0,Angle,0);
    Put("Spirit",!Ash && (S>N::Dinner || T>=35),Center,Spin);
    double Slide=S==N::Questions?FMath::SmoothStep(7.,9.7,T):S>N::Questions?1.:0.;
    Put("Pointer",!Ash && (S>N::Dinner || T>=36),Center+Spin.RotateVector({12*Slide,22*Slide,2.3}),Spin);
    // Cache selection in the save before Ravi leaves his corner.
    if (Ash && F.ArrowYaw>360)
    {
        float Sit=0,Pace=0,Yaw=0;
        F.ArrowYaw=(Position(1,Sit,Pace,Yaw)-Board()).Rotation().Yaw;
    }
    Put("Ash",Ash,Board(),FRotator(0,F.ArrowYaw,0));
    if (S==N::Storm || (S>N::Storm && !Settled))
    {
        Disturb(S==N::Storm?T:8,S==N::Storm?Last:8);
        Settled=S>N::Storm;
    }
    if (Burn || PreviousBurn!=int(Burn))
    {
        PreviousBurn=int(Burn);
        Fire->SetWorldLocation(Board()+FVector(0,0,48));
        Fire->SetIntensity(Burn?6900+(D.Settings->Reduced?0:800*sin(T*17)):0);
        for (int i=0;i<14;++i)
        {
            double U=FMath::Frac(T*1.7+i*.319);
            Put(FName(*FString::Printf(TEXT("Spark%d"),i)),Burn,Board()+FVector(sin(i*5.)*19,cos(i*7.)*23,2+U*23),
                FRotator(11*sin(i+T*7),0,7*cos(i+T*9)),(1-U)*11+.4);
        }
    }
    bool Final=F.Final.Beat!=EFinalBeat::Recovery;
    bool Dark=Final || F.Wake.Beat==EWake::Black;
    D.Outage=Dark || (S>=N::Dark && F.WireStory.Beat!=ELineBeat::Power);
    bool Fault=S==N::Storm && !D.Settings->Reduced && ((T>1.6 && T<1.85)||(T>4 && T<4.15)||(T>5.8 && T<6.23));
    if (Fault!=Glitch)
    {
        Glitch=Fault;
        Props["TV"]->FindComponentByClass<UStaticMeshComponent>()->SetMaterial(3,D.Feeds[Fault?0:1]);
    }
    double U=F.Wake.Time;
    bool Interrupted=F.Wake.Beat==EWake::Struggle && !D.Settings->Reduced &&
        ((U>.32 && U<.82) || (U>1.64 && U<2.33) || (U>3.29 && U<3.76));
    bool Off=D.Outage || Fault || Interrupted;
    if (PreviousLight!=int(Off))
    {
        PreviousLight=Off;
        for (auto* L:Lamps) L->SetVisibility(!Off);
        for (auto* A:Emitters) A->SetActorHiddenInGame(Off);
    }
    Glow->SetIntensity(Dark || !D.Outage?0:S==N::Drag && T>1.9 && T<2.35?710:(D.Signal?2800:3200));
    Carrier->SetVolumeMultiplier(Final?0:D.RoomGain*(D.Outage?.17f:.08f)*D.Settings->Gain(true));
    FVector Eye; FRotator Look;
    H.PC->GetPlayerViewPoint(Eye,Look);
    double Scale=FMath::Tan(FMath::DegreesToRadians(D.Settings->Fov*.5));
    FVector Grip=Eye+Look.RotateVector(FVector(35,11*Scale,(-10-Flick*6+.19*sin(H.Age*3))*Scale));
    FVector Tip=Grip+Look.RotateVector(FVector(0,-.7,4.55)*Scale);
    bool Lit=F.Lit && Flick<.19;
    bool Pocket=F.WireStory.Beat==ELineBeat::Payment || F.WireStory.Beat==ELineBeat::Pocket;
    Put("Lighter",!Pocket && F.Lighter && (F.WireStory.Beat!=ELineBeat::Power || (Final && F.Final.Beat<EFinalBeat::Extinguished)),Grip,Look,Scale);
    double Wind=F.Final.Beat==EFinalBeat::Encounter?FMath::SmoothStep(2.72,3.23,F.Final.Time):0;
    Tip+=Look.RotateVector({-2*Wind,Wind*2,0});
    // Ignition, on/off and the final breath remain exclusively story-owned.
    const double Flicker=D.Settings->Reduced?0:.49*sin(H.Age*8.2)+.32*sin(H.Age*13.1)+.19*sin(H.Age*21.7);
    Put("Flame",!Pocket && Lit,Tip,Look+FRotator(Flicker*8+Wind*67,0,Flicker*6),Scale*(.68+.14*Flicker)*(1-.76*Wind));
    if (D.Signal && Lit && !Pocket)
        Props["Flame"]->SetActorScale3D(FVector(.51,.48,.83+.19*Flicker)*Scale*(1-.76*Wind));
    // Keep the check lit by the lighter held low, with its flame out of frame.
    // The held rosette is 39 cm from the eye. Keep the source on its visible
    // side as it comes into the hand and ease it back as the inset is seated.
    const auto& Wire=F.WireStory;
    const double NearPart=!D.Signal?0.:Wire.Beat==ELineBeat::Drawer?FMath::SmoothStep(.55,1.25,Wire.Time):
        Wire.Beat==ELineBeat::Fit?1.-FMath::SmoothStep(.25,1.60,Wire.Time):0.;
    Pilot->SetWorldLocation(Pocket?Eye+Look.RotateVector(FVector(16,21,-16)):
        Tip+Look.RotateVector(FVector(13-26*NearPart,Flicker*.9,Flicker*1.3)));
    Pilot->SetIntensity(Lit?((D.Signal?2190:2400)+215*Flicker)*(1-.84*Wind):0);
    Put("Pool",S>=N::After || (S==N::Drag && T>2.15),FVector(446,241,1),FRotator::ZeroRotator,
        S==N::Drag?FMath::SmoothStep(2.15,3.4,T):1.);
    if (F.Warning) Props["News"]->FindComponentByClass<UStaticMeshComponent>()->SetMaterial(1,D.Feeds[7]);
    for (int i=0;i<5;++i)
    {
        FName K(*FString::Printf(TEXT("Face%d"),i));
        // Frame faces -X. Screen left is positive world X on this wall.
        auto Offset=H.Base[FName(*FString::Printf(TEXT("Face%d"),4-i))].GetRelativeTransform(H.Base["Portrait"]);
        Props[K]->SetActorTransform(Offset*Props["Portrait"]->GetActorTransform());
        Props[K]->SetActorHiddenInGame(!(F.Marks & (1<<i)));
    }
}
