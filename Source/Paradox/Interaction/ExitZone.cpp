#include "ExitZone.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "../Player/ParadoxCharacter.h"

AExitZone::AExitZone()
{
	PrimaryActorTick.bCanEverTick = false;

	// Create trigger box
	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	TriggerBox->SetBoxExtent(FVector(100.f, 100.f, 200.f));
	TriggerBox->SetCollisionProfileName(TEXT("Trigger"));
	RootComponent = TriggerBox;

	// Optional door mesh
	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
	DoorMesh->SetupAttachment(RootComponent);
	DoorMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AExitZone::BeginPlay()
{
	Super::BeginPlay();
	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &AExitZone::OnOverlapBegin);
}

void AExitZone::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (!bIsUnlocked) return;

	AParadoxCharacter* Player = Cast<AParadoxCharacter>(OtherActor);
	if (Player)
	{
		Player->TriggerVictory();
	}
}

void AExitZone::UnlockExit()
{
	bIsUnlocked = true;
}
