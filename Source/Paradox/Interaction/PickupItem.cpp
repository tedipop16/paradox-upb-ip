#include "PickupItem.h"
#include "../Player/ParadoxCharacter.h"
#include "Kismet/GameplayStatics.h"

APickupItem::APickupItem()
{
	InteractionPrompt = TEXT("Apasa [E] pentru a ridica");
}

void APickupItem::Interact_Implementation(AParadoxCharacter* Character)
{
	if (!Character) return;

	UInventoryComponent* Inventory = Character->GetInventoryComponent();
	if (Inventory && Inventory->AddItem(ItemData))
	{
		// Play pickup sound
		if (PickupSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this, PickupSound, GetActorLocation());
		}

		if (bDestroyOnPickup)
		{
			Destroy();
		}
	}
}
