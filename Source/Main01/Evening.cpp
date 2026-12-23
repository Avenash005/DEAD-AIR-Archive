#include "Broadcast.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Camera/CameraComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInterface.h"

void ABroadcastDirector::ApplyPicture()
{
    auto* Visitor=Cast<AApartmentVisitor>(GetWorld()->GetFirstPlayerController()->GetPawn());
    if (!Visitor || Feeds.Num()<7) return;
    const int I=FMath::Clamp(Settings->Picture,0,2);
    float Percent[]={75.f,50.f,40.f};
    if (Signal) Percent[I]=I==0?75.f:50.f;
    // The dedicated game viewport upscales the scene before Canvas draws the HUD.
    if (GetWorld()->WorldType==EWorldType::Game)
    {
        auto Set=[](const TCHAR* Key,float Value)
        {
            if (auto* Var=IConsoleManager::Get().FindConsoleVariable(Key)) Var->Set(Value,ECVF_SetByCode);
        };
        Set(TEXT("r.AntiAliasingMethod"),Signal?0:1);
        Set(TEXT("r.ScreenPercentage"),Percent[I]);
        Set(TEXT("r.Upscale.Quality"),0);
    }
    auto& PP=Visitor->Eye->PostProcessSettings;
    PP.WeightedBlendables.Array.Reset();
    PP.WeightedBlendables.Array.Emplace(1.f,Signal?Signal:Feeds[4+I].Get());
    PP.bOverride_SceneFringeIntensity=true;
    PP.SceneFringeIntensity=I==2 && !Settings->Reduced?.24f:0.f;
    PP.bOverride_VignetteIntensity=true;
    PP.VignetteIntensity=I==2?.39f:.26f;
    UE_LOG(LogTemp,Display,TEXT("EVENING preset=%d requestedPercentage=%.0f"),I,Percent[I]);
}

// Isolated comparison world only. Every state rebuilds visibility from the baseline.
void ABroadcastDirector::LightStudy(int Index)
{
#if !UE_BUILD_SHIPPING
    if (!bTest || RunMode!="Profiles" || !ActorHasTag("Evening")) return;
    bool Normal=Index==0 || Index==3;
    bool Exterior=Normal || Index==1;
    auto* Visitor=CastChecked<AApartmentVisitor>(GetWorld()->GetFirstPlayerController()->GetPawn());
    auto& PP=Visitor->Eye->PostProcessSettings;
    PP.bOverride_ColorGain=true;
    PP.ColorGain=Index==4?FVector4(0.015,0.015,0.015,1):FVector4(1,1,1,1);
    for (TActorIterator<AActor> It(GetWorld());It;++It)
    {
        if (auto* Lamp=It->FindComponentByClass<UPointLightComponent>())
        {
            if (*It!=this)
                Lamp->SetVisibility(Normal || (Index==5 && It->ActorHasTag("LandingGlow")));
        }
        if (It->ActorHasTag("Exterior") || It->ActorHasTag("Detail") || It->ActorHasTag("Palm") ||
            It->ActorHasTag("Bead") || It->ActorHasTag("RainA") || It->ActorHasTag("RainB"))
            It->SetActorHiddenInGame(!Exterior);
        if (It->ActorHasTag("Emitter") && *It!=Objects["TV"])
            It->SetActorHiddenInGame(!Normal);
    }
    Objects["TV"]->FindComponentByClass<UStaticMeshComponent>()->SetMaterial(3,Feeds[Exterior?1:0]);
    for (auto* FlashLight:Flashes) FlashLight->SetVisibility(Exterior);
    auto StudyLight=[this](FName Tag,FVector Position,float Intensity,float Radius,FLinearColor Hue)
    {
        UPointLightComponent* L=nullptr;
        for (auto* C:GetComponents())
            if (C->ComponentHasTag(Tag)) L=Cast<UPointLightComponent>(C);
        if (!L)
        {
            L=NewObject<UPointLightComponent>(this);
            L->ComponentTags.Add(Tag);
            L->SetCastShadows(false);
            L->RegisterComponent();
        }
        L->SetLightColor(Hue);
        L->SetWorldLocation(Position);
        L->SetAttenuationRadius(Radius);
        L->SetIntensity(Intensity);
    };
    StudyLight("Pilot",Visitor->GetActorLocation()+GetWorld()->GetFirstPlayerController()->GetControlRotation().Vector()*49+FVector(0,0,48),
        Index==2?4200.f:0.f,173,FLinearColor(1,.54f,.19f));
    StudyLight("SetGlow",FVector(429,92,105),Index==1?2900.f:0.f,462,FLinearColor(.29f,.65f,1));
    StudyLight("LandingSpill",FVector(-22,123,132),Index==5?1150.f:0.f,386,FLinearColor(1,.77f,.42f));
#endif
}
