#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameOverWidget.generated.h"

UCLASS(Blueprintable)
class PARADOX_API UGameOverWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual bool Initialize() override;

	UPROPERTY(meta = (BindWidgetOptional))
	class UTextBlock* GameOverTitle;

	UPROPERTY(meta = (BindWidgetOptional))
	class UTextBlock* GameOverMessage;

	UPROPERTY(meta = (BindWidgetOptional))
	class UButton* RetryButton;

	UPROPERTY(meta = (BindWidgetOptional))
	class UButton* MainMenuButton;

	UFUNCTION()
	void OnRetryClicked();

	UFUNCTION()
	void OnMainMenuClicked();
};
