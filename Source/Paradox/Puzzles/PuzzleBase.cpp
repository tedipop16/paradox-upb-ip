#include "PuzzleBase.h"
#include "../Player/ParadoxCharacter.h"
#include "../Player/ParadoxGameMode.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"

APuzzleBase::APuzzleBase()
{
	InteractionPrompt = TEXT("Apasa [E] pentru a examina");
}

void APuzzleBase::Interact_Implementation(AParadoxCharacter* Character)
{
	if (bIsSolved || !Character) return;

	InteractingCharacter = Character;

	// Show puzzle UI
	if (PuzzleWidgetClass)
	{
		ActivePuzzleWidget = CreateWidget<UUserWidget>(GetWorld(), PuzzleWidgetClass);
		if (ActivePuzzleWidget)
		{
			ActivePuzzleWidget->AddToViewport(100);

			// Switch to UI input mode
			if (APlayerController* PC = Cast<APlayerController>(Character->GetController()))
			{
				FInputModeGameAndUI InputMode;
				InputMode.SetWidgetToFocus(ActivePuzzleWidget->TakeWidget());
				InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
				PC->SetInputMode(InputMode);
				PC->bShowMouseCursor = true;
			}
		}
	}
}

bool APuzzleBase::AttemptSolve_Implementation(const FString& Solution)
{
	// Override in subclasses
	return false;
}

void APuzzleBase::ClosePuzzleUI()
{
	if (ActivePuzzleWidget)
	{
		ActivePuzzleWidget->RemoveFromParent();
		ActivePuzzleWidget = nullptr;
	}

	// Return to game input mode
	if (InteractingCharacter)
	{
		if (APlayerController* PC = Cast<APlayerController>(InteractingCharacter->GetController()))
		{
			PC->SetInputMode(FInputModeGameOnly());
			PC->bShowMouseCursor = false;
		}
	}
}

void APuzzleBase::OnSolved_Implementation()
{
	bIsSolved = true;
	bCanInteract = false;
	InteractionPrompt = TEXT("Rezolvat");

	if (SolveSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, SolveSound, GetActorLocation());
	}

	OnPuzzleSolved.Broadcast(this);

	// Notify GameMode
	if (UWorld* World = GetWorld())
	{
		if (AParadoxGameMode* GM = Cast<AParadoxGameMode>(World->GetAuthGameMode()))
		{
			GM->OnPuzzleSolved();
		}
	}

	ClosePuzzleUI();
}
