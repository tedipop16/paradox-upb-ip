#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "ParadoxSaveGame.generated.h"

/**
 * Save game data for Paradox.
 * Stores player settings and level completion data.
 */
USTRUCT(BlueprintType)
struct FLevelCompletionData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "Save")
	FName LevelName;

	UPROPERTY(BlueprintReadWrite, Category = "Save")
	bool bCompleted = false;

	UPROPERTY(BlueprintReadWrite, Category = "Save")
	float BestTime = 0.0f;

	UPROPERTY(BlueprintReadWrite, Category = "Save")
	int32 BestScore = 0;

	UPROPERTY(BlueprintReadWrite, Category = "Save")
	int32 HintsUsed = 0;
};

UCLASS()
class PARADOX_API UParadoxSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UParadoxSaveGame();

	/** Player display name */
	UPROPERTY(BlueprintReadWrite, Category = "Save")
	FString PlayerName = TEXT("Jucator");

	/** Level completion data */
	UPROPERTY(BlueprintReadWrite, Category = "Save")
	TArray<FLevelCompletionData> LevelData;

	/** Audio volume (0.0 - 1.0) */
	UPROPERTY(BlueprintReadWrite, Category = "Save")
	float MasterVolume = 1.0f;

	UPROPERTY(BlueprintReadWrite, Category = "Save")
	float MusicVolume = 0.7f;

	UPROPERTY(BlueprintReadWrite, Category = "Save")
	float SFXVolume = 1.0f;

	/** Mouse sensitivity */
	UPROPERTY(BlueprintReadWrite, Category = "Save")
	float MouseSensitivity = 1.0f;

	/** Save/Load helpers */
	UFUNCTION(BlueprintCallable, Category = "Save")
	void UpdateLevelCompletion(FName LevelName, float TimeRemaining, int32 Score, int32 Hints);

	UFUNCTION(BlueprintCallable, Category = "Save")
	FLevelCompletionData GetLevelData(FName LevelName) const;

	UFUNCTION(BlueprintCallable, Category = "Save")
	bool IsLevelCompleted(FName LevelName) const;

	/** Static helper to save/load */
	static const FString SaveSlotName;
	static const int32 UserIndex;

	UFUNCTION(BlueprintCallable, Category = "Save", meta = (WorldContext = "WorldContextObject"))
	static UParadoxSaveGame* LoadOrCreate(UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "Save")
	bool SaveToDisk();
};
