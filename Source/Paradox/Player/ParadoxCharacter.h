#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ParadoxCharacter.generated.h"

class UInventoryComponent;
class AInteractableObject;
class UParadoxHUDWidget;

UCLASS()
class PARADOX_API AParadoxCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AParadoxCharacter();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	// First Person Camera Component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	class UCameraComponent* FirstPersonCameraComponent;

	// Inventory Component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	UInventoryComponent* InventoryComponent;

	// Timer logic
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	float TimeRemainingSeconds = 3600.0f; // 60 minutes

	// Interaction settings
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction")
	float InteractionRange = 500.0f;

	// Game Over widget class
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UI")
	TSubclassOf<class UUserWidget> GameOverWidgetClass;

	// Victory widget class
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UI")
	TSubclassOf<class UUserWidget> VictoryWidgetClass;

	// Pause menu widget class
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UI")
	TSubclassOf<class UUserWidget> PauseMenuWidgetClass;

	// Hints tracking
	UPROPERTY(BlueprintReadOnly, Category = "Game")
	int32 HintsUsed = 0;

	// Input functions
	void MoveForward(float Value);
	void MoveRight(float Value);
	void OnPausePressed();

	// Interaction
	void PerformInteractionTrace();
	void OnInteractPressed();

	// Currently looked-at interactable
	UPROPERTY()
	AInteractableObject* CurrentInteractable;

	// HUD widget reference
	UPROPERTY()
	UParadoxHUDWidget* HUDWidget;

	// Whether the game has ended
	bool bGameEnded = false;

public:
	float GetTimeRemaining() const { return TimeRemainingSeconds; }
	UInventoryComponent* GetInventoryComponent() const { return InventoryComponent; }
	int32 GetHintsUsed() const { return HintsUsed; }

	UFUNCTION(BlueprintCallable, Category = "Game")
	void UseHint() { HintsUsed++; }

	UFUNCTION(BlueprintCallable, Category = "Game")
	void TriggerVictory();

	// Event that can be caught in blueprint when timer hits 0
	UFUNCTION(BlueprintImplementableEvent, Category = "Game")
	void OnTimeExpired();

	// Show game over screen
	UFUNCTION(BlueprintCallable, Category = "Game")
	void ShowGameOver();
};
