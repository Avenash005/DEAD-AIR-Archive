#pragma once
#include "Home.h"

struct FLineStory
{
    using B=ELineBeat;
    explicit FLineStory(UHomeOpening& Opening);
    UHomeOpening& H;
    UHomeSave& F;
    FLineSave& State;
    ABroadcastDirector& D;
    struct FHorror& R;
    class UAudioComponent* Loop=nullptr;
    double BreathAt=0,Unwatched=0,ManiAt=0;
    int SoundMode=0;
    bool Rebuilding=false;
    void Init();
    void Tea(double Before,double Time);
    void Begin(B Next);
    void Tick(float Dt);
    void Replay(double Last);
    bool Use(FName Key);
    void Props();
    void Hands(struct FFriendRig& Rig);
    bool Pose(int Index,struct FFriendRig& Rig);
    FVector Lead() const;
    bool Follows() const;
    void Face(int Index,float& Facing) const;
    bool Free() const;
    bool Locked() const;
    bool Found() const {return State.Beat>=B::Grief;}
    bool Held() const;
    bool HasPart() const {return State.Beat>=B::Return && State.Beat<B::Power;}
    void Proof(int Id);
};
