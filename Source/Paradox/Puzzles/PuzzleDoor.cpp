#include "PuzzleDoor.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "../Player/ParadoxCharacter.h"
#include "Kismet/GameplayStatics.h"

APuzzleDoor::APuzzleDoor()
{
	// Create blocking volume
	BlockingVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("BlockingVolume"));
	BlockingVolume->SetupAttachment(RootComponent);
	BlockingVolume->SetBoxExtent(FVector(50.f, 100.f, 150.f));
	BlockingVolume->SetCollisionProfileName(TEXT("BlockAll"));

	InteractionPrompt = LockedMessage;
	bCanInteract = true;
}

void APuzzleDoor::BeginPlay()
{
	Super::BeginPlay();
	if (MeshComponent)
	{
		OriginalMeshLocation = MeshComponent->GetRelativeLocation();
	}
}

void APuzzleDoor::Interact_Implementation(AParadoxCharacter* Character)
{
	if (!bIsOpen)
	{
		// Door is locked, show message
		InteractionPrompt = LockedMessage;
	}
}

void APuzzleDoor::OpenDoor()
{
	if (bIsOpen) return;

	bIsOpen = true;
	bCanInteract = false;

	// Move the mesh to open position
	if (MeshComponent)
	{
		MeshComponent->SetRelativeLocation(OriginalMeshLocation + OpenOffset);
	}

	// Disable blocking
	if (BlockingVolume)
	{
		BlockingVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	// Play sound
	if (OpenSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, OpenSound, GetActorLocation());
	}
}

void APuzzleDoor::CloseDoor()
{
	if (!bIsOpen) return;

	bIsOpen = false;
	bCanInteract = true;

	if (MeshComponent)
	{
		MeshComponent->SetRelativeLocation(OriginalMeshLocation);
	}

	if (BlockingVolume)
	{
		BlockingVolume->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	}
}
