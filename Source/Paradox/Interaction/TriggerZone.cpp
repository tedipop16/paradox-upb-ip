#include "TriggerZone.h"
#include "Components/BoxComponent.h"
#include "../Player/ParadoxCharacter.h"

ATriggerZone::ATriggerZone()
{
	PrimaryActorTick.bCanEverTick = false;

	TriggerVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerVolume"));
	TriggerVolume->SetBoxExtent(FVector(100.f, 100.f, 100.f));
	TriggerVolume->SetCollisionProfileName(TEXT("Trigger"));
	RootComponent = TriggerVolume;
}

void ATriggerZone::BeginPlay()
{
	Super::BeginPlay();
	TriggerVolume->OnComponentBeginOverlap.AddDynamic(this, &ATriggerZone::HandleBeginOverlap);
	TriggerVolume->OnComponentEndOverlap.AddDynamic(this, &ATriggerZone::HandleEndOverlap);
}

void ATriggerZone::HandleBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (bOneShot && bHasFired) return;

	AParadoxCharacter* Player = Cast<AParadoxCharacter>(OtherActor);
	if (Player)
	{
		bHasFired = true;
		OnPlayerEntered.Broadcast(OtherActor);
	}
}

void ATriggerZone::HandleEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	AParadoxCharacter* Player = Cast<AParadoxCharacter>(OtherActor);
	if (Player)
	{
		OnPlayerExited.Broadcast(OtherActor);
	}
}
