#pragma once
#include "Home.h"
#include "UObject/StrongObjectPtr.h"

// The beat clock owns progression. Scene components are disposable on reload.
struct FEnding
{
    explicit FEnding(UHomeOpening& Owner);
    UHomeOpening& H;
    UHomeSave& F;
    FFinalSave& S;
    ABroadcastDirector& D;
    struct FHorror& R;
    struct FRitual& Ritual;
    class UBoxComponent* Barrier=nullptr;
    class UPointLightComponent* Landing=nullptr;
    class UPointLightComponent* StreetLamp=nullptr;
    class UPointLightComponent* BalconyLamp=nullptr;
    class ACameraActor* Camera=nullptr;
    TStrongObjectPtr<class USkeletalMesh> Neighbours[3];
    TArray<class UDynamicMeshComponent*> Figures;
    TArray<class UStaticMeshComponent*> Facade;
    TArray<AActor*> Skyline;
    AActor* Grille=nullptr;
    double Aperture=0;
    bool Prepared=false;
    bool Held() const;
    void Tick(float Dt);
    void Enter(EFinalBeat Beat);
    void Stage();
    void Interior();
    void Outside();
    void Figure(int Index,FVector At,FRotator Look,double Bend);
    void Disturb();
    void CutSound();
};
