#include "BaganVitalsComponent.h"
#include "BaganCharacter.h"
#include "BaganCombatComponent.h"
#include "BaganNPC.h"
#include "BaganRiddenPawn.h"
#include "DayNightManager.h"
#include "EngineUtils.h"
#include "GameFramework/Controller.h"

UBaganVitalsComponent::UBaganVitalsComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UBaganVitalsComponent::SetVitals(float Health, float Stamina)
{
	const float OldHealth = CurrentHealth;
	const float OldStamina = CurrentStamina;
	CurrentHealth = FMath::Clamp(Health, 0.f, MaxHealth);
	CurrentStamina = FMath::Clamp(Stamina, 0.f, MaxStamina);
	if (OldHealth != CurrentHealth) OnHealthChanged.Broadcast(CurrentHealth);
	if (OldStamina != CurrentStamina) OnStaminaChanged.Broadcast(CurrentStamina);
	if (OldHealth > 0 && CurrentHealth == 0) OnDefeated.Broadcast();
}

bool UBaganVitalsComponent::HasEnoughStamina(float Amount) const
{
	return CurrentHealth > 0 && FMath::IsFinite(Amount) && Amount >= 0 && CurrentStamina >= Amount;
}

bool UBaganVitalsComponent::ConsumeStamina(float Amount)
{
	if (!HasEnoughStamina(Amount)) return false;
	RecoveryDelay = 1.f;
	SetVitals(CurrentHealth, CurrentStamina - Amount);
	return true;
}

void UBaganVitalsComponent::TickComponent(float Delta, ELevelTick Type, FActorComponentTickFunction* Tick)
{
	Super::TickComponent(Delta, Type, Tick);
	if (!Clock.IsValid()) BindClock();
	RecoveryDelay -= Delta;
	if (CurrentHealth <= 0 || CurrentStamina >= MaxStamina || RecoveryDelay > 0) return;
	const int32 Hour = Clock.IsValid() ? Clock->GetCurrentHour() : 6;
	const bool bHotMidday = CurrentSeason == EBaganSeason::Hot && Hour >= 11 && Hour < 15 && !bInShadeOrWater;
	SetVitals(CurrentHealth, CurrentStamina + Delta * (bHotMidday ? 8.f : 10.f));
}

float UBaganVitalsComponent::ApplyBaganDamage(float RawDamage, AActor* DamageCauser, EBaganArmorTier TargetArmor)
{
	if (!FMath::IsFinite(RawDamage) || RawDamage <= 0 || CurrentHealth <= 0 ||
		!UBaganCombatComponent::IsEligibleTarget(GetOwner())) return 0.f;

	AActor* Responsible = DamageCauser;
	for (AActor* Source = DamageCauser; Source; Source = Source->GetOwner())
	{
		const AController* Controller = Cast<AController>(Source);
		const APawn* Pawn = Controller ? Controller->GetPawn() : Source->GetInstigator();
		for (const AActor* Candidate : { static_cast<const AActor*>(Source), static_cast<const AActor*>(Pawn) })
		{
			if (ABaganCharacter* Character = ABaganRiddenPawn::ResolveRider(Cast<APawn>(Candidate)))
			{
				if (!Character->CanUseCombat()) return 0.f;
				Responsible = Character;
			}
		}
	}

	if (auto* Defense = GetOwner()->FindComponentByClass<UBaganCombatComponent>())
	{
		if (Defense->Defend(Responsible)) return 0.f;
		Defense->MarkCombat();
	}
	const float Mitigation = TargetArmor == EBaganArmorTier::PaLeKwePlate ? .30f :
		TargetArmor == EBaganArmorTier::WrappedSash ? .15f : 0.f;
	const float Applied = FMath::Min(CurrentHealth, RawDamage * (1.f - Mitigation));
	SetVitals(CurrentHealth - Applied, CurrentStamina);
	return Applied;
}

void UBaganVitalsComponent::BeginPlay()
{
	Super::BeginPlay();
	BindClock();
}

void UBaganVitalsComponent::BindClock()
{
	TActorIterator<ADayNightManager> It(GetWorld());
	if (!It) return;
	Clock = *It;
	UpdateSeason(Clock->CurrentSeason);
	Clock->OnSeasonChanged.AddUniqueDynamic(this, &UBaganVitalsComponent::UpdateSeason);
}

void UBaganVitalsComponent::UpdateSeason(EBaganSeason Season)
{
	CurrentSeason = Season;
}

void UBaganVitalsComponent::EndPlay(const EEndPlayReason::Type Reason)
{
	if (Clock.IsValid()) Clock->OnSeasonChanged.RemoveDynamic(this, &UBaganVitalsComponent::UpdateSeason);
	Super::EndPlay(Reason);
}
