#pragma once

#include "CoreMinimal.h"
#include "PuzzleBase.h"
#include "ItemPuzzle.generated.h"

/**
 * A puzzle that requires a specific inventory item to solve.
 * Used for locked doors, mechanisms needing a key, etc.
 */
UCLASS(Blueprintable)
class PARADOX_API AItemPuzzle : public APuzzleBase
{
	GENERATED_BODY()

public:
	AItemPuzzle();

	virtual void Interact_Implementation(class AParadoxCharacter* Character) override;

protected:
	/** The item ID required to solve this puzzle */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	FName RequiredItemID;

	/** Whether to consume the item when used */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	bool bConsumeItem = true;

	/** Message shown when player doesn't have the required item */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	FString MissingItemMessage = TEXT("Ai nevoie de un obiect specific.");
};
