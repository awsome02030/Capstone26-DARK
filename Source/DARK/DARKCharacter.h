
// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "ItemDatabase.h"
#include "InventoryWidget.h"
#include "RoomSelectWidget.h"
#include "Blueprint/IUserObjectListEntry.h"
#include "Blueprint/UserWidget.h"
#include "TimerManager.h"
#include "GridManager.h"
#include "DARKCharacter.generated.h"

class UInputComponent;
class USkeletalMeshComponent;
class UCameraComponent;
class UInputAction;
class UInputMappingContext;
class UInventoryWidget;
struct FInputActionValue;
class USoundBase;
class UAudioComponent;
class UMaterialInterface;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 *  A basic first person character
 */
UCLASS(abstract)
class ADARKCharacter : public ACharacter
{
    GENERATED_BODY()

    /** Pawn mesh: first person view (arms; seen only by self) */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
    USkeletalMeshComponent* FirstPersonMesh;

    /** First person camera */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
    UCameraComponent* FirstPersonCameraComponent;

protected:

    UPROPERTY(EditDefaultsOnly)
    UInputMappingContext* Mapping;

    /** Jump Input Action */
    UPROPERTY(EditDefaultsOnly)
    UInputAction* JumpAction;

    /** Move Input Action */
    UPROPERTY(EditDefaultsOnly)
    UInputAction* MoveAction;

    UPROPERTY(EditDefaultsOnly)
    class UInputAction* LookAction;

    UPROPERTY(EditDefaultsOnly)
    UInputAction* InteractAction;

    UPROPERTY(EditDefaultsOnly)
    UInputAction* InventoryAction;

    UPROPERTY(EditDefaultsOnly)
    UInputAction* DeviceAction;

    // Testing the Kill with "b"
    UPROPERTY(EditDefaultsOnly)
    UInputAction* DebugKillAction;

    UPROPERTY(EditDefaultsOnly)
    UInputAction* SprintAction;

    UPROPERTY(EditDefaultsOnly)
    UInputAction* PauseAction;

    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<UUserWidget> InteractWidgetClass;

    UFUNCTION(BlueprintImplementableEvent, Category = "UI|Interaction")
    void UpdateInteractPrompt(UUserWidget* Widget, bool bShowPrompt);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
    TObjectPtr<USoundBase> ItemPickupSound;

    UPROPERTY(BlueprintReadWrite, Category = "UI")
    bool bHideInteractPrompt = false;

    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<UUserWidget> PauseMenuClass;

    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<UUserWidget> HUDWidgetClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UInventoryWidget> InventoryWidgetClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> DeviceWidgetClass;

    UPROPERTY()
    UUserWidget* DeviceWidget = nullptr;

    UPROPERTY()
    UUserWidget* HUDWidget = nullptr;

    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<URoomSelectWidget> RoomSelectWidgetClass;

    UPROPERTY(EditDefaultsOnly)
    UItemDatabase* ItemDatabase;

    UPROPERTY(EditDefaultsOnly, Category = "Device")
    TSubclassOf<AActor> HandheldClass;

    UPROPERTY()
    AActor* HandheldActor = nullptr;

    UPROPERTY()
    UUserWidget* InteractWidget = nullptr;

    UPROPERTY()
    UUserWidget* PauseMenuWidget = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
    USoundBase* OxygenPickupSound;

    UPROPERTY()
    URoomSelectWidget* RoomSelectWidget = nullptr;

    UPROPERTY(EditAnywhere, Category = "Device")
    FRotator HandheldRotation = FRotator(0.f, 0.f, 0.f);

    UPROPERTY(EditAnywhere, Category = "Device")
    float DeviceAnimDuration = 0.3f;

    UPROPERTY(EditAnywhere, Category = "Device")
    FVector DeviceStartOffset = FVector(-55.f, -10.f, -40.f);

    UPROPERTY(EditAnywhere, Category = "Device")
    FVector DeviceTargetOffset = FVector(30.f, 12.f, -15.f);

    UPROPERTY(EditAnywhere, Category = "Device")
    FRotator DeviceStartRotation = FRotator(20.f, -30.f, -18.f);

