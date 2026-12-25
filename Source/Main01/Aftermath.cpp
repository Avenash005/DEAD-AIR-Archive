#include "Ending.h"
#include "Engine/SkeletalMesh.h"
#include "Broadcast.h"
#include "Friends.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/BoxComponent.h"
#include "Components/DynamicMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/PoseableMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "DynamicMesh/DynamicMeshAttributeSet.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"

namespace
{
struct FRing {double X,Y,Z,W,Depth;};
struct FSolid {int Person,Color;TArray<FRing> Rings;};
const FSolid Parts[]={
#include "FinalFigures.inl"
};
void Sculpt(UDynamicMeshComponent* Body,int Index)
{
    using namespace UE::Geometry;
    FDynamicMesh3 Mesh;
    Mesh.EnableAttributes();
    auto* Normals=Mesh.Attributes()->PrimaryNormals();
    auto* UV=Mesh.Attributes()->PrimaryUV();
    for (const auto& Part:Parts)
    {
        if (Part.Person!=Index) continue;
        int C=Part.Color;
        auto Face=[&](int A,int B,int J)
        {
            int Id=Mesh.AppendTriangle(A,J,B);
            FVector3f N(FVector::CrossProduct(Mesh.GetVertex(B)-Mesh.GetVertex(A),Mesh.GetVertex(J)-Mesh.GetVertex(A)).GetSafeNormal());
            FIndex3i Ns,UVs;
            for (int I=0;I<3;++I)
            {
                Ns[I]=Normals->AppendElement(N);
                UVs[I]=UV->AppendElement(FVector2f((C%8+.5f)/8,(C/8+.5f)/8));
            }
            Normals->SetTriangle(Id,Ns);
            UV->SetTriangle(Id,UVs);
        };
        int Start=Mesh.VertexCount();
        for (auto Ring:Part.Rings)
        {
            int N=Mesh.VertexCount();
            for (int I=0;I<8;++I)
            {
                double A=PI*(I+.5)/4;
                Mesh.AppendVertex({Ring.X+Ring.W*cos(A),Ring.Y+Ring.Depth*sin(A),Ring.Z});
            }
            if (N==Start) continue;
            for (int I=0;I<8;++I)
            {
                int A=N+I,B=N+(I+1)%8;
                Face(A-8,B-8,B);Face(A-8,B,A);
            }
        }
        int Top=Mesh.VertexCount()-8;
        for (int I=1;I<7;++I)
        {
            Face(Start,Start+I+1,Start+I);Face(Top,Top+I,Top+I+1);
        }
    }
    Body->SetMesh(MoveTemp(Mesh));
}
}
void FEnding::Stage()
{
    Prepared=true;
    Barrier=NewObject<UBoxComponent>(&D);
    Barrier->SetBoxExtent({5,61,110});
    Barrier->SetWorldLocation({5,123,110});
    Barrier->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Barrier->SetCollisionResponseToAllChannels(ECR_Ignore);
    Barrier->SetCollisionResponseToChannel(ECC_Pawn,ECR_Block);
    Barrier->RegisterComponent();
    auto Light=[&](FVector P,float Radius,FLinearColor Color)
    {
        auto* L=NewObject<UPointLightComponent>(&D);
        L->SetWorldLocation(P);
        L->SetAttenuationRadius(Radius);
        L->SetLightColor(Color);
        L->SetIntensity(0);
        L->SetCastShadows(false);
        L->RegisterComponent();
        return L;
    };
    Landing=Light({-38,122,151},524,{1,.97f,.89f});
    Landing->SetSourceRadius(18);
    Landing->SetCastShadows(true);
    StreetLamp=Light({90,-410,-166},850,{1,.58f,.31f});
    BalconyLamp=Light({360,-53,220},830,{.42f,.68f,1});
    for (int I=0;I<4;++I)
    {
        auto* M=NewObject<UDynamicMeshComponent>(&D);
        M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        M->SetVisibility(false);
        if (!I || !H.CastTeam->Human) Sculpt(M,I);
        else
        {
            const TCHAR* Names[]={TEXT("Shawl"),TEXT("Veshti"),TEXT("Sari")};
            auto Path=FString::Printf(TEXT("/Game/Signal4A/Human/%s.%s"),Names[I-1],Names[I-1]);
            Neighbours[I-1].Reset(LoadObject<USkeletalMesh>(nullptr,*Path));
        }
        M->SetMaterial(0,H.CastTeam->People[4].Body->GetMaterial(0));
        M->RegisterComponent();
        Figures.Add(M);
    }
    TMap<FString,UStaticMesh*> Panels;
    for (TActorIterator<AActor> It(D.GetWorld());It;++It)
    {
        auto* Mesh=It->FindComponentByClass<UStaticMeshComponent>();
        if (!Mesh || !Mesh->GetStaticMesh()) continue;
        FString Name=Mesh->GetStaticMesh()->GetName();
        if (Name.StartsWith(TEXT("SM_Panel"))) Panels.Add(Name.Mid(8),Mesh->GetStaticMesh());
        if (Name==TEXT("SM_Grille") && It->GetActorLocation().Equals({237,-7,94},2)) Grille=*It;
        if (It->ActorHasTag("Exterior") || It->ActorHasTag("Detail") || It->ActorHasTag("Palm"))
        {
            Skyline.Add(*It);
            It->SetActorHiddenInGame(true);
        }
    }
    auto Box=[&](const TCHAR* Id,FVector P,FVector Size)
    {
        auto* M=NewObject<UStaticMeshComponent>(&D);
        M->SetStaticMesh(Panels.FindRef(Id)?Panels[Id]:Panels.FindRef(TEXT("Lime")));
        M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        M->SetWorldLocation(P);
        M->SetWorldScale3D(Size/100);
        M->SetVisibility(false);
        M->RegisterComponent();
        Facade.Add(M);
    };
    // Continue just the visible portion of the existing facade to the street at Z -470.
    Box(TEXT("Sea"),{238,14,-240},{1160,53,480});
    for (int Floor=0;Floor<2;++Floor)
    {
        double Z=-235*Floor;
        Box(TEXT("Lime"),{238,-24,Z-12},{1160,38,25});
        for (int X:{-45,195,441,698})
        {
            Box(TEXT("Indigo"),{double(X),-16,Z-123},{138,12,132});
            Box(TEXT("Lime"),{double(X),-36,Z-50},{171,64,12});
            for (int I=-2;I<=2;++I) Box(TEXT("Teak"),{double(X+I*29),-25,Z-123},{4,4,132});
        }
    }
    Box(TEXT("Lime"),{421,-92,0},{193,164,14});
    Box(TEXT("Teak"),{421,-169,98},{196,6,6});
    for (int X=330;X<=518;X+=17) Box(TEXT("Teak"),{double(X),-169,49},{3,3,98});
    Box(TEXT("Indigo"),{421,-18,111},{113,7,222});
    Box(TEXT("Lime"),{413,-98,244},{211,182,14});
    Box(TEXT("Lime"),{517,-157,122},{14,14,244});
    if (D.bTest) D.Check(Grille && Panels.Contains(TEXT("Lime")) && Panels.Contains(TEXT("Sea")) &&
        Panels.Contains(TEXT("Indigo")) && Panels.Contains(TEXT("Teak")),TEXT("existing window and facade kit bound"));
}

