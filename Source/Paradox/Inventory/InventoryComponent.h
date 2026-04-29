#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryComponent.generated.h"

/**
 * Data structure representing an item in the inventory.
 */
USTRUCT(BlueprintType)
struct FInventoryItemData
{
	GENERATED_BODY()

	/** Unique identifier for this item */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FName ItemID;

	/** Display name */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FText DisplayName;

	/** Description text */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FText Description;

	/** Icon texture for UI */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	UTexture2D* Icon = nullptr;

	/** Mesh to display when examining */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	UStaticMesh* ExamineMesh = nullptr;

	/** Whether this item can be used on puzzles */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	bool bIsKeyItem = false;

	bool IsValid() const { return !ItemID.IsNone(); }
};

/** Delegate for inventory changes */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInventoryChanged, const TArray<FInventoryItemData>&, Items);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnItemAdded, const FInventoryItemData&, Item);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnItemRemoved, const FInventoryItemData&, Item);

/**
 * Component that manages the player's inventory.
 * Attach to the player character.
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PARADOX_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UInventoryComponent();

	/** Add an item to the inventory */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool AddItem(const FInventoryItemData& Item);

	/** Remove an item by ID */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool RemoveItem(FName ItemID);

	/** Check if the inventory contains an item */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool HasItem(FName ItemID) const;

	/** Get a specific item by ID */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	FInventoryItemData GetItem(FName ItemID) const;

	/** Get all items */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	const TArray<FInventoryItemData>& GetAllItems() const { return Items; }

	/** Get current item count */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 GetItemCount() const { return Items.Num(); }

	/** Maximum number of items */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int32 MaxItems = 8;

	/** Delegates */
	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnInventoryChanged OnInventoryChanged;

	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnItemAdded OnItemAdded;

	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnItemRemoved OnItemRemoved;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	TArray<FInventoryItemData> Items;
};
