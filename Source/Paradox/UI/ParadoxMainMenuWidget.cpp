#include "ParadoxMainMenuWidget.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

bool UParadoxMainMenuWidget::Initialize()
{
	bool bSuccess = Super::Initialize();
	if (!bSuccess) return false;

	if (BarlogulButton)
	{
		BarlogulButton->OnClicked.AddDynamic(this, &UParadoxMainMenuWidget::OnBarlogulClicked);
	}
	if (UltimaStatieButton)
	{
		UltimaStatieButton->OnClicked.AddDynamic(this, &UParadoxMainMenuWidget::OnUltimaStatieClicked);
	}

	return true;
}

void UParadoxMainMenuWidget::OnBarlogulClicked()
{
	UGameplayStatics::OpenLevel(this, FName("L_Barlogul"));
}

void UParadoxMainMenuWidget::OnUltimaStatieClicked()
{
	UGameplayStatics::OpenLevel(this, FName("L_UltimaStatie"));
}
