#include "InteractableObject.h"
#include "Components/StaticMeshComponent.h"

AInteractableObject::AInteractableObject()
{
	PrimaryActorTick.bCanEverTick = false;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;

	// Enable custom depth for outline/highlight effect
	MeshComponent->SetRenderCustomDepth(false);
	MeshComponent->SetCustomDepthStencilValue(1);
}

void AInteractableObject::Interact_Implementation(AParadoxCharacter* Character)
{
	// Override in subclasses
}

void AInteractableObject::OnStartLookAt_Implementation(AParadoxCharacter* Character)
{
	SetHighlight(true);
}

void AInteractableObject::OnEndLookAt_Implementation(AParadoxCharacter* Character)
{
	SetHighlight(false);
}

void AInteractableObject::SetHighlight(bool bEnable)
{
	bIsHighlighted = bEnable;
	if (MeshComponent)
	{
		MeshComponent->SetRenderCustomDepth(bEnable);
	}
}
