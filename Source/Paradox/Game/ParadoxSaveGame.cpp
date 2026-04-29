#include "ParadoxSaveGame.h"
#include "Kismet/GameplayStatics.h"

const FString UParadoxSaveGame::SaveSlotName = TEXT("ParadoxSave");
const int32 UParadoxSaveGame::UserIndex = 0;

UParadoxSaveGame::UParadoxSaveGame()
{
}

void UParadoxSaveGame::UpdateLevelCompletion(FName LevelName, float TimeRemaining, int32 Score, int32 Hints)
{
	// Find existing entry or create new
	FLevelCompletionData* ExistingData = nullptr;
	for (FLevelCompletionData& Data : LevelData)
	{
		if (Data.LevelName == LevelName)
		{
			ExistingData = &Data;
			break;
		}
	}

	if (!ExistingData)
	{
		FLevelCompletionData NewData;
		NewData.LevelName = LevelName;
		LevelData.Add(NewData);
		ExistingData = &LevelData.Last();
	}

	ExistingData->bCompleted = true;

	// Update best scores
	if (Score > ExistingData->BestScore)
	{
		ExistingData->BestScore = Score;
		ExistingData->BestTime = TimeRemaining;
		ExistingData->HintsUsed = Hints;
	}
}

FLevelCompletionData UParadoxSaveGame::GetLevelData(FName LevelName) const
{
	for (const FLevelCompletionData& Data : LevelData)
	{
		if (Data.LevelName == LevelName)
		{
			return Data;
		}
	}
	return FLevelCompletionData();
}

bool UParadoxSaveGame::IsLevelCompleted(FName LevelName) const
{
	for (const FLevelCompletionData& Data : LevelData)
	{
		if (Data.LevelName == LevelName)
		{
			return Data.bCompleted;
		}
	}
	return false;
}

UParadoxSaveGame* UParadoxSaveGame::LoadOrCreate(UObject* WorldContextObject)
{
	USaveGame* LoadedGame = UGameplayStatics::LoadGameFromSlot(SaveSlotName, UserIndex);
	if (LoadedGame)
	{
		return Cast<UParadoxSaveGame>(LoadedGame);
	}

	// Create new save
	UParadoxSaveGame* NewSave = Cast<UParadoxSaveGame>(
		UGameplayStatics::CreateSaveGameObject(UParadoxSaveGame::StaticClass()));
	if (NewSave)
	{
		NewSave->SaveToDisk();
	}
	return NewSave;
}

bool UParadoxSaveGame::SaveToDisk()
{
	return UGameplayStatics::SaveGameToSlot(this, SaveSlotName, UserIndex);
}