    UPROPERTY(EditAnywhere, Category = "Device")
    FRotator DeviceTargetRotation = FRotator(0.f, 0.f, 0.f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Device")
    bool bDeviceOpen = false;

    FTimerHandle OxygenTimerHandle;

    float DeviceAnimTime = 0.f;
    bool bDeviceAnimating = false;
    bool bDeviceOpening = false;
    bool bIsPaused = false;
    bool bDeathInputLocked = false;

    FTimerHandle DeviceWidgetDelayHandle;

    void ShowDeviceWidgetDelayed();

    void SpawnAndAttachHandheld();
    void CloseDeviceMenuImmediately();

    // Added audio for low oxygen sound like alarm
    UPROPERTY(EditDefaultsOnly, Category = "Audio")
    USoundBase* LowOxygenSound;

    UPROPERTY()
    UAudioComponent* LowOxygenAudioComponent = nullptr;

    UPROPERTY(EditDefaultsOnly, Category = "Audio")
    float LowOxygenThreshold = 20.f;

public:
    ADARKCharacter();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
    float LookSensitivity = 1.0f;

    UFUNCTION(BlueprintCallable, Category = "Settings")
    void SetLookSensitivity(float NewSensitivity);

    virtual void Tick(float DeltaTime) override;

    FVector InteractVectorEnd;
    TArray<FItemData> Inventory;

    UPROPERTY()
    UInventoryWidget* InventoryWidget = nullptr;

    UPROPERTY(BlueprintReadOnly)
    int Oxygen = 100;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
    float MaxHealth = 100.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
    float Health;

    void TakeDamagePlayer(float DamageAmount);

    UFUNCTION(BlueprintCallable)
    void Die();

    UFUNCTION(BlueprintImplementableEvent, Category = "Audio")
    void PlayOxygenDeathSound();

    UFUNCTION(BlueprintImplementableEvent)
    void OnPlayerRespawned();

    UFUNCTION(BlueprintCallable)
    void Respawn();

    UFUNCTION(BlueprintImplementableEvent, Category = "Player")
    void OnPlayerResetStarted();

    UFUNCTION(BlueprintCallable, Category = "UI")
    void TogglePauseMenu();

    UFUNCTION(BlueprintCallable, Category = "UI")
    void ClosePauseMenu();

    UFUNCTION(BlueprintCallable, Category = "UI")
    void ToggleDevice();

    UFUNCTION(BlueprintCallable, Category = "UI")
    void ToggleInventory();

    UFUNCTION(BlueprintCallable)
    void SprintChange();

    void ShowRoomSelectWidget(const TArray<FRoomData>& Choices);

    UFUNCTION()
    void OnRoomChosen(int32 ChosenIndex);

    FVector SpawnLocation;
    AGridManager* GridManagerRef = nullptr;

    void UpdateLowOxygenAudio();

    UFUNCTION(BlueprintCallable, Category = "Health")
    void ReduceOxygen(int Amount);

    UFUNCTION(BlueprintCallable)
    void ChangeOxygenRate(float rate);

    UFUNCTION(BlueprintCallable, Category = "Oxygen")
    void RestoreFullOxygen();

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Oxygen")
    bool bLethalGasActive = false;

    UPROPERTY(BlueprintReadWrite, Category = "UI")
    bool bIsInDeathZone = false;

    UPROPERTY(BlueprintReadWrite)
    float OxygenDrainMultiplier = 1.0f;

    UPROPERTY(BlueprintReadWrite)
    bool HasAudioTape = false;

    UPROPERTY(BlueprintReadOnly, Category = "Audio Logs")
    TArray<FName> CollectedAudioLogs;

    UPROPERTY(BlueprintReadWrite)
    int sprint = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Outline")
    UMaterialInterface* Outline;

    UPROPERTY(Transient)
    TObjectPtr<AActor> LastHitObject = nullptr;

    UPROPERTY(BlueprintReadWrite)
    bool vialSolved = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    bool isPlayer = false;

protected:
    void BeginPlay();

    /** Called from Input Actions for movement input */
    void MoveInput(const FInputActionValue& Value);

    /** Called from Input Actions for looking input */
    void LookInput(const FInputActionValue& Value);

    /** Handles aim inputs from either controls or UI interfaces */
    UFUNCTION(BlueprintCallable, Category = "Input")
    virtual void DoAim(float Yaw, float Pitch);

    /** Handles move inputs from either controls or UI interfaces */
    UFUNCTION(BlueprintCallable, Category = "Input")
    virtual void DoMove(float Right, float Forward);

    /** Handles jump start inputs from either controls or UI interfaces */
    UFUNCTION(BlueprintCallable, Category = "Input")
    virtual void DoJumpStart();

    /** Handles jump end inputs from either controls or UI interfaces */
    UFUNCTION(BlueprintCallable, Category = "Input")
    virtual void DoJumpEnd();

    bool PerformInteractTrace(FHitResult& OutHit, float TraceDistance = 1000.f) const;

    void Interact();
    void InteractCheck();
    void RemoveItem(const FItemData& data);
    void OxygenCountdown();

    FHitResult InteractHitResult;

protected:
    /** Set up input action bindings */
    virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;

public:
    /** Returns the first person mesh **/
    USkeletalMeshComponent* GetFirstPersonMesh() const { return FirstPersonMesh; }

    /** Returns first person camera component **/
    UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; }
};
