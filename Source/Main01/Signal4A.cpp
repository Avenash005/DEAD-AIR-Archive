#include "Broadcast.h"
#include "Home.h"
#include "Friends.h"
#include "Ending.h"
#include "Horror.h"
#include "Components/PointLightComponent.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/PoseableMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/Texture.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UnrealClient.h"
#include "Kismet/GameplayStatics.h"

namespace Signal4A
{
struct FGrade
{
    int Lines, Steps;
    float Grain, Motion, Dither;
};
constexpr FGrade Grades[]={{540,63,.07f,.25f,.43f},{360,31,.35f,1.f,.88f},{270,22,.69f,1.65f,.97f}};
struct FEnvelope
{
    int Stage;
    float Amount;
    bool Possessed=false;
};
FEnvelope Evaluate(const UHomeSave& F)
{
    using B=EFinalBeat;
    using W=EWake;
    using N=ENight;
    auto Last=F.Final.Beat;
    if (Last!=B::Recovery)
    {
        if (Last>=B::Street) return {5,.36f};
        if (Last==B::Encounter || Last==B::Flight) return {5,1};
        if (Last==B::Threshold || Last==B::Opening) return {5,.44f};
        return {5,.68f};
    }
    if (F.WireStory.Beat==ELineBeat::Power)
    {
        auto Beat=F.Wake.Beat;
        if (Beat>=W::Return) return {4,.045f};
        if (Beat>=W::Door) return {4,Beat==W::Rise || Beat>=W::Attack?.93f:.55f,Beat>=W::Rise && Beat<W::Black};
        return {3,Beat==W::Prediction?.23f:.035f};
    }
    if (F.Night==N::Trapped)
        return {3,F.Echo.Active.IsNone() && F.Echo.Stage!=ERespite::Chair?.38f:.74f};
    if (F.Night>=N::After || (F.Night==N::Drag && F.Elapsed>2.15)) return {2,.45f};
    if (F.Night<N::Questions) return {0,0};
    if (F.Night==N::Relief) return {1,0};
    return {1,F.Night==N::Storm || F.Night==N::Fire || F.Night==N::Drag?.66f:.23f};
}
UMaterialInstanceDynamic* Material(UObject* Outer,const TCHAR* Name)
{
    auto* Mat=LoadObject<UMaterialInterface>(nullptr,*FString::Printf(TEXT("/Game/Signal4A/M_%s.M_%s"),Name,Name));
    return Mat?UMaterialInstanceDynamic::Create(Mat,Outer):nullptr;
}
}

