#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ParadoxMainMenuWidget.generated.h"

UCLASS(Blueprintable)
class PARADOX_API UParadoxMainMenuWidget : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	virtual bool Initialize() override;

	UPROPERTY(meta = (BindWidgetOptional))
	class UButton* BarlogulButton;

	UPROPERTY(meta = (BindWidgetOptional))
	class UButton* UltimaStatieButton;

	UPROPERTY(meta = (BindWidgetOptional))
	class UButton* QuitButton;

	UFUNCTION()
	void OnBarlogulClicked();

	UFUNCTION()
	void OnUltimaStatieClicked();

	UFUNCTION()
	void OnQuitClicked();
};
