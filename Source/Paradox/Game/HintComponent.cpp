#include "HintComponent.h"

UHintComponent::UHintComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

FString UHintComponent::RequestHint()
{
	if (CurrentHintIndex >= Hints.Num())
	{
		return TEXT("Nu mai sunt indicii disponibile.");
	}

	FString HintText = Hints[CurrentHintIndex];
	CurrentHintIndex++;

	OnHintRevealed.Broadcast(HintText);

	return HintText;
}
