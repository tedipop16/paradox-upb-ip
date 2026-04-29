#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PauseMenuWidget.generated.h"

/**
 * Pause menu widget with resume, settings (placeholder), and quit options.
 */
UCLASS(Blueprintable)
class PARADOX_API UPauseMenuWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual bool Initialize() override;

	UPROPERTY(meta = (BindWidgetOptional))
	class UButton* ResumeButton;

	UPROPERTY(meta = (BindWidgetOptional))
	class UButton* MainMenuButton;

	UPROPERTY(meta = (BindWidgetOptional))
	class UButton* QuitButton;

	UFUNCTION()
	void OnResumeClicked();

	UFUNCTION()
	void OnMainMenuClicked();

	UFUNCTION()
	void OnQuitClicked();
};
