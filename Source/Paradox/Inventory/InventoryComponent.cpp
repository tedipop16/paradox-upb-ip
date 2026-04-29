#include "InventoryComponent.h"

UInventoryComponent::UInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UInventoryComponent::AddItem(const FInventoryItemData& Item)
{
	if (!Item.IsValid()) return false;
	if (Items.Num() >= MaxItems) return false;

	Items.Add(Item);
	OnItemAdded.Broadcast(Item);
	OnInventoryChanged.Broadcast(Items);
	return true;
}

bool UInventoryComponent::RemoveItem(FName ItemID)
{
	for (int32 i = 0; i < Items.Num(); i++)
	{
		if (Items[i].ItemID == ItemID)
		{
			FInventoryItemData RemovedItem = Items[i];
			Items.RemoveAt(i);
			OnItemRemoved.Broadcast(RemovedItem);
			OnInventoryChanged.Broadcast(Items);
			return true;
		}
	}
	return false;
}

bool UInventoryComponent::HasItem(FName ItemID) const
{
	for (const FInventoryItemData& Item : Items)
	{
		if (Item.ItemID == ItemID)
		{
			return true;
		}
	}
	return false;
}

FInventoryItemData UInventoryComponent::GetItem(FName ItemID) const
{
	for (const FInventoryItemData& Item : Items)
	{
		if (Item.ItemID == ItemID)
		{
			return Item;
		}
	}
	return FInventoryItemData();
}
