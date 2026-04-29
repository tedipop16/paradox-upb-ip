#pragma once

#include "CoreMinimal.h"
#include "../Interaction/InteractableObject.h"
#include "PuzzleBase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPuzzleSolved, APuzzleBase*, Puzzle);

/**
 * Base class for all puzzles in Paradox.
 * Interacting opens a puzzle UI. Override to create specific puzzle types.
 */
UCLASS(Abstract, Blueprintable)
class PARADOX_API APuzzleBase : public AInteractableObject
{
	GENERATED_BODY()

public:
	APuzzleBase();

	virtual void Interact_Implementation(class AParadoxCharacter* Character) override;

	/** Check if the puzzle has been solved */
	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	bool IsSolved() const { return bIsSolved; }

	/** Attempt to solve the puzzle (called from UI or gameplay) */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Puzzle")
	bool AttemptSolve(const FString& Solution);
	virtual bool AttemptSolve_Implementation(const FString& Solution);

	/** Close the puzzle UI */
	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	void ClosePuzzleUI();

	/** Event fired when puzzle is solved */
	UPROPERTY(BlueprintAssignable, Category = "Puzzle")
	FOnPuzzleSolved OnPuzzleSolved;

protected:
	/** Whether this puzzle has been solved */
	UPROPERTY(BlueprintReadOnly, Category = "Puzzle")
	bool bIsSolved = false;

	/** The widget class to spawn for this puzzle's UI */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	TSubclassOf<class UUserWidget> PuzzleWidgetClass;

	/** Reference to the spawned puzzle widget */
	UPROPERTY(BlueprintReadOnly, Category = "Puzzle")
	class UUserWidget* ActivePuzzleWidget;

	/** Sound to play on successful solve */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	class USoundBase* SolveSound;

	/** Sound to play on failed attempt */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	class USoundBase* FailSound;

	/** Called when puzzle is solved - override for custom behavior */
	UFUNCTION(BlueprintNativeEvent, Category = "Puzzle")
	void OnSolved();
	virtual void OnSolved_Implementation();

	/** Reference to the character currently interacting */
	UPROPERTY(BlueprintReadOnly, Category = "Puzzle")
	class AParadoxCharacter* InteractingCharacter;
};
