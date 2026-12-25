#include "Friends.h"
#include "Misc/PackageName.h"
#include "Awakening.h"
#include "LineStory.h"
#include "Home.h"
#include "Ritual.h"
#include "Broadcast.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/PoseableMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "CollisionShape.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"

namespace
{
const FName CastNames[]={"Meena","Ravi","Selva","Arun","Karthik","Hands"};
float Ease(float t){ return FMath::SmoothStep(0.f,1.f,t); }
}

// Bone deltas are authored in centimetres in the standing character's frame.
// Propagate a parent's delta about its bind pivot, preserving FBX pre-rotations.
void FFriendRig::Joint(FName Key,float Pitch,float Yaw,float Roll,FVector Offset,FVector Scale)
{
    const int* Id=Bones.Find(Key);
    if (!Id) return;
    Pose[*Id]=FTransform(FRotator(Pitch,Yaw,Roll),Offset,Scale);
}
void FFriendRig::Commit()
{
    for (int i=0;i<Bind.Num();++i)
    {
        int P=Parents[i];
        auto& J=Pose[i];
        FQuat Q=P<0?FQuat::Identity:Pose[P].GetRotation();
        FVector O=P<0?FVector::ZeroVector:Pose[P].GetLocation();
        FVector Pivot=P<0?FVector::ZeroVector:Bind[P].GetLocation();
        J.SetLocation(O+Q.RotateVector(Bind[i].GetLocation()-Pivot+J.GetLocation()));
        J.SetRotation(Q*J.GetRotation());
        FTransform Final(J.GetRotation()*Bind[i].GetRotation(),J.GetLocation(),J.GetScale3D()*Bind[i].GetScale3D());
        Body->SetBoneTransformByName(Body->GetBoneName(i),Final,EBoneSpaces::ComponentSpace);
    }
}
void FFriends::Start()
{
    auto* D=Home.D;
    auto* World=D->GetWorld();
    Human=D->Signal && FPackageName::DoesPackageExist(TEXT("/Game/Signal4A/Human/Mani"));
#if !UE_BUILD_SHIPPING
    Review=Human && D->bTest && (D->RunMode=="People" || D->RunMode=="PeopleCosts");
#endif
    Studio=D->ActorHasTag("Studio") || Review;
    Bare=D->bTest && D->RunMode=="Bare";
    for (TActorIterator<AActor> It(World);It;++It)
    {
        if (!It->ActorHasTag("RigSource")) continue;
        auto* Src=It->FindComponentByClass<USkeletalMeshComponent>();
        auto* Mesh=Src?Src->GetSkeletalMeshAsset():nullptr;
        if (!Mesh || !Mesh->GetSkeleton()) continue;
        for (int k=0;k<6;++k) if (It->ActorHasTag(k==0 && D->ActorHasTag("Ritual")?FName("Mani"):CastNames[k]))
        {
            if (Human)
            {
                FString N=k?CastNames[k].ToString():TEXT("Mani");
                Mesh=LoadObject<USkeletalMesh>(nullptr,*FString::Printf(TEXT("/Game/Signal4A/Human/%s.%s"),*N,*N));
                if (!ensure(Mesh && Mesh->GetSkeleton())) return;
            }
            auto& R=People[k];
            const auto& Ref=Mesh->GetRefSkeleton();
            for (int i=0;i<Ref.GetNum();++i)
            {
                int Parent=Ref.GetParentIndex(i);
                R.Parents.Add(Parent);
                R.Bones.Add(Ref.GetBoneName(i),i);
                R.Bind.Add(Parent<0?Ref.GetRefBonePose()[i]:Ref.GetRefBonePose()[i]*R.Bind[Parent]);
                R.Pose.Add(FTransform::Identity);
            }
            if (!R.Bones.Contains(k==5?FName("wrap"):FName("eyes")) || Ref.GetNum()<(k==5?4:20)) continue;
            auto* M=NewObject<UPoseableMeshComponent>(D);
            M->SetSkinnedAssetAndUpdate(Mesh);
            M->SetMaterial(0,Src->GetMaterial(0));
            M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            M->SetCastShadow(k!=5);
            M->SetBoundsScale(2.5f);
            M->RegisterComponent();
            M->SetVisibility(!Bare && (k!=4 || Studio) && (k!=5 || !Studio));
            R.Body=M;
            UE_LOG(LogTemp,Display,TEXT("CAST rig=%s bones=%d point=%s bytes=%llu"),*Mesh->GetName(),Ref.GetNum(),
                *R.Bind[R.Bones[k==5?FName("wrap"):FName("eyes")]].GetLocation().ToString(),
                (uint64)Mesh->GetResourceSizeBytes(EResourceSizeMode::EstimatedTotal));
        }
    }
    for (auto& R:People) if (!R.Body)
    {
        UE_LOG(LogTemp,Error,TEXT("CAST incomplete skeleton set"));
        return;
    }
    for (FName N:{FName("Meena"),FName("Arun"),FName("Selva"),FName("Ravi"),FName("Sleep"),FName("Hand"),
        FName("MeenaSeat"),FName("RaviSeat"),FName("SelvaSeat")})
        Home.Props[N]->FindComponentByClass<UStaticMeshComponent>()->SetVisibility(false);
    for (int i=0;i<2;++i)
    {
        auto* Src=Home.Props[i?"Stack":"Wire"]->FindComponentByClass<UStaticMeshComponent>();
        auto* C=NewObject<UStaticMeshComponent>(D);
        C->SetStaticMesh(Src->GetStaticMesh());
        for (int j=0;j<Src->GetNumMaterials();++j) C->SetMaterial(j,Src->GetMaterial(j));
        C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        C->SetCastShadow(false);
        C->SetVisibility(false);
        C->RegisterComponent();
        Carry[i]=C;
    }
    Valid=true;
    if (Studio)
    {
        Camera=World->SpawnActor<ACameraActor>();
        auto* Eye=Camera->GetCameraComponent();
        Eye->PostProcessSettings=CastChecked<AApartmentVisitor>(Home.PC->GetPawn())->Eye->PostProcessSettings;
        Eye->SetFieldOfView(53);
        Camera->SetActorLocationAndRotation(FVector(566,0,2589),FRotator(0,180,0));
        Home.PC->SetViewTarget(Camera);
        // Rehearsal cyclorama. Keep the apartment below the camera frustum.
        auto* Cube=LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Cube.Cube"));
        for (int i=0;i<2;++i)
        {
            auto* Panel=NewObject<UStaticMeshComponent>(D);
            Panel->SetStaticMesh(Cube);
            Panel->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Panel->SetWorldLocation(i?FVector(-182,0,2680):FVector(0,0,2495));
            Panel->SetWorldScale3D(i?FVector(.1,14,6):FVector(7,14,.1));
            Panel->RegisterComponent();
        }
        for (int i=0;i<2;++i)
        {
            auto* Light=NewObject<UPointLightComponent>(D);
            Light->SetCastShadows(false);
            Light->SetWorldLocation(FVector(i?-126:234,i?70:-30,2725));
            Light->SetLightColor(i?FLinearColor(.28f,.53f,1):FLinearColor(1,.78f,.6f));
            Light->SetAttenuationRadius(850);
            Light->SetIntensity(i?30000:D->RunMode=="Lab"?4500:55000);
            Light->RegisterComponent();
            if (!i) KeyLight=Light;
        }
    }
}
// Silent cues for a later audio pass. The development trace never plays audio.
void FFriends::Mark(int Index,FName Event) const
{
#if !UE_BUILD_SHIPPING
    if (Human && Home.D->bTest && Home.D->RunMode=="Walk")
        UE_LOG(LogTemp,Display,TEXT("HUMAN cue=%s role=%d time=%.3f"),*Event.ToString(),Index,Home.Age);
#endif
}
void FFriends::Act(FName What)
{
    Mark(5,"PropContact");
    Verb=What;
    ActionTime=Home.Age;
    if (What=="TV" || What=="Door" || What=="Prep") SoundAt=Home.Age;
}
void FFriends::Hands()
{
    auto& F=*Home.Facts;
    auto& R=People[5];
    float t=Home.Age-ActionTime;
    bool plate=F.Plates && !F.Served,wire=F.Cable && !F.Delivered && !plate;
    bool inspect=Verb=="Inspect" && t<2,wrap=Verb=="Wrap" && t<1.35;
    bool grasp=Verb=="Prep" || Verb=="Veg" || Verb=="Box" || Verb=="Wire" || Verb=="Stack" || Verb=="Mat" || Verb=="Door";
    float reach=grasp && t<.85?FMath::Sin(t*3.69f):0;
    bool chop=Verb=="Prep" && t<1;
    FVector E;FRotator Look;
    Home.PC->GetPlayerViewPoint(E,Look);
    const float S=FMath::Tan(FMath::DegreesToRadians(Home.D->Settings->Fov*.5f));
    float lift=inspect||wrap?6:plate||wire?3:0;
    if (Home.Ritual && F.Lighter) lift=5-Home.Ritual->Flick*6;
    if (F.Final.Beat==EFinalBeat::Recovery && Home.Wake && F.WireStory.Beat==ELineBeat::Power)
    {
        float Brace=F.Wake.Beat==EWake::Attack?Ease(F.Wake.Time*2):
            F.Wake.Beat==EWake::Struggle?1-Ease(F.Wake.Time):0;
        lift=5-8*Ease(F.WireStory.Time)+Brace*8;
    }
    if (Home.Ritual && F.Night==ENight::Questions)
    {
        float contact=Ease(F.Elapsed*1.6)*Ease(5-F.Elapsed);
        reach+=contact*5;
        lift+=contact*4;
    }
    float depth=31+reach*4;
    auto Put=[&](USceneComponent* C,FVector Position,float Scale)
    {
        C->SetWorldTransform(FTransform(Look,E+Look.RotateVector(Position),FVector(Scale*S)));
    };
    Put(R.Body,FVector(depth,0,(-18+lift+reach*2+.24*FMath::Sin(Home.Age*2))*S),.73f);
    for (auto& P:R.Pose) P=FTransform::Identity;
    R.Joint("Right",chop?17+17*FMath::Sin(t*15):inspect?21:12,-25,inspect?-18:0,
        FVector(0,wrap?-6:inspect?-3:1,chop&&t>.54?3:0));
    R.Joint("Left",13,23,wrap?52:0,FVector(0,wrap?11*FMath::Sin(t*2.32):-2,wrap?3:0));
    if (F.Lighter && Home.Ritual) R.Joint("Right",8,-12,-41+Home.Ritual->Flick*85,FVector(0,3,0));
    if (Home.Ritual && F.Night==ENight::Questions)
    {
        double Weight=Ease(F.Elapsed*1.6)*Ease(5-F.Elapsed);
        FVector Local=R.Body->GetComponentTransform().InverseTransformPosition(Home.Ritual->Board()+FVector(-4,3,5));
        FVector Goal=Local-R.Bind[R.Bones["Right"]].GetLocation()-FVector(12,-3,0);
        R.Joint("Right",12*(1-Weight),-25*(1-Weight),0,Goal*Weight);
    }
    float grip=F.Lighter?1.f:wire||plate?.68f:grasp?.75f*Ease(reach):.17f;
    R.Joint("curlRight",-48*grip);
    R.Joint("curlLeft",wrap?-29:plate?-21:-8);
    if (Home.Call) Home.Call->Hands(R);
    R.Joint("wrap",0,0,0,FVector::ZeroVector,FVector(F.Prep==EPrep::Wrapped?.999:.001));
    R.Commit();
    Carry[0]->SetVisibility(wire);
    Carry[1]->SetVisibility(plate);
    if (wire || plate) Put(Carry[plate?1:0],FVector(depth+4,wire?3:0,-14*S),plate?.57:.65);
}

