#pragma once

#include "CoreMinimal.h"
#include "../Interaction/InteractableObject.h"
#include "PuzzleDoor.generated.h"

/**
 * A door that opens when its linked puzzle is solved.
 * Can be connected to any APuzzleBase via OnPuzzleSolved delegate.
 */
UCLASS(Blueprintable)
class PARADOX_API APuzzleDoor : public AInteractableObject
{
	GENERATED_BODY()

public:
	APuzzleDoor();

	virtual void Interact_Implementation(class AParadoxCharacter* Character) override;

	/** Open the door (called when puzzle is solved) */
	UFUNCTION(BlueprintCallable, Category = "Door")
	void OpenDoor();

	/** Close the door */
	UFUNCTION(BlueprintCallable, Category = "Door")
	void CloseDoor();

	UFUNCTION(BlueprintCallable, Category = "Door")
	bool IsOpen() const { return bIsOpen; }

protected:
	/** Whether the door is currently open */
	UPROPERTY(BlueprintReadOnly, Category = "Door")
	bool bIsOpen = false;

	/** The collision component that blocks player movement */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UBoxComponent* BlockingVolume;

	/** Message shown when door is locked */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	FString LockedMessage = TEXT("Usa este blocata.");

	/** Open offset for the door mesh (relative movement when opening) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	FVector OpenOffset = FVector(0.f, 0.f, 300.f);

	/** Sound when door opens */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	class USoundBase* OpenSound;

	/** Original location for resetting */
	FVector OriginalMeshLocation;

	virtual void BeginPlay() override;
};
