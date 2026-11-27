#include "BaganGuardController.h"
#include "Engine/World.h"
#include "BaganCharacter.h"
#include "BaganCombatComponent.h"
#include "BaganNPC.h"
#include "BaganRiddenPawn.h"
#include "BaganVitalsComponent.h"
#include "RoyalAlarmSubsystem.h"
#include "TempleSite.h"
#include "WantedLevelComponent.h"
#include "Kismet/GameplayStatics.h"

ABaganGuardController::ABaganGuardController()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = .25f;
}

void ABaganGuardController::OnUnPossess()
{
	if (LastWanted.IsValid()) LastWanted->SetObserver(this, false);
	LastWanted.Reset();
	Super::OnUnPossess();
}

void ABaganGuardController::Tick(float Delta)
{
	Super::Tick(Delta);
	auto* Guard = Cast<ABaganNPC>(GetPawn());
	auto* Target = UGameplayStatics::GetPlayerPawn(this, 0);
	auto* Hero = ABaganRiddenPawn::ResolveRider(Target);
	auto* Wanted = Hero ? Hero->GetWantedComponent() : nullptr;
	if (LastWanted.IsValid() && LastWanted.Get() != Wanted) LastWanted->SetObserver(this, false);
	LastWanted = Wanted;
	if (!Guard || !Hero || Guard->Vitals->CurrentHealth <= 0 || Hero->IsInSacredZone() ||
		ATempleSite::BlocksPath(GetWorld(), Target->GetActorLocation(), Target->GetActorLocation(), 0.f))
	{
		if (Wanted) Wanted->SetObserver(this, false);
		ClearFocus(EAIFocusPriority::Gameplay);
		StopMovement();
		AlertState = EGuardAlertState::Patrol;
		return;
	}

	const auto* Alarm = GetWorld()->GetSubsystem<URoyalAlarmSubsystem>();
	const auto Tier = Alarm->GetCurrentAlarmTier();
	const FVector Offset = Target->GetActorLocation() - Guard->GetActorLocation();
	const float Range = 1400.f + 200.f*static_cast<uint8>(Tier);
	const bool bSeen = Offset.SizeSquared() < FMath::Square(Range) && !Wanted->IsConcealed() &&
		FVector::DotProduct(Guard->GetActorForwardVector(), Offset.GetSafeNormal()) > .35f && LineOfSightTo(Target);
	Wanted->SetObserver(this, bSeen);
	if (bSeen && Wanted->GetWantedStars() > 0)
	{
		LastSeen = Target->GetActorLocation();
		SearchUntil = GetWorld()->GetTimeSeconds() + 6.;
		AlertState = Tier < ERoyalAlarmTier::MountedGuards ? EGuardAlertState::Suspicious : EGuardAlertState::Pursuing;
		MoveToActor(Target, 85.f);
		if (Offset.SizeSquared() < FMath::Square(190.f))
		{
			SetFocus(Target);
			Guard->Combat->PerformLightAttack();
		}
	}
	else if (!bSeen && Wanted->GetWantedStars() && GetWorld()->GetTimeSeconds() < SearchUntil)
	{
		ClearFocus(EAIFocusPriority::Gameplay);
		AlertState = EGuardAlertState::Searching;
		MoveToLocation(LastSeen, 100.f);
	}
	else if (AlertState != EGuardAlertState::Patrol)
	{
		ClearFocus(EAIFocusPriority::Gameplay);
		StopMovement();
		AlertState = EGuardAlertState::Patrol;
		Guard->ResumeSchedule();
	}
}
