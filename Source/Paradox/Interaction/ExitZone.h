#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ExitZone.generated.h"

class UBoxComponent;

/**
 * Trigger zone that ends the level when the player enters it.
 * Place this at the exit of each escape room.
 */
UCLASS(Blueprintable)
class PARADOX_API AExitZone : public AActor
{
	GENERATED_BODY()

public:
	AExitZone();

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	/** Trigger volume */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* TriggerBox;

	/** Whether exit is currently unlocked */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Exit")
	bool bIsUnlocked = false;

	/** Visual mesh (e.g., a door frame) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UStaticMeshComponent* DoorMesh;

public:
	/** Unlock the exit (call when all puzzles are solved) */
	UFUNCTION(BlueprintCallable, Category = "Exit")
	void UnlockExit();

	/** Lock the exit */
	UFUNCTION(BlueprintCallable, Category = "Exit")
	void LockExit() { bIsUnlocked = false; }
};
