#include "Broadcast.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/GameViewportClient.h"
#include "Engine/LocalPlayer.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "SceneView.h"

UApartmentAction* UApartmentAction::Trace(APlayerController* PC, float MaxDistance)
{
    FVector Eye;
    FRotator Look;
    PC->GetPlayerViewPoint(Eye,Look);
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(ApartmentFocus),true,PC->GetPawn());
    if (!PC->GetWorld()->LineTraceSingleByChannel(Hit,Eye,Eye+Look.Vector()*MaxDistance,ECC_Visibility,Params)
        || !Hit.GetActor()) return nullptr;
    UApartmentAction* Action=Hit.GetActor()->FindComponentByClass<UApartmentAction>();
    return Action && Hit.Distance<=Action->Reach ? Action : nullptr;
}

ESight URealityGate::Classify(APlayerController* PC) const
{
    ULocalPlayer* Player=PC ? PC->GetLocalPlayer() : nullptr;
    FSceneViewProjectionData Data;
    if (!Player || !Player->ViewportClient || !Player->ViewportClient->Viewport ||
        !Player->GetProjectionData(Player->ViewportClient->Viewport,Data)) return ESight::Unknown;

    // Use even non-colliding hidden geometry so an incoming object cannot pop into view.
    const FBox Bounds=GetOwner()->GetComponentsBoundingBox(true).ExpandBy(2.);
    FConvexVolume Frustum;
    GetViewFrustumBounds(Frustum,Data.ComputeViewProjectionMatrix(),false);
    if (!Frustum.IntersectBox(Bounds.GetCenter(),Bounds.GetExtent())) return ESight::Outside;
    if (Bounds.IsInsideOrOn(Data.ViewOrigin)) return ESight::Visible;

    // Only certify occlusion when the same convex opaque structural box covers
    // the whole angular footprint. A gap between pieces or grille bars stays visible.
    for (const auto& Weak:OpaqueBoxes)
    {
        const auto* Mesh=Weak.Get();
        if (!Mesh || !Mesh->IsVisible() || Mesh->GetOwner()->IsHidden() || !Mesh->GetStaticMesh()) continue;
        // Test in local space. A thin inset excludes grazing rays along a panel edge.
        const FBox Cover=Mesh->GetStaticMesh()->GetBoundingBox().ExpandBy(-.1);
        const auto& Transform=Mesh->GetComponentTransform();
        FVector Eye=Transform.InverseTransformPosition(Data.ViewOrigin);
        if (Cover.IsInsideOrOn(Eye)) continue;
        bool Covered=true;
        for (int32 I=0; I<8; ++I)
        {
            FVector BoundsCorner((I&1)?Bounds.Max.X:Bounds.Min.X,(I&2)?Bounds.Max.Y:Bounds.Min.Y,
                           (I&4)?Bounds.Max.Z:Bounds.Min.Z);
            FVector End=Transform.InverseTransformPosition(BoundsCorner);
            if (!FMath::LineBoxIntersection(Cover,Eye,End,End-Eye)) { Covered=false; break; }
        }
        if (Covered) return ESight::Occluded;
    }
    return ESight::Visible;
}

bool URealityGate::Ready(APlayerController* PC, int32 Next, float Dt)
{
    if (Current==Next || !Variants.IsValidIndex(Next) || !PC || !PC->GetPawn())
    {
        BlindTime=0;
        return false;
    }
    const FBox Box=GetOwner()->GetComponentsBoundingBox(true);
    const ESight Sight=Classify(PC);
    if ((Sight!=ESight::Outside && Sight!=ESight::Occluded) ||
        FVector::Dist(PC->GetPawn()->GetActorLocation(),Box.GetCenter())>MaxChangeDistance ||
        Box.ExpandBy(3.).Intersect(PC->GetPawn()->GetComponentsBoundingBox(false)))
    {
        BlindTime=0;
        return false;
    }
    BlindTime+=FMath::Min(Dt,.1f);
    return BlindTime>=BlindInterval && GetWorld()->GetTimeSeconds()-LastChange>=Cooldown;
}

void URealityGate::Commit(int32 Next)
{
    check(Variants.IsValidIndex(Next));
    AActor* Target=GetOwner();
    const FRealityVariant& Variant=Variants[Next];
    if (!Variant.bPresent) Target->SetActorEnableCollision(false);
    Target->SetActorHiddenInGame(!Variant.bPresent);
    if (Variant.Surface)
        Target->FindComponentByClass<UStaticMeshComponent>()->SetMaterial(MaterialSlot,Variant.Surface);
    if (Variant.bPresent) Target->SetActorEnableCollision(true);
    Current=Next;
    LastChange=GetWorld()->GetTimeSeconds();
    BlindTime=0;
}
