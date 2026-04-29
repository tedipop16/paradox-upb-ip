#pragma once

#include "CoreMinimal.h"
#include "InteractableObject.h"
#include "../Inventory/InventoryComponent.h"
#include "PickupItem.generated.h"

/**
 * An interactable object that can be picked up and added to the player's inventory.
 */
UCLASS(Blueprintable)
class PARADOX_API APickupItem : public AInteractableObject
{
	GENERATED_BODY()

public:
	APickupItem();

	virtual void Interact_Implementation(class AParadoxCharacter* Character) override;

protected:
	/** The item data for this pickup */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FInventoryItemData ItemData;

	/** Sound to play when picked up */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	class USoundBase* PickupSound;

	/** Whether to destroy after pickup */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	bool bDestroyOnPickup = true;
};
