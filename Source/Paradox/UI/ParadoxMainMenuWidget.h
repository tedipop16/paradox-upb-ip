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

	UPROPERTY(meta = (BindWidget))
	class UButton* BarlogulButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* UltimaStatieButton;

	UFUNCTION()
	void OnBarlogulClicked();

	UFUNCTION()
	void OnUltimaStatieClicked();
};
