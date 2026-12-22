#include "Awakening.h"
#include "Broadcast.h"
#include "Components/PoseableMeshComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Materials/MaterialInstanceDynamic.h"

void FAwakening::Broadcast()
{
    if (S.Beat!=EWake::Prediction) {ReleasePicture();return;}
    auto* Screen=H.Props["TV"]->FindComponentByClass<UStaticMeshComponent>();
    if (!Camera)
    {
        Camera=NewObject<USceneCaptureComponent2D>(&D);
        Camera->bCaptureEveryFrame=false;
        Camera->bCaptureOnMovement=false;
        Camera->CaptureSource=ESceneCaptureSource::SCS_FinalColorLDR;
        Camera->FOVAngle=48;
        auto* Image=NewObject<UTextureRenderTarget2D>(Camera);
        Image->InitCustomFormat(256,192,PF_B8G8R8A8,false);
        Camera->TextureTarget=Image;
        Camera->RegisterComponent();
        Camera->HideActorComponents(H.Props["TV"]);
        Camera->HideActorComponents(H.Props["KitchenTool"]);
        for (auto& Actor:H.CastTeam->People) Camera->HideComponent(Actor.Body);
        for (int i=0;i<2;++i)
        {
            auto& Copy=Future[i];
            Copy=H.CastTeam->People[i?3:0];
            auto* Mesh=NewObject<UPoseableMeshComponent>(&D);
            Mesh->SetSkinnedAssetAndUpdate(Copy.Body->GetSkinnedAsset());
            Mesh->SetMaterial(0,Copy.Body->GetMaterial(0));
            Mesh->SetVisibleInSceneCaptureOnly(true);
            Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Mesh->SetCastShadow(false);
            Mesh->SetBoundsScale(2.5);
            Mesh->RegisterComponent();
            Copy.Body=Mesh;
        }
        auto* Source=H.Props["KitchenTool"]->FindComponentByClass<UStaticMeshComponent>();
        Prop=NewObject<UStaticMeshComponent>(&D);
        Prop->SetStaticMesh(Source->GetStaticMesh());
        Prop->SetVisibleInSceneCaptureOnly(true);
        Prop->SetCastShadow(false);
        Prop->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Prop->RegisterComponent();
        Signal.Reset(UMaterialInstanceDynamic::Create(D.Feeds[1],&D));
        Signal->SetTextureParameterValue("Programme",Image);
        Screen->SetMaterial(3,Signal.Get());
    }
    int Field=int(S.Time*12);
    if (Frame==Field) return;
    Frame=Field;
    double T=S.Time;
    double Jitter=D.Settings->Reduced?0:sin(Field*42.)*((Field%15==0)?2.5:.23);
    FVector Point(829,248,151);
    FVector Subject(653,246,136-49*FMath::SmoothStep(4.5,6.3,T));
    Camera->SetWorldLocationAndRotation(Point,(Subject-Point).Rotation()+FRotator(0,Jitter,.82));
    Picture(FMath::Clamp((T-.55)*.83,0.,4.65));
    Camera->CaptureScene();
    ++Captures;
    bool Lost=!D.Settings->Reduced && (Field==3 || Field==35 || Field==36 || Field==75);
    Screen->SetMaterial(3,Lost?D.Feeds[0].Get():Signal.Get());
}

void FAwakening::ReleasePicture()
{
    H.Props["TV"]->FindComponentByClass<UStaticMeshComponent>()->SetMaterial(3,D.Feeds[1]);
    for (auto& Copy:Future) {Copy.Body->DestroyComponent();Copy.Body=nullptr;}
    Prop->DestroyComponent();Prop=nullptr;
    Camera->DestroyComponent();Camera=nullptr;Signal.Reset();
}
