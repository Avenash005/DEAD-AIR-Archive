#pragma once
#include "Home.h"
#include "Friends.h"
#include "UObject/StrongObjectPtr.h"

struct FAwakening
{
    explicit FAwakening(UHomeOpening& Opening);
    UHomeOpening& H;
    UHomeSave& F;
    FWakeSave& S;
    ABroadcastDirector& D;
    struct FHorror& R;
    bool Restore=true;
    bool Held() const {return S.Beat==EWake::Attack || S.Beat==EWake::Struggle;}
    void Tick(float Dt);
    void Throw();
    void Cues(double Last);
    bool Perform(int Index,FFriendRig& Rig);
    void Broadcast();
    void Picture(double At);
    void ReleasePicture();
    FVector Arun=FVector::ZeroVector;
    class USceneCaptureComponent2D* Camera=nullptr;
    TStrongObjectPtr<class UMaterialInstanceDynamic> Signal;
    UStaticMeshComponent* Prop=nullptr;
    FFriendRig Future[2];
    int Frame=-1;
    int Captures=0;
};
