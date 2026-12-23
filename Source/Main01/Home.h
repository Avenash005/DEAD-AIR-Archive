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

UENUM()
enum class ERespite : uint8 { Locks, Retreat, Explore, Chair, Distress, Listen, Water, Calm, Office };

USTRUCT()
struct FEchoSave
{
    GENERATED_BODY()
    UPROPERTY() ERespite Stage=ERespite::Locks;
    UPROPERTY() double Time=0;
    UPROPERTY() double Clock=0;
    UPROPERTY() double Next=14;
    UPROPERTY() double Moderate=38;
    UPROPERTY() double Major=92;
    UPROPERTY() double LastBark=-100;
    UPROPERTY() int32 Barks=0;
    UPROPERTY() int32 Seed=0;
    UPROPERTY() int32 Stream=0;
    UPROPERTY() float Tension=0;
    UPROPERTY() FName Active;
    UPROPERTY() FName Recent;
    UPROPERTY() FName Older;
    UPROPERTY() double Playing=0;
    UPROPERTY() double Stare=0;
    UPROPERTY() FVector Origin=FVector::ZeroVector;
    UPROPERTY() FVector Destination=FVector::ZeroVector;
    UPROPERTY() TMap<FName,double> Until;
    UPROPERTY() TMap<FName,int32> Counts;
    UPROPERTY() TMap<FName,FTransform> Moved;
    UPROPERTY() FVector Mani=FVector(101,203,0);
    UPROPERTY() FVector Selva=FVector(56,319,0);
    UPROPERTY() FVector Interest=FVector::ZeroVector;
    UPROPERTY() double ListenUntil=0;
    UPROPERTY() double Nearby=0;
    UPROPERTY() double HintAt=21;
    UPROPERTY() int32 Hints=0;
    UPROPERTY() bool HasWater=false;
    UPROPERTY() bool GaveWater=false;
    UPROPERTY() bool Screamed=false;
    UPROPERTY() bool SawChair=false;
    UPROPERTY() bool WindowStartle=false;
};

UENUM()
enum class ELineBeat : uint8
{
    Available, Lift, Connect, Speak, Visit, Payment, Pocket, Cut, Search, Missing, Drawer, Return, Grief, Ready, Fit, Power
};

USTRUCT()
struct FLineSave
{
    GENERATED_BODY()
    UPROPERTY() ELineBeat Beat=ELineBeat::Available;
    UPROPERTY() double Time=0;
    UPROPERTY() bool Shown=false;
    UPROPERTY() bool Empty=false;
    UPROPERTY() bool Silent=false;
    UPROPERTY() bool ReadBoth=false;
    UPROPERTY() int32 Hint=0;
    UPROPERTY() double Reminder=15;
};

UENUM()
enum class EWake : uint8
{
    Relief, Signal, Prediction, Recognition, Door, Rise, Landing, Look, Whisper,
    Crossing, Reach, Turn, Attack, Struggle, Black, Return, Drop, Question, Still
};

USTRUCT()
struct FWakeSave
{
    GENERATED_BODY()
    UPROPERTY() EWake Beat=EWake::Relief;
    UPROPERTY() double Time=0;
    UPROPERTY() double Seen=0;
    UPROPERTY() FVector Origin=FVector::ZeroVector;
    UPROPERTY() FRotator Direction=FRotator::ZeroRotator;
};

UENUM()
enum class EFinalBeat : uint8
{
    Recovery, Blackout, Reveal, Alone, Rattle, Opening, Threshold, Slam, Silence,
    Encounter, Extinguished, Flight, Street, Balcony, Departure, Snow, EndTitle, Credits
};

USTRUCT()
struct FFinalSave
{
    GENERATED_BODY()
    UPROPERTY() EFinalBeat Beat=EFinalBeat::Recovery;
    UPROPERTY() double Time=0;
    UPROPERTY() double Seen=0;
    UPROPERTY() float Ignition=0;
    UPROPERTY() bool Complete=false;
    UPROPERTY() FVector Origin=FVector::ZeroVector;
    UPROPERTY() FRotator Direction=FRotator::ZeroRotator;
};

UCLASS()
class UHomeSave : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY() FEchoSave Echo;
    UPROPERTY() FFinalSave Final;
    UPROPERTY() FWakeSave Wake;
    UPROPERTY() FLineSave WireStory;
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
    EFinalBeat EndingBeat() const {return Facts?Facts->Final.Beat:EFinalBeat::Recovery;}
    double EndingTime() const {return Facts?Facts->Final.Time:0;}
    bool Stationary() const;
    const FString& DebugText() const {return EchoDebug;}
    bool Seated() const {return Facts && Facts->DinnerTime>=5;}
private:
    UPROPERTY() TObjectPtr<UHomeSave> Facts;
    friend struct FFriends;
    friend struct FRitual;
    friend struct FHorror;
    friend struct FLineStory;
    friend struct FAwakening;
    friend struct FEnding;
    TSharedPtr<struct FEnding> Ending;
    TArray<double> FinalFrames,StreetFrames;
    bool VerifyEnding(float Dt);
    void FilmEnding();
    TSharedPtr<struct FAwakening> Wake;
    bool VerifyWake(float Dt);
    TArray<double> BeforeWake,PredictionFrames,AwakeFrames,AttackFrames,WakeFrames;
    TSharedPtr<struct FLineStory> Call;
    bool VerifyLine(float Dt);
    TSharedPtr<struct FHorror> Horror;
    bool VerifyEcho(float Dt);
    TArray<double> EchoFrames,CallFrames,SearchFrames,ReturnFrames;
    int LineLeg=0;
    double LegTime=0;
    int EchoCase=0;
    double EchoDelay=0;
    FString EchoDebug;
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
    UPROPERTY() TArray<TObjectPtr<class UMaterialInstanceDynamic>> Masonry;
    UPROPERTY() TObjectPtr<class UMaterialInstanceDynamic> ArunMat;
    UPROPERTY() TObjectPtr<class UStaticMeshComponent> Portal;
    UPROPERTY() TObjectPtr<class UStaticMeshComponent> LivingGlass;
    int LastStage=-1,ReviewLines=0,CostCase=-1;
    void StartSignal();
    void UpdateSignal();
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
