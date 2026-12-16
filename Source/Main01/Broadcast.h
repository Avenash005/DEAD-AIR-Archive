#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "GameFramework/SaveGame.h"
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
    bool Busy() const { return Inspecting || bCode; }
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
