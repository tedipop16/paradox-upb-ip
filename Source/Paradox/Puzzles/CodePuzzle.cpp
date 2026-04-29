#include "CodePuzzle.h"
#include "Kismet/GameplayStatics.h"

ACodePuzzle::ACodePuzzle()
{
	InteractionPrompt = TEXT("Apasa [E] pentru a introduce codul");
}

bool ACodePuzzle::AttemptSolve_Implementation(const FString& Solution)
{
	if (bIsSolved) return true;

	bool bCorrect = bCaseSensitive ? 
		(Solution == CorrectCode) : 
		Solution.Equals(CorrectCode, ESearchCase::IgnoreCase);

	if (bCorrect)
	{
		OnSolved();
		return true;
	}

	CurrentAttempts++;
	if (FailSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, FailSound, GetActorLocation());
	}
	if (MaxAttempts > 0 && CurrentAttempts >= MaxAttempts)
	{
		bCanInteract = false;
		ClosePuzzleUI();
	}
	return false;
}
