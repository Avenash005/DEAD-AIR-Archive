#pragma once
#include "Home.h"

struct FDisplacement
{
    AActor* Actor;
    FTransform Start;
    FVector End;
    float Delay;
    bool Chair, Ceramic, Frame;
};

// Everything is rebuilt from the same map anchors, seed and chapter clock.
struct FRitual
{
    explicit FRitual(UHomeOpening& Opening):H(Opening),F(*Opening.Facts),D(*Opening.D){}
    UHomeOpening& H;
    UHomeSave& F;
    ABroadcastDirector& D;
    TArray<FDisplacement> Flight;
    TArray<class ULightComponent*> Lamps;
    TArray<AActor*> Emitters;
    class UPointLightComponent *Fire=nullptr,*Pilot=nullptr,*Glow=nullptr;
    class UAudioComponent* Carrier=nullptr;
    int Hint=0, PeakSounds=0;
    int PreviousLight=-1, PreviousBurn=-1;
    float Flick=0;
    double Last=-1, SfxAt=0;
    double WorkUs=0;
    int Samples=0;
    bool Started=false, Glitch=false, Settled=false;
    void Television();
    void Start();
    void Tick(float Dt);
    void Enter(ENight Stage,double Excess=0);
    void Perform();
    void Present();
    void Disturb(double Time,double Previous);
    void Focus();
    void Act();
    void HintPlayer();
    void SetFlame(bool On);
    void Speak(const TCHAR* Line,const TCHAR* Subtitle,float Seconds=3.5f);
    bool Watching(FVector Point,float Radius=0,bool Trace=false) const;
    FVector Position(int Index,float& Sit,float& Pace,float& Facing) const;
    void Pose(int Index,struct FFriendRig& Rig) const;
    FVector Board() const;
    FVector Victim() const;
};