void UHomeOpening::StartSignal()
{
    if (!D->Signal) return;
    auto* Surface=Signal4A::Material(this,TEXT("Masonry"));
    auto CastParent=CastTeam && CastTeam->Human?LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Signal4A/Human/M_Cast.M_Cast")):nullptr;
    auto* CastMat=CastParent?UMaterialInstanceDynamic::Create(CastParent,this):Signal4A::Material(this,TEXT("Cast"));
    if (CastParent)
    {
        auto* Print=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Signal4A/Human/M_Beach.M_Beach"));
        auto* Photo=Props["Portrait"]->FindComponentByClass<UStaticMeshComponent>();
        for (int i=0;i<Photo->GetNumMaterials();++i)
            if (Print && Photo->GetMaterial(i) && Photo->GetMaterial(i)->GetName()==TEXT("M_Beach"))
            {
                Photo->SetMaterial(i,Print);
                UE_LOG(LogTemp,Display,TEXT("HUMAN portrait=%s"),*Photo->GetMaterial(i)->GetPathName());
            }
    }
    auto* Pane=Signal4A::Material(this,TEXT("Monsoon"));
    auto* Wick=Signal4A::Material(this,TEXT("Lumen"));
    if (!ensure(Surface && CastMat && Pane && Wick && CastTeam)) return;
    Wick->SetScalarParameterValue("Amber",1);
    Props["Flame"]->FindComponentByClass<UStaticMeshComponent>()->SetMaterial(0,Wick);
    ArunMat=CastParent?UMaterialInstanceDynamic::Create(CastParent,this):Signal4A::Material(this,TEXT("Cast"));
    for (int i=0;i<6;++i)
        if (auto* Body=CastTeam->People[i].Body) Body->SetMaterial(0,i==3?ArunMat.Get():CastMat);
    const TCHAR* Names[]={TEXT("Limewash"),TEXT("Oxide"),TEXT("Ceramic")};
    for (int i=0;i<3;++i)
    {
        auto* M=i?Signal4A::Material(this,TEXT("Masonry")):Surface;
        auto* Paint=LoadObject<UTexture>(nullptr,*FString::Printf(TEXT("/Game/Evening/Surfaces/T_%s.T_%s"),Names[i],Names[i]));
        M->SetTextureParameterValue("Paint",Paint);
        M->SetScalarParameterValue("Surface",i);
        Masonry.Add(M);
    }
    int Panels=0;
    UStaticMesh* Slab=nullptr;
    for (TActorIterator<AActor> It(GetWorld());It;++It)
    {
        auto* Mesh=It->FindComponentByClass<UStaticMeshComponent>();
        if (!Mesh || !Mesh->GetStaticMesh()) continue;
        auto Name=Mesh->GetStaticMesh()->GetFName();
        int Index=Name=="SM_PanelLime"?0:Name=="SM_PanelOxide"?1:Name=="SM_PanelTile"?2:-1;
        if (Index<0) continue;
        if (Index==0) Slab=Mesh->GetStaticMesh();
        Mesh->SetMaterial(0,Masonry[Index]);
        ++Panels;
    }
    if (!ensure(Slab)) return;
    auto Panel=[&](FVector P,FVector Size,UMaterialInterface* M)
    {
        auto* Glass=NewObject<UStaticMeshComponent>(D);
        Glass->SetStaticMesh(Slab);
        Glass->SetMaterial(0,M);
        Glass->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Glass->SetCastShadow(false);
        Glass->SetWorldLocation(P);
        Glass->SetWorldScale3D(Size/100);
        Glass->RegisterComponent();
        return Glass;
    };
    LivingGlass=Panel({237,-13,159},{164,.4,130},Pane);
    Panel({701,-224,159},{164,.4,130},Pane);
    Panel({702,706,159},{164,.4,130},Pane);
    Panel({1023,245,159},{.4,146,130},Pane);
    Portal=Panel({-13,123,107},{.5,104,214},Signal4A::Material(this,TEXT("Lumen")));
    Portal->SetVisibility(false);
    UE_LOG(LogTemp,Display,TEXT("SIGNAL panels=%d panes=4"),Panels);
    UpdateSignal();
}

