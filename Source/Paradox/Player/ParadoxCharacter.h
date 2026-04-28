#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ParadoxCharacter.generated.h"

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

	// Timer logic
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	float TimeRemainingSeconds = 3600.0f; // 60 minutes

	// Input functions for classic input
	void MoveForward(float Value);
	void MoveRight(float Value);
	void TurnAtRate(float Rate);
	void LookUpAtRate(float Rate);

public:
	float GetTimeRemaining() const { return TimeRemainingSeconds; }

	// Event that can be caught in blueprint when timer hits 0
	UFUNCTION(BlueprintImplementableEvent, Category = "Game")
	void OnTimeExpired();
};
