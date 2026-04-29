#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TriggerZone.generated.h"

class UBoxComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerEnteredZone, AActor*, Player);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerExitedZone, AActor*, Player);

/**
 * Generic trigger zone for level events.
 * Use events in Blueprint to trigger custom behavior.
 */
UCLASS(Blueprintable)
class PARADOX_API ATriggerZone : public AActor
{
	GENERATED_BODY()

public:
	ATriggerZone();

	UPROPERTY(BlueprintAssignable, Category = "Trigger")
	FOnPlayerEnteredZone OnPlayerEntered;

	UPROPERTY(BlueprintAssignable, Category = "Trigger")
	FOnPlayerExitedZone OnPlayerExited;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void HandleBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void HandleEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* TriggerVolume;

	/** Whether this trigger only fires once */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trigger")
	bool bOneShot = false;

	bool bHasFired = false;
};
