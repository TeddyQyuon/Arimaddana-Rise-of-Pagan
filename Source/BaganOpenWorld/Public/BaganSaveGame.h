#pragma once

#include "CoreMinimal.h"
#include "BaganTypes.h"
#include "GameFramework/SaveGame.h"
#include "BaganSaveGame.generated.h"

UCLASS()
class BAGANOPENWORLD_API UBaganSaveGame : public USaveGame
{
	GENERATED_BODY()
public:
	UPROPERTY(SaveGame, Category="Bagan")
	int32 FormatVersion = 1;
	UPROPERTY(SaveGame)
	bool bWasRiding = false;
	UPROPERTY(SaveGame)
	FVector SafeLanding = FVector::ZeroVector;
	UPROPERTY(SaveGame)
	FName RiddenActorName;
	UPROPERTY(SaveGame)
	FTransform RiddenTransform = FTransform::Identity;
	UPROPERTY(SaveGame)
	FName MapPackage;
	UPROPERTY(SaveGame, Category="Bagan")
	EBaganProtagonistId ActiveProtagonist = EBaganProtagonistId::NgaPyi;
	UPROPERTY(SaveGame, Category="Bagan")
	TMap<EBaganProtagonistId, FProtagonistSnapshot> ProtagonistSnapshots;
	UPROPERTY(SaveGame, Category="Bagan")
	TSet<FName> CompletedMissions;
	UPROPERTY(SaveGame, Category="Bagan")
	FName ActiveMissionId;
	UPROPERTY(SaveGame, Category="Bagan")
	TMap<FName, TSoftObjectPtr<UBaganMissionData>> MissionAssets;
	UPROPERTY(SaveGame, Category="Bagan")
	int64 LegacyCash = 0;
	UPROPERTY(SaveGame, Category="Bagan")
	int64 SilverBalancePe = 0;
	UPROPERTY(SaveGame, Category="Bagan")
	TMap<FName, int32> InventoryCounts;
	UPROPERTY(SaveGame, Category="Bagan")
	float SavedTimeOfDay = 6.f;
	UPROPERTY(SaveGame, Category="Bagan")
	EBaganSeason SavedSeason = EBaganSeason::CoolDry;
	UPROPERTY(SaveGame, Category="Bagan")
	EBaganWorldPhase SavedWorldPhase = EBaganWorldPhase::Act1_1056_PaganWalls;
	UPROPERTY(SaveGame, Category="Bagan")
	TSet<FName> UnlockedStoryFlags;
};
