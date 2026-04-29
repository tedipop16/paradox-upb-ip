#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "VictoryWidget.generated.h"

UCLASS(Blueprintable)
class PARADOX_API UVictoryWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual bool Initialize() override;

	UPROPERTY(meta = (BindWidgetOptional))
	class UTextBlock* VictoryTitle;

	UPROPERTY(meta = (BindWidgetOptional))
	class UTextBlock* TimeRemainingText;

	UPROPERTY(meta = (BindWidgetOptional))
	class UTextBlock* ScoreText;

	UPROPERTY(meta = (BindWidgetOptional))
	class UButton* MainMenuButton;

	UFUNCTION()
	void OnMainMenuClicked();

public:
	UFUNCTION(BlueprintCallable, Category = "Victory")
	void SetResults(float TimeRemaining, int32 HintsUsed);
};
