#include "ReadableDocument.h"
#include "../Player/ParadoxCharacter.h"
#include "Blueprint/UserWidget.h"

AReadableDocument::AReadableDocument()
{
	InteractionPrompt = TEXT("Apasa [E] pentru a citi");
}

void AReadableDocument::Interact_Implementation(AParadoxCharacter* Character)
{
	if (!Character) return;
	ReadingCharacter = Character;

	if (DocumentWidgetClass)
	{
		ActiveDocWidget = CreateWidget<UUserWidget>(GetWorld(), DocumentWidgetClass);
		if (ActiveDocWidget)
		{
			ActiveDocWidget->AddToViewport(100);

			if (APlayerController* PC = Cast<APlayerController>(Character->GetController()))
			{
				FInputModeGameAndUI InputMode;
				InputMode.SetWidgetToFocus(ActiveDocWidget->TakeWidget());
				InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
				PC->SetInputMode(InputMode);
				PC->bShowMouseCursor = true;
			}
		}
	}
}

void AReadableDocument::CloseDocument()
{
	if (ActiveDocWidget)
	{
		ActiveDocWidget->RemoveFromParent();
		ActiveDocWidget = nullptr;
	}

	if (ReadingCharacter)
	{
		if (APlayerController* PC = Cast<APlayerController>(ReadingCharacter->GetController()))
		{
			PC->SetInputMode(FInputModeGameOnly());
			PC->bShowMouseCursor = false;
		}
	}
}
