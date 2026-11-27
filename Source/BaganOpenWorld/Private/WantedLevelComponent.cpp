#include "WantedLevelComponent.h"

UWantedLevelComponent::UWantedLevelComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UWantedLevelComponent::BeginPlay()
{
	Super::BeginPlay();
	LastBroadcastStars = GetWantedStars();
}

void UWantedLevelComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (CurrentHeat <= 0.0f)
	{
		return;
	}

	if (bCurrentlySeenByPatrol)
	{
		TimeSinceLastAlert = 0.0f;
		return;
	}

	TimeSinceLastAlert += DeltaTime;
	if (TimeSinceLastAlert >= DecayCooldownSeconds)
	{
		CurrentHeat = FMath::Max(0.0f, CurrentHeat - (HeatDecayRate * DeltaTime));
		NotifyIfStarsChanged();
	}
}

void UWantedLevelComponent::AddHeat(float Amount)
{
	if (Amount <= 0.0f)
	{
		return;
	}

	CurrentHeat = FMath::Clamp(CurrentHeat + Amount, 0.0f, MaxHeat);
	TimeSinceLastAlert = 0.0f;
	NotifyIfStarsChanged();
}

void UWantedLevelComponent::ClearHeat()
{
	CurrentHeat = 0.0f;
	TimeSinceLastAlert = 0.0f;
	bCurrentlySeenByPatrol = false;
	NotifyIfStarsChanged();
}

void UWantedLevelComponent::SetSeenByPatrol(bool bSeen)
{
	bCurrentlySeenByPatrol = bSeen;
	if (bSeen)
	{
		TimeSinceLastAlert = 0.0f;
	}
}

int32 UWantedLevelComponent::GetWantedStars() const
{
	if (CurrentHeat <= KINDA_SMALL_NUMBER)
	{
		return 0;
	}

	return FMath::Clamp(FMath::CeilToInt(CurrentHeat), 1, 5);
}

void UWantedLevelComponent::NotifyIfStarsChanged()
{
	const int32 CurrentStars = GetWantedStars();
	if (CurrentStars != LastBroadcastStars)
	{
		LastBroadcastStars = CurrentStars;
		OnWantedLevelChanged.Broadcast(CurrentStars);
	}
}