void UHomeOpening::UpdateSignal()
{
    if (!D->Signal || !Portal) return;
    const auto& F=*Facts;
    const auto& P=*D->Settings;
    auto Grade=Signal4A::Grades[FMath::Clamp(P.Picture,0,2)];
    auto State=Signal4A::Evaluate(F);
    const bool Reading=Target=="News" || Target=="Portrait" || Target=="Phone" || Target=="Fuse" || Target=="TV" ||
        Target=="Socket" || Target=="Drawer" || F.WireStory.Beat==ELineBeat::Drawer || F.WireStory.Beat==ELineBeat::Fit ||
        F.Wake.Beat==EWake::Prediction || (F.Night==ENight::Dinner && Seated() && F.Elapsed<12) ||
        (F.WireStory.Beat>=ELineBeat::Lift && F.WireStory.Beat<=ELineBeat::Fit && !Target.IsNone());
    const bool Outside=F.Final.Beat>=EFinalBeat::Flight;
    const float Light=Ending?Ending->Aperture:0;
    int GridHeight=Reading?FMath::Max(Grade.Lines,540):Grade.Lines;
    float Amount=State.Amount;
#if !UE_BUILD_SHIPPING
    if (D->bTest)
    {
        if (ReviewLines>0) GridHeight=ReviewLines;
        if (CostCase>=0) {Amount=.9f;GridHeight=360;}
        if (LastStage!=State.Stage)
        {
            UE_LOG(LogTemp,Display,TEXT("SIGNAL stage=%d intensity=%.2f night=%d wake=%d ending=%d reduced=%d"),State.Stage,State.Amount,int(F.Night),int(F.Wake.Beat),int(F.Final.Beat),int(P.Reduced));
            LastStage=State.Stage;
        }
    }
#endif
    float Motion=P.Reduced?0:Amount*Grade.Motion*(Reading?.1f:1.f);
    float Shake=Motion*P.Jitter*.01f;
    float Warp=Motion*P.Warp*.01f;
    float Grain=Grade.Grain*(.33f+Amount)*P.Interference*.01f*(P.Reduced?.24f:1.f);
    float Fringe=P.Reduced?0:Motion*.006f*P.Fringe;
    float Drift=Warp*FMath::Sin(FMath::FloorToFloat(Age*7.f)*.38f);
#if !UE_BUILD_SHIPPING
    if (CostCase==2) Shake=0;
    if (CostCase==3) Drift=0;
    if (CostCase==4) Grain=0;
    if (CostCase==5) Warp=0;
    if (CostCase==6) Fringe=0;
#endif
    auto Set=[&](FName Key,float Value){D->Signal->SetScalarParameterValue(Key,Value);};
    Set("Lines",GridHeight);
    Set("Steps",Grade.Steps);
    Set("Dither",CostCase==7?0:Grade.Dither);
    Set("Grade",Grade.Motion);
    Set("ClockSec",P.Reduced?0:Age);
    Set("Shake",Shake);
    Set("Warp",Warp);
    Set("Curse",Amount);
    Set("Analog",Grain);
    for (const auto& M:Masonry)
    {
        M->SetScalarParameterValue("Wear",Amount);
        M->SetScalarParameterValue("Drift",Drift);
    }
#if !UE_BUILD_SHIPPING
    if (CostCase>=0)
    {
        for (const auto& M:Masonry) M->SetScalarParameterValue("Wear",CostCase==8?0:Amount);
        LivingGlass->SetVisibility(CostCase!=9);
    }
#endif
    ArunMat->SetScalarParameterValue("Possession",State.Possessed?Amount:0);
    ArunMat->SetScalarParameterValue("Instability",State.Possessed?Shake:0);
    // Reuse the apparition key only outside the optional director's active interval.
    // Its short reach catches a cheek and leaves the room in the existing state.
    if (CastTeam->Review) return;
    auto* Key=Horror->GhostLight;
    if (F.Final.Beat==EFinalBeat::Encounter && F.Lit)
    {
        float Wind=FMath::SmoothStep(2.72,3.23,F.Final.Time);
        Key->SetLightColor({1,.49f,.17f});
        Key->SetAttenuationRadius(69);
        Key->SetWorldLocation(F.Final.Origin+F.Final.Direction.RotateVector(FVector(51,14,79)));
        Key->SetIntensity(3800*(1-Wind));
    }
    else if (State.Possessed && F.Wake.Beat<=EWake::Turn)
    {
        FVector Face=CastTeam->People[3].Body->GetSocketLocation("head");
        FVector Side=(PC->GetPawn()->GetActorLocation()-Face).GetSafeNormal2D();
        Key->SetLightColor({.39f,.74f,.82f});
        Key->SetAttenuationRadius(94);
        Key->SetWorldLocation(Face+Side*49+FVector(15,0,-13));
        Key->SetIntensity(1120);
    }
    else if (F.WireStory.Beat==ELineBeat::Power) Key->SetIntensity(0);
    Portal->SetVisibility(Light>.01f);
    if (CostCase<0) LivingGlass->SetVisibility(!Outside);
    auto* Eye=CastChecked<AApartmentVisitor>(PC->GetPawn())->Eye.Get();
    auto& PP=Eye->PostProcessSettings;
    PP.bOverride_SceneFringeIntensity=PP.bOverride_VignetteIntensity=true;
    PP.SceneFringeIntensity=Fringe;
    PP.VignetteIntensity=.26f+.19f*Amount;
    PP.bOverride_ColorContrast=true;
    PP.ColorContrast=FVector4(1,1,1,1.03+.065*Amount);
    PP.bOverride_BloomIntensity=true;
    PP.BloomIntensity=.18f+Light*(P.Reduced?.24f:.66f);
    if (Outside && Ending && Ending->Camera) Ending->Camera->GetCameraComponent()->PostProcessSettings=PP;
}
