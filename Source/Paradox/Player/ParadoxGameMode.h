#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ParadoxGameMode.generated.h"

UCLASS()
class PARADOX_API AParadoxGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	AParadoxGameMode();

	/** Get the number of puzzles solved in this level */
	UFUNCTION(BlueprintCallable, Category = "Game")
	int32 GetPuzzlesSolved() const { return PuzzlesSolved; }

	/** Called when a puzzle is solved */
	UFUNCTION(BlueprintCallable, Category = "Game")
	void OnPuzzleSolved();

	/** Get total puzzles required to complete level */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	int32 TotalPuzzlesRequired = 1;

protected:
	UPROPERTY(BlueprintReadOnly, Category = "Game")
	int32 PuzzlesSolved = 0;
};
