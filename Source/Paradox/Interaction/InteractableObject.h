#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableObject.generated.h"

/**
 * Base class for all interactable objects in Paradox.
 * Provides highlight functionality and interaction interface.
 */
UCLASS(Abstract, Blueprintable)
class PARADOX_API AInteractableObject : public AActor
{
	GENERATED_BODY()
	
public:	
	AInteractableObject();

	/** Called when the player interacts with this object */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	void Interact(class AParadoxCharacter* Character);
	virtual void Interact_Implementation(AParadoxCharacter* Character);

	/** Called when the player looks at / away from this object */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	void OnStartLookAt(AParadoxCharacter* Character);
	virtual void OnStartLookAt_Implementation(AParadoxCharacter* Character);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	void OnEndLookAt(AParadoxCharacter* Character);
	virtual void OnEndLookAt_Implementation(AParadoxCharacter* Character);

	/** Get the interaction prompt text */
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	FString GetInteractionPrompt() const { return InteractionPrompt; }

	/** Whether this object can currently be interacted with */
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	bool CanInteract() const { return bCanInteract; }

protected:
	/** The visible mesh of this object */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UStaticMeshComponent* MeshComponent;

	/** Text shown on HUD when looking at this object */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction")
	FString InteractionPrompt = TEXT("Apasa [E] pentru a interactiona");

	/** Whether this object is currently interactable */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction")
	bool bCanInteract = true;

	/** Whether this object is currently highlighted */
	UPROPERTY(BlueprintReadOnly, Category = "Interaction")
	bool bIsHighlighted = false;

	/** Enable/disable the highlight effect */
	void SetHighlight(bool bEnable);
};
