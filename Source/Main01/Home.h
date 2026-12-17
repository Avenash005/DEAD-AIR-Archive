#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameFramework/SaveGame.h"
#include "Home.generated.h"

class ABroadcastDirector;

UENUM()
enum class ENight : uint8
{
    Dinner, Ready, Questions, Retreat, Storm, Fire, Relief, Dark, Search, Dance, Still, Drag, After, Trapped
};

UENUM()
enum class EPrep : uint8 { Waiting, Asked, Washed, Hurt, Dressing, Wrapped };

UCLASS()
class UHomeSave : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY() ENight Night=ENight::Dinner;
    UPROPERTY() double Elapsed=0;
    UPROPERTY() double Witness=0;
    UPROPERTY() bool Lighter=false;
    UPROPERTY() bool Lit=false;
    UPROPERTY() bool Front=false;
    UPROPERTY() bool Bedroom=false;
    UPROPERTY() int32 Marks=0;
    UPROPERTY() bool Warning=false;
    UPROPERTY() bool ReadPhoto=false;
    UPROPERTY() bool ReadPaper=false;
    UPROPERTY() float ArrowYaw=999;
    UPROPERTY() int32 Seed=19981023;
    UPROPERTY() EPrep Prep=EPrep::Waiting;
    UPROPERTY() bool Entered=false;
    UPROPERTY() bool Forecast=false;
    UPROPERTY() bool Cable=false;
    UPROPERTY() bool Delivered=false;
    UPROPERTY() bool Plates=false;
    UPROPERTY() bool Served=false;
    UPROPERTY() bool Open=false;
    UPROPERTY() bool TV=true;
    UPROPERTY() float SleepTime=0;
    UPROPERTY() float DinnerTime=0;
    UPROPERTY() float GuideDistance=0;
    UPROPERTY() FVector Position=FVector::ZeroVector;
    UPROPERTY() FRotator Look=FRotator::ZeroRotator;
};

UCLASS()
class UHomeOpening : public UActorComponent
{
    GENERATED_BODY()
public:
    void Start(ABroadcastDirector* Owner,bool Resume);
    void Advance(float Dt);
    FString Prompt,Line,Translation;
    float Remaining=0;
    bool Sat=false;
    bool Seated() const {return Facts && Facts->DinnerTime>=5;}
private:
    UPROPERTY() TObjectPtr<UHomeSave> Facts;
    friend struct FFriends;
    friend struct FRitual;
    TSharedPtr<struct FRitual> Ritual;
    void VerifyNight(float Dt);
    double NightStamp=0;
    TArray<double> StormFrames,DeathFrames;
    bool Resuming=false;
    double FilmStart=0, FilmNext=0, ReliefStart=0;
    int FilmFrame=0;
    FKey Release;
    TSet<FString> Observed;
    TSharedPtr<struct FFriends> CastTeam;
    ABroadcastDirector* D=nullptr;
    APlayerController* PC=nullptr;
    TMap<FName,AActor*> Props;
    TMap<FName,FTransform> Base;
    FName Target;
    float Quiet=0,Age=0;
    int Hints=0;
    bool GuideShown=false;
    void Present(float Dt);
    void Focus();
    void Use();
    void Help();
    void Tell(FString Text,FString English=TEXT(""));
    void Save();
    FString Slot() const;
    void Verify(float Dt);
    int Step=0;
    float Delay=0;
    double Stamp=0;
    TArray<double> Times;
};
