#include "ParadoxGameInstance.h"
#include "ParadoxSaveGame.h"

void UParadoxGameInstance::Init()
{
	Super::Init();

	// Load or create save data
	SaveGameData = UParadoxSaveGame::LoadOrCreate(this);
}

void UParadoxGameInstance::SaveGame()
{
	if (SaveGameData)
	{
		SaveGameData->SaveToDisk();
	}
}

void UParadoxGameInstance::RecordLevelCompletion(FName LevelName, float TimeRemaining, int32 Score, int32 HintsUsed)
{
	if (SaveGameData)
	{
		SaveGameData->UpdateLevelCompletion(LevelName, TimeRemaining, Score, HintsUsed);
		SaveGameData->SaveToDisk();
	}
}
