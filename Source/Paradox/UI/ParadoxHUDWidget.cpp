#include "ParadoxHUDWidget.h"
#include "Components/TextBlock.h"
#include "../Player/ParadoxCharacter.h"
#include "Kismet/GameplayStatics.h"

void UParadoxHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (TimerText)
	{
		AParadoxCharacter* PlayerChar = Cast<AParadoxCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
		if (PlayerChar)
		{
			float TimeRemaining = PlayerChar->GetTimeRemaining();
			int32 Minutes = FMath::FloorToInt(TimeRemaining / 60.0f);
			int32 Seconds = FMath::FloorToInt(FMath::Fmod(TimeRemaining, 60.0f));
			FString TimeString = FString::Printf(TEXT("%02d:%02d"), Minutes, Seconds);
			TimerText->SetText(FText::FromString(TimeString));

			// Change color when time is running low
			if (TimeRemaining < 300.0f) // Last 5 minutes
			{
				TimerText->SetColorAndOpacity(FSlateColor(FLinearColor::Red));
			}
			else if (TimeRemaining < 600.0f) // Last 10 minutes
			{
				TimerText->SetColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.5f, 0.0f)));
			}
		}
	}
}

void UParadoxHUDWidget::ShowInteractionPrompt(const FString& Message)
{
	if (InteractionPromptText)
	{
		InteractionPromptText->SetText(FText::FromString(Message));
		InteractionPromptText->SetVisibility(ESlateVisibility::Visible);
	}
}

void UParadoxHUDWidget::HideInteractionPrompt()
{
	if (InteractionPromptText)
	{
		InteractionPromptText->SetVisibility(ESlateVisibility::Hidden);
	}
}
