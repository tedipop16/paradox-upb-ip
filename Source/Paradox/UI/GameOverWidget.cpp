#include "GameOverWidget.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

bool UGameOverWidget::Initialize()
{
	bool bSuccess = Super::Initialize();
	if (!bSuccess) return false;

	if (RetryButton)
	{
		RetryButton->OnClicked.AddDynamic(this, &UGameOverWidget::OnRetryClicked);
	}
	if (MainMenuButton)
	{
		MainMenuButton->OnClicked.AddDynamic(this, &UGameOverWidget::OnMainMenuClicked);
	}

	if (GameOverTitle)
	{
		GameOverTitle->SetText(FText::FromString(TEXT("TIMP EXPIRAT")));
	}
	if (GameOverMessage)
	{
		GameOverMessage->SetText(FText::FromString(TEXT("Nu ai reusit sa evadezi in 60 de minute.")));
	}

	return true;
}

void UGameOverWidget::OnRetryClicked()
{
	FString CurrentLevel = UGameplayStatics::GetCurrentLevelName(this);
	UGameplayStatics::OpenLevel(this, FName(*CurrentLevel));
}

void UGameOverWidget::OnMainMenuClicked()
{
	UGameplayStatics::OpenLevel(this, FName("L_MainMenu"));
}
