#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ParadoxHUDWidget.generated.h"

UCLASS(Blueprintable)
class PARADOX_API UParadoxHUDWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	// Called from character to show/hide interaction prompt
	UFUNCTION(BlueprintCallable, Category = "HUD")
	void ShowInteractionPrompt(const FString& Message);

	UFUNCTION(BlueprintCallable, Category = "HUD")
	void HideInteractionPrompt();

protected:
	UPROPERTY(meta = (BindWidgetOptional))
	class UTextBlock* TimerText;

	UPROPERTY(meta = (BindWidgetOptional))
	class UTextBlock* InteractionPromptText;
};
