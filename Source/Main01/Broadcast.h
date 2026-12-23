#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "GameFramework/SaveGame.h"
#include "GameFramework/PlayerController.h"
#include "Broadcast.generated.h"

class UAudioComponent;
class USoundWave;
class UStaticMeshComponent;
class UCameraComponent;

USTRUCT(BlueprintType)
struct FBroadcastBinding
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere) TObjectPtr<AActor> Target;
    UPROPERTY(EditAnywhere) FName Role;
    UPROPERTY(EditAnywhere,meta=(ClampMin="0")) float Reach = 200;
    UPROPERTY(EditAnywhere) FName Circuit;
    UPROPERTY(EditAnywhere) TObjectPtr<UMaterialInterface> Alternate;
};

UCLASS(ClassGroup=(Apartment),meta=(BlueprintSpawnableComponent))
class UApartmentAction : public UActorComponent
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere) FName Role;
    UPROPERTY(EditAnywhere) float Reach = 200;
    UPROPERTY(EditAnywhere) FName Circuit;
    static UApartmentAction* Trace(APlayerController* PC, float MaxDistance);
};

USTRUCT(BlueprintType)
struct FRealityVariant
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere) bool bPresent = true;
    UPROPERTY(EditAnywhere) TObjectPtr<UMaterialInterface> Surface;
};

enum class ESight { Outside, Occluded, Visible, Unknown };

UCLASS(ClassGroup=(Apartment),meta=(BlueprintSpawnableComponent))
class URealityGate : public UActorComponent
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere) TArray<FRealityVariant> Variants;
    UPROPERTY(EditAnywhere) float Cooldown = .65f;
    UPROPERTY(EditAnywhere) float BlindInterval = .3f;
    UPROPERTY(EditAnywhere) float MaxChangeDistance = 1600;
    UPROPERTY(EditAnywhere) int32 MaterialSlot = 0;
    TArray<TWeakObjectPtr<UStaticMeshComponent>> OpaqueBoxes;
    int32 Current = INDEX_NONE;
    float BlindTime = 0;
    float LastChange = -100;
    ESight Classify(APlayerController* PC) const;
    bool Ready(APlayerController* PC, int32 Next, float Dt);
    void Commit(int32 Next);
};

UCLASS()
class UBroadcastSave : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY() int32 Stage = 0;
    UPROPERTY() int32 Channel = 1;
    UPROPERTY() bool bPower = false;
    UPROPERTY() bool bOpen = false;
    UPROPERTY() bool bRadio = false;
    UPROPERTY() bool bKitchen = false;
    UPROPERTY() TSet<FName> Off;
};

UCLASS()
class UReceiverSettings : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY() int32 Sensitivity=10;
    UPROPERTY() int32 Fov=86;
    UPROPERTY() bool Smooth=false;
    UPROPERTY() bool Reduced=false;
    UPROPERTY() int32 Master=85;
    UPROPERTY() int32 Ambience=85;
    UPROPERTY() int32 Effects=90;
    UPROPERTY() int32 Scares=75;
    UPROPERTY() int32 Dialogue=95;
    UPROPERTY() bool Dense=true;
    UPROPERTY() bool Shadows=true;
    UPROPERTY() bool Detail=true;
    UPROPERTY() bool Subtitles=true;
    UPROPERTY() int32 Picture=0;
    UPROPERTY() int32 Jitter=100;
    UPROPERTY() int32 Warp=100;
    UPROPERTY() int32 Fringe=100;
    UPROPERTY() int32 Interference=100;
    float Gain(bool Bed=false,bool Voice=false) const
    {
        return .0001f*Master*(Voice?Dialogue:(Bed?Ambience:Effects));
    }
};

UCLASS()
class AReceiverController : public APlayerController
{
    GENERATED_BODY()
public:
    FVector2D Pending=FVector2D::ZeroVector;
    TArray<FKey> MenuKeys;
    virtual bool InputKey(const FInputKeyEventArgs& Event) override;
};

UCLASS()
class ABroadcastMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ABroadcastMode();
};

UCLASS()
class AApartmentVisitor : public ACharacter
{
    GENERATED_BODY()
public:
    AApartmentVisitor();
    FVector2D Tail=FVector2D::ZeroVector;
    UPROPERTY() TObjectPtr<UCameraComponent> Eye;
    virtual void Tick(float Dt) override;
};

UCLASS()
class ABroadcastHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};

