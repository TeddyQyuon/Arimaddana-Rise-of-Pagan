#include "DayNightManager.h"
#include "Engine/DirectionalLight.h"

ADayNightManager::ADayNightManager()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ADayNightManager::BeginPlay()
{
	Super::BeginPlay();

	LastBroadcastHour = GetCurrentHour();
	UpdateSunRotation();
}

void ADayNightManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bPauseTime || DayLengthMinutes <= 0.0f)
	{
		return;
	}

	const float HoursPerSecond = 24.0f / (DayLengthMinutes * 60.0f);
	TimeOfDay = FMath::Fmod(TimeOfDay + (HoursPerSecond * DeltaTime), 24.0f);
	if (TimeOfDay < 0.0f)
	{
		TimeOfDay += 24.0f;
	}

	UpdateSunRotation();

	const int32 CurrentHour = GetCurrentHour();
	if (CurrentHour != LastBroadcastHour)
	{
		LastBroadcastHour = CurrentHour;
		OnHourChanged.Broadcast(CurrentHour);
	}
}

bool ADayNightManager::IsNight() const
{
	return (TimeOfDay < 5.75f || TimeOfDay >= 18.75f);
}

void ADayNightManager::SetTimeOfDay(float NewTimeHours)
{
	TimeOfDay = FMath::Fmod(NewTimeHours, 24.0f);
	if (TimeOfDay < 0.0f)
	{
		TimeOfDay += 24.0f;
	}

	UpdateSunRotation();

	const int32 CurrentHour = GetCurrentHour();
	if (CurrentHour != LastBroadcastHour)
	{
		LastBroadcastHour = CurrentHour;
		OnHourChanged.Broadcast(CurrentHour);
	}
}

int32 ADayNightManager::GetCurrentHour() const
{
	return FMath::Clamp(FMath::FloorToInt(TimeOfDay), 0, 23);
}

void ADayNightManager::UpdateSunRotation()
{
	if (!Sun)
	{
		return;
	}

	// Map 06:00 -> 0 deg horizon, 12:00 -> -90 deg zenith, 18:00 -> -180 deg sunset.
	const float SunPitch = ((TimeOfDay - 6.0f) / 24.0f) * -360.0f;
	const FRotator CurrentRot = Sun->GetActorRotation();
	Sun->SetActorRotation(FRotator(SunPitch, CurrentRot.Yaw, CurrentRot.Roll));
}

void ADayNightManager::SetSeason(EBaganSeason Season)
{
	if (Season == CurrentSeason) return;
	CurrentSeason = Season;
	OnSeasonChanged.Broadcast(Season);
}
