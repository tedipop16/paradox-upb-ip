#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ParadoxHUDWidget.generated.h"

UCLASS()
class PARADOX_API UParadoxHUDWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

protected:
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* TimerText;
};
