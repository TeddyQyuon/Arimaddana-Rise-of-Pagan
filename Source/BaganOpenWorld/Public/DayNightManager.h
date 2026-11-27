#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaganTypes.h"
#include "DayNightManager.generated.h"

class ADirectionalLight;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBaganSeasonChanged, EBaganSeason, Season);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHourChanged, int32, NewHour);

/**
 * Advances Bagan's 24-hour world clock (defaulting to a 06:00 sunrise over the plains)
 * and drives sun pitch rotation and hour-change notifications for NPC schedules.
 */
UCLASS()
class BAGANOPENWORLD_API ADayNightManager : public AActor
{
	GENERATED_BODY()

public:
	ADayNightManager();
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Time")
	EBaganSeason CurrentSeason = EBaganSeason::CoolDry;
	UFUNCTION(BlueprintCallable, Category="Time")
	void SetSeason(EBaganSeason Season);
	UPROPERTY(BlueprintAssignable, Category="Time")
	FBaganSeasonChanged OnSeasonChanged;

	virtual void Tick(float DeltaTime) override;

	/** Returns true during dusk/night hours (before 05:45 or from 18:45 onward). */
	UFUNCTION(BlueprintPure, Category = "Time")
	bool IsNight() const;

	/** Sets the current time of day in hours [0.0, 24.0) and refreshes sun lighting immediately. */
	UFUNCTION(BlueprintCallable, Category = "Time")
	void SetTimeOfDay(float NewTimeHours);

	UFUNCTION(BlueprintPure, Category = "Time")
	int32 GetCurrentHour() const;

	UFUNCTION(BlueprintPure, Category = "Time")
	float GetTimeOfDay() const { return TimeOfDay; }

	/** Broadcast whenever the whole hour rolls over (0..23). */
	UPROPERTY(BlueprintAssignable, Category = "Time")
	FOnHourChanged OnHourChanged;

protected:
	virtual void BeginPlay() override;

	/** Current world time in 24-hour decimal hours (starts at 6.0 for Bagan sunrise). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Time", meta = (ClampMin = "0.0", ClampMax = "24.0"))
	float TimeOfDay = 6.0f;

	/** Real-world minutes required for one complete 24-hour in-game day. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Time", meta = (ClampMin = "0.5"))
	float DayLengthMinutes = 48.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Time")
	bool bPauseTime = false;

	/** Directional light in the level rotated to match sun elevation. Must use Movable mobility. */
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Lighting")
	TObjectPtr<ADirectionalLight> Sun;

private:
	void UpdateSunRotation();

	int32 LastBroadcastHour = -1;
};