UCLASS()
class ABroadcastDirector : public AActor
{
    GENERATED_BODY()
public:
    ABroadcastDirector();
    UPROPERTY(EditInstanceOnly) TArray<FBroadcastBinding> Bindings;
    UPROPERTY(EditInstanceOnly) TArray<TObjectPtr<UMaterialInterface>> Feeds;
    UPROPERTY(EditInstanceOnly) TMap<FName,TObjectPtr<USoundWave>> Sounds;
    UPROPERTY(EditAnywhere) float MaxReach = 270;
    UPROPERTY(EditAnywhere) float DoorDuration = .85f;
    UPROPERTY(EditAnywhere) FString AccessCode = TEXT("2310");

    virtual void BeginPlay() override;
    virtual void Tick(float Dt) override;
    bool Busy() const { return Inspecting || bCode || Title || Menu || Restart || (Settings && State && State->Stage==5); }
    FString Objective() const;
    FString Prompt() const;
    FString InspectText, Notice, Digits;
    float NoticeTime = 0;
    bool bCode = false;
    UPROPERTY() TObjectPtr<UBroadcastSave> State;
    UPROPERTY() TObjectPtr<UApartmentAction> Focus;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Inspecting;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Preview;
    UPROPERTY() TObjectPtr<UAudioComponent> Hiss;

private:
    friend class ABroadcastHUD;
    friend class AApartmentVisitor;
    friend class UHomeOpening;
    friend struct FFriends;
    friend struct FRitual;
    friend struct FHorror;
    friend struct FLineStory;
    friend struct FAwakening;
    float RoomGain=1;
    bool Outage=false;
    UPROPERTY() TObjectPtr<class UHomeOpening> Home;
    UPROPERTY() TObjectPtr<UReceiverSettings> Settings;
    bool Title=false, Menu=false;
    friend struct FEnding;
    bool FinalRoute=false;
    bool WakeRoute=false;
    float Fade=0, Roll=0, Lift=0, Finish=0, Feedback=0;
    int32 Row=0;
    void MenuInput(FKey Key);
    void SetMenu(bool Open);
    void ApplySettings();
    // The camera blendable owns this instance. Keep the unversioned map layout intact.
    class UMaterialInstanceDynamic* Signal=nullptr;
    void ApplyPicture();
    void LightStudy(int Index);
    void InitStorm();
    void Weather(float Dt);
    void Tune();
    FString SettingsSlot() const;
    struct FLayer { UAudioComponent* Audio; float Gain; FName Id; };
    struct FPiece { AActor* Actor; FTransform Home; int Kind; };
    TArray<FLayer> Layers;
    TArray<FPiece> Pieces;
    TArray<class UPointLightComponent*> Flashes;
    TArray<TPair<TWeakObjectPtr<UAudioComponent>,float>> OneShots;
    bool LineQuiet=false;
    float StormTime=0, Strike=6, Thunder=-1, Flash=0, Duck=0, Foot=0, Delay=0;
    bool NearStrike=false, LeftFoot=false, Restart=false;
    FString RunMode;
    TArray<double> RouteTimes;
    double LastFrame=0;
    int32 FlashFrames=0;
    double FlashMax=0, ChangeMax=0, TransitionUntil=0;

    TMap<FName,AActor*> Objects;
    TMap<FName,URealityGate*> Gates;
    TMap<AActor*,FLinearColor> Colors;
    FTransform Closed;
    float DoorAlpha = 0;
    bool bArmed = false;
    bool bReloading = false;
    bool bInsideHall = false;
    bool bTest = false;
    double WorkUS = 0;
    double TotalUS = 0;
    float InspectAngle = 0;
    void SetDoor(float Alpha);
    bool DoorSafe(float Next) const;
    void Say(const FString& Text);
    void Sound(FName Key, AActor* At, float Gain = .7f);
    void Circuit();
    void Observe(float Dt);
    void Inspect(AActor* Target, const FString& Caption);
    void PutBack();
    void Input(FKey Key);
    void Use();
    void Checkpoint();
    void ReloadPuzzle(bool bResume);
    void Configure();
    void Test(float Dt);
    void Check(bool Good, const FString& What);
    void Aim(FName Role, FVector Position, float Height);
    void Capture(const FString& Name);
    int32 TestStep = 0;
    int32 Errors = 0;
    int32 Samples = 0;
    float Wait = 0;
    double StartSample = 0;
    TArray<double> Frames;
    TArray<double> GpuFrames;
};
