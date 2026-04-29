#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HintComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHintRevealed, const FString&, HintText);

/**
 * Component that manages hints for a level.
 * Attach to the GameMode or a level-specific manager actor.
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PARADOX_API UHintComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UHintComponent();

	/** Request the next hint */
	UFUNCTION(BlueprintCallable, Category = "Hints")
	FString RequestHint();

	/** Get number of hints used */
	UFUNCTION(BlueprintCallable, Category = "Hints")
	int32 GetHintsUsed() const { return CurrentHintIndex; }

	/** Get total hints available */
	UFUNCTION(BlueprintCallable, Category = "Hints")
	int32 GetTotalHints() const { return Hints.Num(); }

	/** Whether more hints are available */
	UFUNCTION(BlueprintCallable, Category = "Hints")
	bool HasMoreHints() const { return CurrentHintIndex < Hints.Num(); }

	/** Event when a hint is revealed */
	UPROPERTY(BlueprintAssignable, Category = "Hints")
	FOnHintRevealed OnHintRevealed;

protected:
	/** Ordered list of hints (progressive difficulty) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hints", meta = (MultiLine = true))
	TArray<FString> Hints;

	/** How many hints have been revealed */
	UPROPERTY(BlueprintReadOnly, Category = "Hints")
	int32 CurrentHintIndex = 0;
};
