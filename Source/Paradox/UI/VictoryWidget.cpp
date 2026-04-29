#include "VictoryWidget.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

bool UVictoryWidget::Initialize()
{
	bool bSuccess = Super::Initialize();
	if (!bSuccess) return false;

	if (MainMenuButton)
	{
		MainMenuButton->OnClicked.AddDynamic(this, &UVictoryWidget::OnMainMenuClicked);
	}
	if (VictoryTitle)
	{
		VictoryTitle->SetText(FText::FromString(TEXT("AI EVADAT!")));
	}

	return true;
}

void UVictoryWidget::OnMainMenuClicked()
{
	UGameplayStatics::OpenLevel(this, FName("L_MainMenu"));
}

void UVictoryWidget::SetResults(float TimeRemaining, int32 HintsUsed)
{
	if (TimeRemainingText)
	{
		int32 Min = FMath::FloorToInt(TimeRemaining / 60.0f);
		int32 Sec = FMath::FloorToInt(FMath::Fmod(TimeRemaining, 60.0f));
		FString TimeStr = FString::Printf(TEXT("Timp ramas: %02d:%02d"), Min, Sec);
		TimeRemainingText->SetText(FText::FromString(TimeStr));
	}
	if (ScoreText)
	{
		int32 Score = FMath::FloorToInt(TimeRemaining * 10.0f) - (HintsUsed * 500);
		Score = FMath::Max(0, Score);
		FString ScoreStr = FString::Printf(TEXT("Scor: %d"), Score);
		ScoreText->SetText(FText::FromString(ScoreStr));
	}
}
