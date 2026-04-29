#include "ParadoxGameMode.h"
#include "ParadoxCharacter.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"

AParadoxGameMode::AParadoxGameMode()
{
	// Set default pawn class to our custom character
	DefaultPawnClass = AParadoxCharacter::StaticClass();
}

void AParadoxGameMode::OnPuzzleSolved()
{
	PuzzlesSolved++;

	// Check if all puzzles solved - trigger victory
	if (PuzzlesSolved >= TotalPuzzlesRequired)
	{
		AParadoxCharacter* PlayerChar = Cast<AParadoxCharacter>(
			UGameplayStatics::GetPlayerCharacter(this, 0));
		if (PlayerChar)
		{
			PlayerChar->TriggerVictory();
		}
	}
}
