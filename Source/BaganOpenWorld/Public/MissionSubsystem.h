#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "MissionSubsystem.generated.h"

class UBaganMissionData;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMissionStateChanged, UBaganMissionData*, MissionData);

/**
 * Persistent game-instance subsystem managing active mission state, prerequisites, completion history, and cash rewards.
 */
UCLASS()
class BAGANOPENWORLD_API UMissionSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** Validates prerequisites and activates the requested mission. */
	UFUNCTION(BlueprintCallable, Category = "Missions")
	bool StartMission(UBaganMissionData* MissionData);

	/** Marks the active mission complete, records its ID, and grants its cash reward. */
	UFUNCTION(BlueprintCallable, Category = "Missions")
	bool CompleteMission();

	UFUNCTION(BlueprintPure, Category = "Missions")
	bool IsMissionCompleted(FName MissionId) const;

	/** Returns true when no mission is currently active, this mission is incomplete, and all prerequisites are done. */
	UFUNCTION(BlueprintPure, Category = "Missions")
	bool CanStartMission(const UBaganMissionData* MissionData) const;

	UFUNCTION(BlueprintPure, Category = "Missions")
	UBaganMissionData* GetActiveMission() const { return ActiveMission; }

	UFUNCTION(BlueprintPure, Category = "Missions")
	int64 GetPlayerCash() const { return PlayerCash; }

	UPROPERTY(BlueprintAssignable, Category = "Missions")
	FOnMissionStateChanged OnMissionStarted;

	UPROPERTY(BlueprintAssignable, Category = "Missions")
	FOnMissionStateChanged OnMissionCompleted;

	UFUNCTION(BlueprintCallable, Category="Missions")
	UBaganMissionData* FindMission(FName Id) const;
	const TSet<FName>& CompletedIds() const { return CompletedMissions; }
protected:
	friend class UBaganSaveSubsystem;
	UPROPERTY()
	TMap<FName, TSoftObjectPtr<UBaganMissionData>> MissionAssets;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Missions")
	TObjectPtr<UBaganMissionData> ActiveMission;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Missions")
	TSet<FName> CompletedMissions;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Missions")
	int64 PlayerCash = 0;
};
