#pragma once

#include "CoreMinimal.h"
#include "Engine/TimerHandle.h"
#include "Subsystems/WorldSubsystem.h"
#include "RoyalAlarmSubsystem.generated.h"

UENUM(BlueprintType)
enum class ERoyalAlarmTier : uint8
{
	None,
	TownWatch,
	MountedGuards,
	PaladinSquad,
	GateLockdownAndElephants,
	RoyalManhunt
};
class ABaganCharacter;
class UWantedLevelComponent;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBaganAlarmSignal, ERoyalAlarmTier, Tier);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBaganGateSignal, bool, bLocked);
UCLASS()
class BAGANOPENWORLD_API URoyalAlarmSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	virtual void OnWorldBeginPlay(UWorld& World) override;
	virtual void Deinitialize() override;
	void RefreshPlayer();
	UFUNCTION(BlueprintPure, Category="Bagan")
	ERoyalAlarmTier GetCurrentAlarmTier() const { return Tier; }
	UFUNCTION(BlueprintPure, Category="Bagan")
	bool AreCityGatesLocked() const { return Tier >= ERoyalAlarmTier::GateLockdownAndElephants; }
	UFUNCTION(BlueprintPure, Category="Bagan")
	bool AreWarElephantsDeployed() const { return AreCityGatesLocked(); }
	UFUNCTION(BlueprintPure, Category="Bagan")
	bool IsRiverBlockadeActive() const { return Tier >= ERoyalAlarmTier::PaladinSquad; }
	UFUNCTION(BlueprintCallable, Category="Bagan")
	bool ApplyDisguiseReset(ABaganCharacter* PlayerChar);
	UPROPERTY(BlueprintAssignable, Category="Bagan")
	FBaganAlarmSignal OnAlarmTierChanged;
	UPROPERTY(BlueprintAssignable, Category="Bagan")
	FBaganAlarmSignal OnGuardBackupRequested;
	UPROPERTY(BlueprintAssignable, Category="Bagan")
	FBaganGateSignal OnCityGatesLockdownChanged;
private:
	UFUNCTION()
	void UpdateTier(int32 Stars);
	TWeakObjectPtr<UWantedLevelComponent> Observed;
	ERoyalAlarmTier Tier = ERoyalAlarmTier::None;
	FTimerHandle RefreshTimer;
};
