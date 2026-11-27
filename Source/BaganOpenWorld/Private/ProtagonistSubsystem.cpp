#include "ProtagonistSubsystem.h"
#include "BaganCharacter.h"
#include "BaganCombatComponent.h"
#include "BaganVitalsComponent.h"
#include "WantedLevelComponent.h"

bool UProtagonistSubsystem::CanSwitchProtagonist(const ABaganCharacter* CurrentChar) const
{
	return IsValid(CurrentChar) && CurrentChar->GetGameInstance() == GetGameInstance() &&
		(bOverrideAllowStorySwitch || (!CurrentChar->Combat->IsInCombat() && CurrentChar->GetWantedComponent()->GetWantedStars() < 3));
}

FProtagonistSnapshot UProtagonistSubsystem::Capture(const ABaganCharacter* Character) const
{
	FProtagonistSnapshot State;
	State.Transform = Character->GetActorTransform();
	State.Health = Character->Vitals->CurrentHealth;
	State.Stamina = Character->Vitals->CurrentStamina;
	State.ActiveRegion = Character->ActiveRegion;
	State.ArmorTier = Character->Combat->ArmorTier;
	State.WeaponAsset = Character->Combat->EquippedWeapon.Get();
	if (Character->Combat->EquippedWeapon) State.EquippedWeaponId = Character->Combat->EquippedWeapon->WeaponId;
	return State;
}

void UProtagonistSubsystem::Restore(ABaganCharacter* Character, const FProtagonistSnapshot& State)
{
	Character->Combat->ResetTransientState();
	Character->Combat->EquippedWeapon = State.WeaponAsset.LoadSynchronous();
	Character->Combat->ArmorTier = State.ArmorTier;
	Character->SetActorTransform(State.Transform, false, nullptr, ETeleportType::TeleportPhysics);
	Character->ActiveRegion = State.ActiveRegion;
	Character->Vitals->SetVitals(State.Health, State.Stamina);
}

bool UProtagonistSubsystem::SwitchProtagonist(ABaganCharacter* CurrentChar)
{
	if (!CanSwitchProtagonist(CurrentChar)) return false;
	const FProtagonistSnapshot Outgoing = Capture(CurrentChar);
	ProtagonistSnapshots.Add(ActiveProtagonist, Outgoing);
	ActiveProtagonist = ActiveProtagonist == EBaganProtagonistId::NgaPyi ? EBaganProtagonistId::MiThaw : EBaganProtagonistId::NgaPyi;
	if (!ProtagonistSnapshots.Contains(ActiveProtagonist))
	{
		FProtagonistSnapshot First;
		First.Health = CurrentChar->Vitals->MaxHealth;
		First.Stamina = CurrentChar->Vitals->MaxStamina;
		First.Transform = Outgoing.Transform;
		First.ActiveRegion = Outgoing.ActiveRegion;
		ProtagonistSnapshots.Add(ActiveProtagonist, First);
	}
	Restore(CurrentChar, ProtagonistSnapshots.FindChecked(ActiveProtagonist));
	OnProtagonistSwitched.Broadcast(ActiveProtagonist);
	return true;
}
