#include "RoyalAlarmSubsystem.h"
#include "Engine/World.h"
#include "BaganRiddenPawn.h"
#include "BaganCharacter.h"
#include "WantedLevelComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

void URoyalAlarmSubsystem::OnWorldBeginPlay(UWorld& World)
{
	Super::OnWorldBeginPlay(World);
	RefreshPlayer();
	World.GetTimerManager().SetTimer(RefreshTimer, this, &URoyalAlarmSubsystem::RefreshPlayer, .2f, true);
}

void URoyalAlarmSubsystem::RefreshPlayer()
{
	auto* Character = ABaganRiddenPawn::ResolveRider(UGameplayStatics::GetPlayerPawn(this, 0));
	auto* Wanted = Character ? Character->GetWantedComponent() : nullptr;
	if (Observed.Get() != Wanted)
	{
		if (Observed.IsValid()) Observed->OnWantedLevelChanged.RemoveDynamic(this, &URoyalAlarmSubsystem::UpdateTier);
		Observed = Wanted;
		if (Wanted) Wanted->OnWantedLevelChanged.AddUniqueDynamic(this, &URoyalAlarmSubsystem::UpdateTier);
	}
	UpdateTier(Wanted ? Wanted->GetWantedStars() : 0);
}

void URoyalAlarmSubsystem::UpdateTier(int32 Stars)
{
	const auto Next = static_cast<ERoyalAlarmTier>(FMath::Clamp(Stars, 0, 5));
	if (Next == Tier) return;
	const auto Previous = Tier;
	const bool bLocked = AreCityGatesLocked();
	Tier = Next;
	OnAlarmTierChanged.Broadcast(Tier);
	if (bLocked != AreCityGatesLocked()) OnCityGatesLockdownChanged.Broadcast(AreCityGatesLocked());
	if (Next > Previous) OnGuardBackupRequested.Broadcast(Tier);
}

bool URoyalAlarmSubsystem::ApplyDisguiseReset(ABaganCharacter* PlayerChar)
{
	RefreshPlayer();
	if (!IsValid(PlayerChar) || Observed.Get() != PlayerChar->GetWantedComponent() || Observed->IsSeen()) return false;
	Observed->ClearHeat();
	return true;
}

void URoyalAlarmSubsystem::Deinitialize()
{
	GetWorld()->GetTimerManager().ClearTimer(RefreshTimer);
	if (Observed.IsValid()) Observed->OnWantedLevelChanged.RemoveDynamic(this, &URoyalAlarmSubsystem::UpdateTier);
	Super::Deinitialize();
}