void FFriends::Perform(int k,float Dt)
{
    auto& R=People[k];
    auto& F=*Home.Facts;
    const double WakeStart=FPlatformTime::Seconds();
    if (Home.Wake && Home.Wake->Perform(k,R))
    {
        ++Poses;
        AnimUs+=(FPlatformTime::Seconds()-WakeStart)*1.e6;
        return;
    }
    auto Previous=R.Action;
    const float t=Home.Age;
    const bool Lab=Studio && Home.D->bTest && Home.D->RunMode=="Lab";
    const float d=F.DinnerTime, s=F.SleepTime;
    const float phase=t*(1.8f+.12f*k)+k*2.1f;
    const float breath=FMath::Sin(phase);
    const bool speaking=Speaker==CastNames[k] && Home.Remaining>0 && t-Spoken<3.3f;
    const bool listening=Home.Remaining>0 && !Speaker.IsNone() && !speaking;
    float lay=0,sit=0,yaw=0,pace=0;
    FVector place;
    const double start=FPlatformTime::Seconds();
    if (Studio)
    {
        place=FVector(0,(k-2)*98,2500);
        if (Lab)
        {
            place.Y=(k-1.5)*98;
            if (k==3) place.Z+=46*Ease((t-3)/2)*Ease((11-t)/2);
            if (k==0) place.X-=58*Ease(t-1);
        }
        R.Action=Lab?(k==0?EFriendAction::Fear:k==1?EFriendAction::Panic:EFriendAction::Cinematic):EFriendAction::Idle;
    }
    else
    {
        place=Home.Base[CastNames[k]].GetLocation();
        if (k==0)
        {
            yaw=1;
            const FVector Cooker(912,381,0);
            // Walk along the cleared kitchen lane, then settle beside the mat.
            if (F.Served)
            {
                const FVector Path[]={Cooker,{789,395,0},{665,392,0},{665,247,0},{540,247,0},{404,248,0},{339,222,0}};
                float u=6*FMath::Min(d/4.25f,1.f);
                int j=FMath::Min(5,int(u));
                place=FMath::Lerp(Path[j],Path[j+1],double(u-j));
                yaw=d>4.25?-122:(Path[j+1]-Path[j]).Rotation().Yaw;
                sit=Ease((d-4.1f)/.9f);
                pace=Ease(d*4)*Ease((4.4f-d)*2);
            }
            else
            {
                // Follow only along the clear strip to the kitchen threshold.
                // The body never takes ownership of a doorway or blocks input.
                const FVector player=Home.PC->GetPawn()->GetActorLocation();
                bool guide=F.Prep==EPrep::Hurt || F.Prep==EPrep::Dressing;
                float goal=guide?FMath::Clamp(float(Cooker.X-player.X-78),0.f,165.f):0.f;
                float old=F.GuideDistance;
                F.GuideDistance=FMath::FInterpConstantTo(old,goal,Dt,95.f);
                Following=FMath::Abs(old-F.GuideDistance)>.01f;
                pace=Following?1:0;
                if (F.GuideDistance>1) yaw=guide?178:0;
                place=Cooker-FVector(F.GuideDistance,0,0);
                if (guide) place.Y+=FMath::Min(F.GuideDistance*.15f,16.f);
                if (!Human && !guide && !Following) place.X+=3*breath;
                Home.Props["Meena"]->SetActorLocation(place);
            }
        }
        if (k==1)
        {
            sit=1;
            yaw=FMath::Lerp(-12.f,148.f,Ease(d*.6f));
            place=FMath::Lerp(place,FVector(374,87,0),double(Ease(d*.6f)));
        }
        if (k==2)
        {
            yaw=FMath::Lerp(-90.f,20.f,Ease(d));
            place=FMath::Lerp(place,FVector(188,103,0),double(Ease(d/1.5f)));
            sit=Ease((d-1.4f)/1.25f);
            pace=Ease(d*4)*Ease((1.6f-d)*2);
        }
        if (k==3)
        {
            yaw=-140;
            if (s>0)
            {
                const FVector Path[]={{441,354,0},{455,246,0},{553,242,0},{661,229,0},{663,70,0},{730,-66,0}};
                float u=FMath::Min(s/.96f,5.f);
                int j=FMath::Min(int(u),4);
                place=FMath::Lerp(Path[j],Path[j+1],double(u-j));
                pace=Ease(s*3)*Ease((4.9f-s)*2);
                yaw=s>4.65?-180:(Path[j+1]-Path[j]).Rotation().Yaw;
                lay=Ease((s-4.72f)/1.28f);
                place=FMath::Lerp(place,FVector(893,-77,-15),double(lay));
            }
        }
        if (lay>0) R.Action=EFriendAction::Sleep;
        else if (k==0 && Following && !F.Served) R.Action=EFriendAction::Follow;
        else if (pace>.04) R.Action=EFriendAction::Walk;
        else if (sit>.8 && d>=5) R.Action=EFriendAction::Eat;
        else if (speaking) R.Action=EFriendAction::Converse;
        else if (t-SoundAt<1) R.Action=EFriendAction::Sound;
        else if (listening) R.Action=EFriendAction::Listen;
        else if (Home.Target==CastNames[k]) R.Action=EFriendAction::Look;
        else R.Action=k==0?EFriendAction::Cook:k==1?EFriendAction::Sit:k==2?EFriendAction::Window:EFriendAction::Wait;
    }
    const bool Night=Home.Ritual && d>=5 && k<3;
    if (Night)
    {
        place=Home.Ritual->Position(k,sit,pace,yaw);
        if (F.Night!=ENight::Dinner || F.Elapsed>=33)
            R.Action=F.Night>=ENight::Retreat?EFriendAction::Fear:EFriendAction::Cinematic;
    }
    float walkPhase=Night?t*10:k==3?s*7.2f:!F.Served?t*8.5f:d*9.6f;
    if (Human)
    {
        double Travel=R.LastUpdate<0?0:FVector::Dist2D(place,R.Last);
        float PreviousPhase=R.Stride;
        if (pace>.001 && Travel<40) R.Stride+=Travel*PI/61.;
        if (int(PreviousPhase/PI)!=int(R.Stride/PI)) Mark(k,"Footstep");
        walkPhase=R.Stride;
        R.Weight=FMath::FInterpConstantTo(R.Weight,pace,Dt,5.8f);
        pace=R.Weight;
        if (Previous!=R.Action) Mark(k,R.Action==EFriendAction::Converse?"Dialogue":R.Action==EFriendAction::Fear?"Reaction":"Clothing");
        if (int(phase/(2*PI))!=int((phase-Dt*(1.8+.12*k))/(2*PI))) Mark(k,R.Action==EFriendAction::Cook?"Cooking":"Breath");
    }
    float step=FMath::Sin(walkPhase);
    // Keep the path and clearance capsule on the floor. Only the pelvis bobs.
    if (!Human) place.Z+=pace*FMath::Abs(step)*2;
    if (R.LastUpdate<0) R.Facing=yaw;
    R.Facing=FMath::FixedTurn(R.Facing,yaw,Dt*(k==3?185:230));
    FVector delta=Home.PC->GetPawn()->GetActorLocation()-place;
    float attention=0;
    if (!Studio && !pace && !lay && d<5)
    {
        if ((speaking || R.Action==EFriendAction::Look) && delta.Size()<325)
            attention=FMath::Clamp(FMath::FindDeltaAngleDegrees(R.Facing,float(delta.Rotation().Yaw)),-54.f,54.f);
        else if (listening && Home.Props.Contains(Speaker))
            attention=FMath::Clamp(FMath::FindDeltaAngleDegrees(R.Facing,float((Home.Props[Speaker]->GetActorLocation()-place).Rotation().Yaw)),-26.f,26.f);
        else if (R.Action==EFriendAction::Sound) attention=31;
    }
    if (Human && !lay && !pace && F.Night==ENight::Dinner && !speaking && !listening)
        attention+=9*FMath::Sin(phase*.47f)*Ease((FMath::Sin(phase*.71f)+.22f)*2);
    R.Glance=FMath::FInterpTo(R.Glance,attention,Dt,5);
    R.Body->SetWorldLocationAndRotation(place,FRotator(0,R.Facing,0));
    if (!Studio && Home.D->bTest)
    {
        SawFollow|=R.Action==EFriendAction::Follow;
        SawWalk|=R.Action==EFriendAction::Walk;
        SawConversation|=R.Action==EFriendAction::Converse;
        SawCook|=R.Action==EFriendAction::Cook;
        if (k==3 && place.Y<100 && place.X>600 && place.X<724) ClearedBedroom=true;
        if (k==0 && F.Served && place.X<500) ClearedKitchen=true;
        if (pace>0 && R.LastUpdate>=0 && (Home.D->RunMode=="Test" || (Human && Home.D->RunMode=="Walk")))
        {
            const double CheckStart=FPlatformTime::Seconds();
            FCollisionQueryParams Query(SCENE_QUERY_STAT(CastClearance),false,Home.PC->GetPawn());
            FHitResult Hit;
            FVector Up(0,0,86);
            if (Home.D->GetWorld()->SweepSingleByChannel(Hit,R.Last+Up,place+Up,FQuat::Identity,
                ECC_Pawn,FCollisionShape::MakeCapsule(19,82),Query) && Hit.GetActor())
            {
                if (!Obstructions) UE_LOG(LogTemp,Display,TEXT("CAST path contact %s at %s"),*Hit.GetActor()->GetName(),*place.ToString());
                ++Obstructions;
            }
            ++Sweeps; SweepUs+=(FPlatformTime::Seconds()-CheckStart)*1.e6;
        }
    }
    R.Last=place;
    BrainUs+=(FPlatformTime::Seconds()-start)*1.e6;
    // Offscreen actors keep navigating, but submit fewer bone updates.
    if (!Studio && R.LastUpdate>=0 && t-R.LastUpdate<.09 && !R.Body->WasRecentlyRendered(.18f)) return;
    const double before=FPlatformTime::Seconds();
    ++Poses;
    R.LastUpdate=t;
    for (auto& P:R.Pose) P=FTransform::Identity;
    float eat=R.Action==EFriendAction::Eat?FMath::Pow(.5f+.5f*FMath::Sin(t*(Human?1.43f+.13f*k:2.f)+k*2),2.f):0;
    bool cook=k==0 && !F.Served && !Studio && F.GuideDistance<1 && F.Prep!=EPrep::Hurt;
    float fear=Lab && k==0?Ease(t-1):0;
    float dance=Lab && k==1?FMath::Sin(t*9):0;
    float sudden=Lab && k==2?Ease((t-5)*10)*Ease((10-t)*5):0;
    float crouch=fear*Ease((t-4)*.7f);
    float shake=fear*FMath::Sin(t*34);
    float talk=speaking?FMath::Sin((t-Spoken)*5+k):0;
    float lean=cook?-9:k==3?-8:0;
    R.Joint("hips",90*lay,0,0,FVector(0,shake,-74*sit-38*crouch-(Human?4.6*pace*step*step:0)));
    R.Joint("chest",(lean-5*eat+breath*1.3f)*(1-lay)-15*crouch, .32f*R.Glance,18*dance,FVector(0,0,.55*breath));
    R.Joint("head",breath*2+4*talk-(cook?7:0)-k*1.2f-7*lay, .74f*R.Glance+breath*4+155*sudden+fear*34,3*talk-13*dance+19*lay);
    float blink=lay>.8f?.06f:1-.92f*Ease((FMath::Sin(t*1.83f+k)-.987f)/.012f);
    R.Joint("eyes",0,0,0,FVector::ZeroVector,FVector(1,1,blink));
    R.Joint("pupils",0,0,0,FVector(0,R.Glance*.015,0),FVector(1,1,blink));
    R.Joint("lip",0,0,0,FVector::ZeroVector,FVector(1,1,1+(speaking?1.6f*FMath::Abs(FMath::Sin(t*(13+k))):0)));
    if (Human)
    {
        float worry=R.Action==EFriendAction::Fear?1.f:0.f;
        float arch=.34f*talk+.67f*worry;
        R.Joint("browL",0,0,9*worry,{0,0,arch+.16*breath});
        R.Joint("browR",0,0,-9*worry,{0,0,arch-.11*breath});
        R.Joint("lip",0,0,0,{0,0,-.42*FMath::Abs(talk)-.26*worry});
        R.Joint("chest",(lean-9*eat+breath*(1.1f+worry*1.5f))*(1-lay)-15*crouch,
            .29f*R.Glance+pace*5*step,(1-lay)*((k-2)*1.04+1.1*breath+pace*3*step),FVector(0,0,.46*breath));
    }
    R.Joint("spoon",Human?-76:-60,0,0,FVector::ZeroVector,FVector(cook?1:.001));
    for (int side:{-1,1})
    {
        bool right=side>0;
        auto thigh=right?FName("thighR"):FName("thighL");
        auto shin=right?FName("shinR"):FName("shinL");
        float gait=pace*side*step;
        R.Joint(thigh,28*gait+57*crouch+84*sit,side*54*sit);
        R.Joint(shin,-pace*32*FMath::Max(0.f,side*FMath::Cos(walkPhase))-112*crouch);
        if (Human)
        {
            float swing=FMath::Max(0.f,side*FMath::Cos(walkPhase))*pace;
            float knee=-33*swing-112*crouch;
            float hip=22*gait+16*swing+57*crouch+86*sit;
            R.Joint(thigh,hip,side*(49+4*k)*sit);
            R.Joint(shin,knee);
            R.Joint(right?"footR":"footL",(-hip-knee+6*swing)*(1-sit));
        }
        if (sit>0)
        {
            auto& Q=R.Pose[R.Bones[shin]];
            auto goal=FQuat::FindBetweenNormals(FVector(0,0,-1),FVector(Human?.18+.11*side:.25,-side,Human?-.073:.01).GetSafeNormal());
            Q.SetRotation(FQuat::Slerp(Q.GetRotation(),R.Pose[R.Bones[thigh]].GetRotation().Inverse()*goal,sit));
        }
        float upper=5+breath*2-20*gait+26*sit+fear*63+side*dance*64;
        float elbow=8+sit*22+fear*64-7*lay;
        if (cook) {upper=right?39+8*breath:26;elbow=right?29+10*FMath::Sin(t*3.5):31;}
        if (Human && cook && right)
        {
            float stir=FMath::Sin(phase*1.62f);
            upper=47+4*stir; elbow=40-6*stir;
            R.Joint("wristR",-6+4*stir,9*FMath::Cos(phase*1.62f),-10);
            R.Joint("spoon",-66-2*stir);
        }
        if (right) {upper+=eat*29;elbow+=eat*(Human?86:69);}
        if (Human)
        {
            R.Joint(right?"curlR":"curlL",0,0,-side*(cook&&right?49:11+eat*24));
            if (right && sit>.6) R.Joint("wristR",23*eat,-16*eat,-20*eat);
        }
        if (speaking && !cook && !pace && !lay && right) elbow+=32+talk*17;
        R.Joint(right?"armR":"armL",upper-6*lay,Human && cook && right?11*FMath::Cos(phase*1.62f):0,-side*(7+9*pace+18*dance));
        R.Joint(right?"elbowR":"elbowL",elbow,-side*(12+eat*25+fear*20));
    }
    // Solve in chest space with a low, outboard elbow pole. The hand meets
    // the lip on the eating stroke and the spoon stays upright over the pot.
    if (Human && (cook || eat>.001f))
    {
        auto& Arm=R.Pose[R.Bones["armR"]];
        auto& Forearm=R.Pose[R.Bones["elbowR"]];
        auto& Hand=R.Pose[R.Bones["wristR"]];
        const FVector Shoulder=R.Bind[R.Bones["armR"]].GetLocation();
        FVector Elbow=R.Bind[R.Bones["elbowR"]].GetLocation();
        FVector Wrist=R.Bind[R.Bones["wristR"]].GetLocation();
        double Weight=cook?1.:FMath::SmoothStep(.05,1.,double(eat));
        const FQuat Chest=R.Pose[R.Bones["chest"]].GetRotation();
        const FVector Pivot=R.Bind[R.Bones["chest"]].GetLocation();
        const FQuat Palm=cook?Chest.Inverse()*FRotator(67,0,-4).Quaternion():FRotator(172,-16,7).Quaternion();
        FVector Goal;
        if (cook)
        {
            FVector Target(47+2.8*sin(phase*1.62),18+4*cos(phase*1.62),108+.83*breath);
            Goal=Pivot+Chest.UnrotateVector(Target-Pivot);
            R.Joint("spoon",-67,0,4);
        }
        else
        {
            FVector Neck=R.Bind[R.Bones["head"]].GetLocation();
            FVector Mouth=Neck+R.Pose[R.Bones["head"]].GetRotation().RotateVector(FVector(11.8,1,7));
            Goal=Mouth-Palm.RotateVector(FVector(1,-1,-13));
        }
        FVector Line=(Goal-Shoulder).GetSafeNormal();
        FVector Pole=FVector::VectorPlaneProject(FVector(.8,.73,-1),Line).GetSafeNormal();
        double Upper=(Shoulder-Elbow).Size(), Lower=(Wrist-Elbow).Size();
        double Length=FMath::Clamp((Goal-Shoulder).Size(),Upper-Lower+1,Upper+Lower-.1);
        double Along=(Length*Length+Upper*Upper-Lower*Lower)/(2*Length);
        FVector Hinge=Shoulder+Line*Along+Pole*FMath::Sqrt(FMath::Max(0.,Upper*Upper-Along*Along));
        FQuat A=FQuat::FindBetweenNormals((Elbow-Shoulder).GetSafeNormal(),(Hinge-Shoulder).GetSafeNormal());
        FQuat B=FQuat::FindBetweenNormals((Wrist-Elbow).GetSafeNormal(),(Goal-Hinge).GetSafeNormal());
        Arm.SetRotation(FQuat::Slerp(Arm.GetRotation(),A,Weight));
        Forearm.SetRotation(FQuat::Slerp(Forearm.GetRotation(),A.Inverse()*B,Weight));
        Hand.SetRotation(FQuat::Slerp(Hand.GetRotation(),B.Inverse()*Palm,Weight));
    }
    if (Night) Home.Ritual->Pose(k,R);
    R.Commit();
    AnimUs+=(FPlatformTime::Seconds()-before)*1.e6;
}
void FFriends::Tick(float Dt)
{
    if (!Valid || Bare) return;
    if (Home.EndingBeat()>=EFinalBeat::Extinguished) {People[5].Body->SetVisibility(false);return;}
    ++Updates;
    int count=Studio && Home.D->RunMode!="Lab"?5:4;
    if (Studio && (!Review || Home.D->RunMode!="PeopleCosts")) People[4].Body->SetVisibility(count==5);
    for (int k=0;k<count;++k) Perform(k,Dt);
    if (!Studio)
    {
        double start=FPlatformTime::Seconds();
        Hands();
        AnimUs+=(FPlatformTime::Seconds()-start)*1.e6;
    }
}
void FFriends::Report()
{
    UE_LOG(LogTemp,Display,TEXT("HUMAN enabled=%d sweeps=%d sweepTotalUs=%.2f navigationUs=%.2f"),int(Human),Sweeps,SweepUs,(BrainUs-SweepUs)/FMath::Max(Updates,1));
    UE_LOG(LogTemp,Display,TEXT("CAST updates=%d poses=%d poseUs=%.2f behaviourUs=%.2f gpuMeanMs=%.3f contacts=%d"),
        Updates,Poses,AnimUs/FMath::Max(Updates,1),BrainUs/FMath::Max(Updates,1),GPUMs/FMath::Max(1,GPUSamples),Obstructions);
}
