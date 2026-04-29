#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "ParadoxGameInstance.generated.h"

class UParadoxSaveGame;

/**
 * Game Instance - persistent across levels.
 * Manages save data, audio settings, and global state.
 */
UCLASS()
class PARADOX_API UParadoxGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;

	/** Get the save game data */
	UFUNCTION(BlueprintCallable, Category = "Save")
	UParadoxSaveGame* GetSaveData() { return SaveGameData; }

	/** Save current data to disk */
	UFUNCTION(BlueprintCallable, Category = "Save")
	void SaveGame();

	/** Record a level completion */
	UFUNCTION(BlueprintCallable, Category = "Game")
	void RecordLevelCompletion(FName LevelName, float TimeRemaining, int32 Score, int32 HintsUsed);

protected:
	UPROPERTY()
	UParadoxSaveGame* SaveGameData;
};
