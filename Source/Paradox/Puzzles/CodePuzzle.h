#pragma once

#include "CoreMinimal.h"
#include "PuzzleBase.h"
#include "CodePuzzle.generated.h"

/**
 * A puzzle that requires entering a numeric/text code to solve.
 * Used for safes, electronic panels, etc.
 */
UCLASS(Blueprintable)
class PARADOX_API ACodePuzzle : public APuzzleBase
{
	GENERATED_BODY()

public:
	ACodePuzzle();

	virtual bool AttemptSolve_Implementation(const FString& Solution) override;

	/** Get max attempts (0 = unlimited) */
	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	int32 GetMaxAttempts() const { return MaxAttempts; }

	/** Get current attempt count */
	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	int32 GetCurrentAttempts() const { return CurrentAttempts; }

protected:
	/** The correct code/solution */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	FString CorrectCode;

	/** Maximum number of attempts (0 = unlimited) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	int32 MaxAttempts = 0;

	/** Current number of failed attempts */
	UPROPERTY(BlueprintReadOnly, Category = "Puzzle")
	int32 CurrentAttempts = 0;

	/** Whether the code check is case-sensitive */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	bool bCaseSensitive = false;
};