void FEnding::Figure(int Index,FVector At,FRotator Look,double Bend)
{
    auto* Body=Figures[Index];
    double Pivot=Index?94:112;
    Look.Pitch-=Bend*(Index?9:17);
    Look.Roll+=Index?0:5-9*Bend;
    FVector Scale(Index==0?1.:Index==2?1.05:Index==3?.89:.95);
    FVector Hip(0,0,Pivot*Scale.Z);
    Body->SetWorldTransform(FTransform(Look,At+Hip-Look.RotateVector(Hip),Scale));
    Body->SetVisibility(true);
}

void FEnding::Outside()
{
    using B=EFinalBeat;
    B Beat=S.Beat;
    double T=S.Time;
    bool Quiet=D.Settings->Reduced;
    if (!Camera)
    {
        Camera=D.GetWorld()->SpawnActor<ACameraActor>();
        auto* Eye=Camera->GetCameraComponent();
        Eye->PostProcessSettings=CastChecked<AApartmentVisitor>(H.PC->GetPawn())->Eye->PostProcessSettings;
        Eye->bConstrainAspectRatio=false;
        H.PC->SetViewTarget(Camera);
        for (auto* A:Skyline) A->SetActorHiddenInGame(A->ActorHasTag("Detail") && !D.Settings->Detail);
        if (Grille) Grille->SetActorHiddenInGame(true);
        for (auto* Mesh:Facade) Mesh->SetVisibility(true);
        Figures[0]->SetVisibility(false);
        auto* Player=CastChecked<AApartmentVisitor>(H.PC->GetPawn());
        Player->GetCharacterMovement()->DisableMovement();
        Player->SetActorEnableCollision(false);
        for (auto& Piece:D.Pieces)
        {
            if (Piece.Kind!=1 && Piece.Kind!=2) continue;
            // Reuse the monsoon sheets in staggered bands down to the pavement.
            int I=int(&Piece-D.Pieces.GetData())%4;
            Piece.Home=FTransform(FRotator(0,-90,0),FVector(310,-81-109*I,Piece.Kind==1?-304:98));
        }
    }
    auto* Eye=Camera->GetCameraComponent();
    if (Beat==B::Flight)
    {
        double U=FMath::Clamp(T/1.08,0.,1.);
        double V=FMath::SmoothStep(.12,1.,U);
        FVector Start(S.Origin.X,S.Origin.Y,168);
        FVector P=FMath::Lerp(Start,FVector(237,100,166),FMath::SmoothStep(0.,.53,U));
        P.Y-=348*FMath::Pow(FMath::Max(0.,(U-.53)/.47),1.45);
        P.Z-=94*FMath::Square(FMath::Max(0.,(U-.79)/.21));
        if (Quiet) P=U<.76?FVector(237,100,166):FVector(237,-171,146);
        H.PC->GetPawn()->SetActorLocation(P-FVector(0,0,80));
        Camera->SetActorLocationAndRotation(P,FRotator(Quiet?0:-18*V,-90,Quiet?0:10*V));
        Eye->SetFieldOfView(D.Settings->Fov);
        D.Fade=1-FMath::SmoothStep(.07,.32,T)*(1-FMath::SmoothStep(.88,1.18,T));
        if (Quiet && U>.68 && U<.81) D.Fade=1;
        BalconyLamp->SetIntensity(9400);
        return;
    }
    if (Beat>=B::Snow) {D.Fade=1;return;}
    double Time=Beat==B::Street?T:Beat==B::Balcony?9.6+T:14.1+T;
    double Tilt=FMath::SmoothStep(4.1,9.6,Time);
    D.RoomGain=FMath::SmoothStep(0.,2.7,Time);
    D.Fade=1-FMath::SmoothStep(0.,1.54,Time);
    if (Beat==B::Departure) D.Fade=FMath::SmoothStep(4.1,4.85,T);
    BalconyLamp->SetIntensity(11200);
    StreetLamp->SetIntensity(39000);
    H.PC->GetPawn()->SetActorLocation({237,-324,-391});
    auto& K=H.CastTeam->People[4];
    K.Body->SetVisibility(true);
    K.Body->SetWorldLocationAndRotation({152,-324,-454},FRotator(-90,-11,0));
    for (auto& Joint:K.Pose) Joint=FTransform::Identity;
    K.Joint("spoon",0,0,0,FVector::ZeroVector,FVector(.001));
    K.Joint("armL",3,0,24);K.Joint("armR",6,0,-46);
    K.Joint("head",0,36);K.Joint("eyes",0,0,0,FVector::ZeroVector,FVector(1,1,.04));
    K.Commit();
    FVector Goal[]={{111,-261,-470},{255,-206,-470},{381,-308,-470}};
    for (int I=0;I<3;++I)
    {
        double U=FMath::SmoothStep(.3+I*.48,3.+I*.78,Time);
        FVector P=Goal[I]+FVector((I-1)*135,73,0)*(1-U);
        P.Z+=FMath::Abs(sin(U*10))*2;
        FVector G=FMath::Lerp(FVector(229,-335,-460),FVector(421,-117,141),FMath::SmoothStep(4.+I*.42,5.8+I*.42,Time));
        if (!H.CastTeam->Human)
        {
            Figure(I+1,P,{Tilt*13,(G-P).Rotation().Yaw,0},U*(1-Tilt));
            continue;
        }
        // Once inside is out of view, reuse the three idle components.
        auto& Resident=H.CastTeam->People[I];
        if (!Resident.Body->ComponentHasTag("Resident"))
        {
            auto* Skin=Neighbours[I].Get();
            if (!ensure(Skin && Skin->GetRefSkeleton().GetNum()==Resident.Bind.Num())) continue;
            Resident.Body->SetSkinnedAssetAndUpdate(Skin);
            Resident.Body->SetMaterial(0,K.Body->GetMaterial(0));
            Resident.Body->ComponentTags.Add("Resident");
            UE_LOG(LogTemp,Display,TEXT("HUMAN resident=%s"),*Skin->GetPathName());
        }
        Resident.Body->SetVisibility(true);
        Resident.Body->SetWorldScale3D(FVector(1.02+.03*I,1.15-I*.08,.92+.047*I));
        Resident.Body->SetWorldLocationAndRotation(P,FRotator(0,(G-P).Rotation().Yaw,0));
        for (auto& Joint:Resident.Pose) Joint=FTransform::Identity;
        double Gait=sin(U*(I==1?4.:8.))*sin(U*PI);
        double Look=FMath::SmoothStep(3.6+I*.47,5.56+I*.49,Time);
        double Chat=sin(Time*2.45+I*4)*U*(1-Look);
        Resident.Joint("spoon",0,0,0,FVector::ZeroVector,FVector(.001));
        Resident.Joint("chest",(-19+4*I)*U*(1-Look)+3*Look,6*Chat,3*Chat);
        Resident.Joint("head",-24+56*Look+2*sin(Time*2+I),18*Chat,I*3-3);
        Resident.Joint("lip",0,0,0,FVector(0,0,-.4*FMath::Abs(Chat)));
        Resident.Joint("armR",16+17*Gait+12*Chat,0,-12);
        Resident.Joint("elbowR",15+U*(I==1?93:24)+Chat*11);
        Resident.Joint("armL",9-17*Gait,0,12);
        Resident.Joint("elbowL",10+I*17+Chat*7);
        Resident.Joint("thighR",-18*Gait); Resident.Joint("thighL",18*Gait);
        Resident.Joint("shinR",-22*FMath::Max(0.,-Gait)); Resident.Joint("shinL",-22*FMath::Max(0.,Gait));
        Resident.Commit();
    }
    double Turn=Beat==B::Departure?FMath::SmoothStep(.22,2.48,T):0;
    double Gone=Beat==B::Departure?FMath::SmoothStep(2.,4.,T):0;
    Figure(0,{421,-119+153*Gone,6},{0,-104+188*Turn,0},.64*(1-Turn));
    FVector View=FMath::Lerp(FVector(333,-680,-254),FVector(361,-640,-174),Tilt);
    FVector Aim=FMath::Lerp(FVector(240,-315,-394),FVector(402,-119,104),Tilt);
    Camera->SetActorLocationAndRotation(View,(Aim-View).Rotation());
    Eye->SetFieldOfView(63-19*Tilt);
}
