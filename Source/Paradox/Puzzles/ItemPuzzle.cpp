#include "ItemPuzzle.h"
#include "../Player/ParadoxCharacter.h"
#include "../Inventory/InventoryComponent.h"

AItemPuzzle::AItemPuzzle()
{
	InteractionPrompt = TEXT("Apasa [E] pentru a folosi obiectul");
}

void AItemPuzzle::Interact_Implementation(AParadoxCharacter* Character)
{
	if (bIsSolved || !Character) return;

	UInventoryComponent* Inv = Character->GetInventoryComponent();
	if (!Inv) return;

	if (Inv->HasItem(RequiredItemID))
	{
		if (bConsumeItem)
		{
			Inv->RemoveItem(RequiredItemID);
		}
		OnSolved();
	}
	else
	{
		// Could show a message that the item is missing
		InteractionPrompt = MissingItemMessage;
	}
}
