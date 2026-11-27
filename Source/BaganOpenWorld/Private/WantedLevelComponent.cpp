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

	if (IsSeen())
	{
		TimeSinceLastAlert = 0.0f;
		return;
	}

	TimeSinceLastAlert += DeltaTime;
	if (TimeSinceLastAlert >= DecayCooldownSeconds)
	{
		float Scale = 1.f;
		for (const auto& Entry : Cover)
			if (Entry.Key.IsValid()) Scale = FMath::Max(Scale, Entry.Value);
		CurrentHeat = FMath::Max(0.0f, CurrentHeat - HeatDecayRate * DeltaTime * Scale);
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

void UWantedLevelComponent::SetObserver(AActor* Guard, bool bSeen)
{
	if (bSeen) Observers.Add(Guard);
	else Observers.Remove(Guard);
}

bool UWantedLevelComponent::IsSeen() const
{
	if (bCurrentlySeenByPatrol) return true;
	for (auto Guard : Observers)
		if (Guard.IsValid()) return true;
	return false;
}

void UWantedLevelComponent::SetCover(AActor* Zone, float DecayScale)
{
	if (DecayScale > 0) Cover.Add(Zone, DecayScale);
	else Cover.Remove(Zone);
}
