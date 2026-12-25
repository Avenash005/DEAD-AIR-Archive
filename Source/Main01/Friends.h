#pragma once
#include "CoreMinimal.h"

class UPoseableMeshComponent;
class UStaticMeshComponent;
class UHomeOpening;
class ACameraActor;

enum class EFriendAction : uint8
{
    Idle, Cook, Window, Walk, Converse, Listen, Look, Wait, Follow, Sit, Eat,
    Sleep, Sound, Fear, Panic, Cinematic
};

struct FFriendRig
{
    UPoseableMeshComponent* Body=nullptr;
    TArray<FTransform> Bind,Pose;
    TArray<int32> Parents;
    TMap<FName,int32> Bones;
    float Stride=0,Weight=0;
    float Facing=0,Glance=0,LastUpdate=-1;
    FVector Last=FVector::ZeroVector;
    EFriendAction Action=EFriendAction::Idle;
    void Joint(FName Key, float Pitch=0, float Yaw=0, float Roll=0,
        FVector Offset=FVector::ZeroVector,FVector Scale=FVector::OneVector);
    void Commit();
};

struct FFriends
{
    explicit FFriends(UHomeOpening& In):Home(In){}
    UHomeOpening& Home;
    FFriendRig People[6];
    ACameraActor* Camera=nullptr;
    UStaticMeshComponent* Carry[2]={};
    bool Human=false,Review=false;
    class UPointLightComponent* KeyLight=nullptr;
    bool Studio=false,Bare=false,Valid=false,Following=false;
    bool SawConversation=false,SawCook=false,SawWalk=false,SawFollow=false;
    bool ClearedBedroom=false,ClearedKitchen=false;
    int Obstructions=0;
    double GPUMs=0;
    int GPUSamples=0;
    FName Speaker,Verb;
    float Spoken=0,ActionTime=0,SoundAt=-10;
    double SweepUs=0;
    int Sweeps=0;
    void Mark(int Index,FName Event) const;
    double AnimUs=0,BrainUs=0;
    int Updates=0,Poses=0;
    void Start();
    void Tick(float Dt);
    void Act(FName What);
    void Perform(int Index,float Dt);
    void Hands();
    void Report();
};
