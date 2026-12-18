#pragma once
#include "Home.h"

enum class ENotice : uint8 { Outside, Occluded, Visible, Inspected };
enum class EEffect : uint8 { Audio, Bark, Shift, Toss, Fall, Hinge, Curtain, Window, Rush };
enum class EEchoSight : uint8 { Any, Unseen, InFrame, Clear };
enum class EReturn : uint8 { Resume, Settle, Dismiss };

struct FEchoRule
{
    FName Id,Anchor,Sound;
    EEffect Effect;
    int Rooms,Power,Max,Priority;
    float Cooldown,Duration,Min,MaxRange;
    EEchoSight Sight=EEchoSight::Any;
    EReturn Recovery=EReturn::Resume;
    bool CanInterrupt=true;
    bool NeedFlame=false;
    int Stages=7;
    bool NeedsBlackout=true;
    bool Dim=false;
    bool Soften=false;
};

struct FHorror
{
    explicit FHorror(UHomeOpening& In);
    UHomeOpening& H;
    UHomeSave& F;
    FEchoSave& Q;
    ABroadcastDirector& D;
    TMap<FName,double> HiddenFor;
    TArray<class UAudioComponent*> Voices;
    class UPointLightComponent* GhostLight=nullptr;
    float Walk=0,Turn=0;
    double PantAt=0,Freeze=0;
    int Peak=0,Selections=0;
    bool PendingRestore=false;
    void Init();
    void Tick(float Dt);
    ENotice Notice(FVector Point,float Radius,AActor* Ignore=nullptr) const;
    bool Unseen(FName Key,float Radius,float Dt);
    int Room() const;
    FVector Here() const;
    FVector Source(const FEchoRule& Rule) const;
    bool Allowed(const FEchoRule& Rule) const;
    const FEchoRule* Pick();
    const FEchoRule* Find(FName Name) const;
    void Begin(const FEchoRule& Rule);
    void Play(float Dt);
    void Finish(bool Interrupted=false);
    void Sound(FName Key,FVector Point,float Level,int Bus=0,bool Distant=false);
    void Mood(float Level);
    void Chapter(ERespite Stage);
    void Story(float Dt);
    void Follow(float Dt);
    void Talk(const TCHAR* Words,const TCHAR* Translation,float Duration=3.5f);
    bool Interact(FName Key);
    FVector ActorPose(int K,float& Pace,float& Facing) const;
    void Gesture(int K,struct FFriendRig& Rig) const;
    void Study(float Dt);
};
