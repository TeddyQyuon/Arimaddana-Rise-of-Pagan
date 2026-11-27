#include "BaganCombatComponent.h"
#include "BaganCharacter.h"
#include "BaganNPC.h"
#include "BaganRiddenPawn.h"
#include "TempleSite.h"
#include "BaganVitalsComponent.h"
#include "ProtagonistSubsystem.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "WantedLevelComponent.h"

bool UBaganCombatComponent::IsEligibleTarget(const AActor* Target)
{
	if (!IsValid(Target) || !Target->FindComponentByClass<UBaganVitalsComponent>()) return false;
	const auto* NPC = Cast<ABaganNPC>(Target);
	const auto* Player = Cast<ABaganCharacter>(Target);
	return (!NPC || (NPC->GetNPCRole() != ENPCRole::Monk && !ATempleSite::BlocksPath(NPC->GetWorld(), NPC->GetActorLocation(), NPC->GetActorLocation(), 0.f))) && (!Player || Player->CanUseCombat());
}

bool UBaganCombatComponent::CanAct() const
{
	const auto* Vitals = GetOwner()->FindComponentByClass<UBaganVitalsComponent>();
	return Vitals && Vitals->CurrentHealth > 0 && IsEligibleTarget(GetOwner()) &&
		GetWorld()->GetTimeSeconds() >= StaggerUntil;
}

bool UBaganCombatComponent::IsInCombat() const
{
	return GetWorld() && GetWorld()->GetTimeSeconds() < CombatUntil;
}

void UBaganCombatComponent::MarkCombat()
{
	CombatUntil = GetWorld()->GetTimeSeconds() + 6.f;
}

void UBaganCombatComponent::DrawOrSheatheWeapon()
{
	if (bWeaponDrawn) ForceSheatheWeapon();
	else if (CanAct()) bWeaponDrawn = true;
}

void UBaganCombatComponent::ForceSheatheWeapon()
{
	bWeaponDrawn = bIsDrawingBow = bIsParrying = false;
	GetWorld()->GetTimerManager().ClearTimer(ParryTimer);
}

void UBaganCombatComponent::ResetTransientState()
{
	ForceSheatheWeapon();
	GetWorld()->GetTimerManager().ClearTimer(DodgeTimer);
	bIsDodging = bIsCrouchedStealth = false;
	if (auto* Character = Cast<ACharacter>(GetOwner())) Character->UnCrouch();
	CombatUntil = NextAttack = StaggerUntil = -1.;
}

bool UBaganCombatComponent::Defend(AActor* Attacker)
{
	if (bIsDodging) return true;
	if (!bIsParrying || !CanAct() || !IsValid(Attacker)) return false;
	bIsParrying = false;
	if (auto* Combat = Attacker->FindComponentByClass<UBaganCombatComponent>())
	{
		Combat->StaggerUntil = GetWorld()->GetTimeSeconds() + 1.2f;
		Combat->ForceSheatheWeapon();
	}
	OnParrySucceeded.Broadcast(Attacker);
	return true;
}

void UBaganCombatComponent::StartParry()
{
	if (!CanAct() || bIsParrying || !GetOwner()->FindComponentByClass<UBaganVitalsComponent>()->ConsumeStamina(6.f)) return;
	bIsParrying = true;
	MarkCombat();
	FTimerDelegate Expire = FTimerDelegate::CreateWeakLambda(this, [this]() { bIsParrying = false; });
	GetWorld()->GetTimerManager().SetTimer(ParryTimer, Expire, FMath::Max(.01f, EquippedWeapon ? EquippedWeapon->ParryWindowSeconds : .20f), false);
}

void UBaganCombatComponent::PerformDodge()
{
	auto* Character = Cast<ACharacter>(GetOwner());
	if (!Character || !CanAct() || bIsDodging || !GetOwner()->FindComponentByClass<UBaganVitalsComponent>()->ConsumeStamina(12.f)) return;
	bIsDodging = true;
	FVector Direction = Character->GetLastMovementInputVector().GetSafeNormal();
	if (Direction.IsNearlyZero()) Direction = -Character->GetActorForwardVector();
	Character->LaunchCharacter(Direction * 450.f, true, false);
	FTimerDelegate Expire = FTimerDelegate::CreateWeakLambda(this, [this]() { bIsDodging = false; });
	GetWorld()->GetTimerManager().SetTimer(DodgeTimer, Expire, .3f, false);
}

void UBaganCombatComponent::ToggleCrouchedStealth()
{
	if (ACharacter* Character = Cast<ACharacter>(GetOwner()))
	{
		bIsCrouchedStealth = !bIsCrouchedStealth;
		if (bIsCrouchedStealth) Character->Crouch();
		else Character->UnCrouch();
	}
}

void UBaganCombatComponent::PerformLightAttack() { Strike(false, false, false); }
void UBaganCombatComponent::PerformHeavyAttack() { Strike(true, false, false); }
void UBaganCombatComponent::TryStealthTakedown() { Strike(false, false, true); }

void UBaganCombatComponent::StartBowDraw()
{
	if (CanAct() && bWeaponDrawn && EquippedWeapon && EquippedWeapon->bIsRanged)
	{
		bIsDrawingBow = true;
		MarkCombat();
	}
}

void UBaganCombatComponent::ReleaseBowShot()
{
	if (!bIsDrawingBow) return;
	bIsDrawingBow = false;
	Strike(false, true, false);
}

void UBaganCombatComponent::Strike(bool bHeavy, bool bRanged, bool bStealth)
{
	if (!CanAct() || GetWorld()->GetTimeSeconds() < NextAttack) return;
	if (EquippedWeapon && (!bWeaponDrawn || EquippedWeapon->bIsRanged != bRanged)) return;
	if (bRanged && !EquippedWeapon) return;
	if (bStealth && (!bIsCrouchedStealth || !EquippedWeapon || !EquippedWeapon->bSupportsStealthTakedown)) return;

	AActor* Source = GetOwner();
	auto* Vitals = Source->FindComponentByClass<UBaganVitalsComponent>();
	const float Cost = (EquippedWeapon ? EquippedWeapon->StaminaCost : 7.f) * (bHeavy ? 1.6f : 1.f);
	if (!Vitals->ConsumeStamina(Cost)) return;
	NextAttack = GetWorld()->GetTimeSeconds() + (bHeavy ? .8f : .4f);
	MarkCombat();

	const APawn* Pawn = Cast<APawn>(Source);
	FVector Aim = Pawn ? Pawn->GetBaseAimRotation().Vector() : Source->GetActorForwardVector();
	if (bRanged)
	{
		const auto* Hero = Cast<ABaganCharacter>(Source);
		const float Precision = Hero ? Hero->GetGameInstance()->GetSubsystem<UProtagonistSubsystem>()->BowBonus() : 1.f;
		Aim = FMath::VRandCone(Aim, FMath::DegreesToRadians(1.5f / Precision));
	}
	const FVector Start = Source->GetActorLocation() + FVector::UpVector * 32.f;
	const FVector End = Start + Aim * (EquippedWeapon ? EquippedWeapon->ReachCm : 135.f);
	FCollisionQueryParams Params(SCENE_QUERY_STAT(BaganStrike), false, Source);
	FHitResult Hit;
	const bool bHit = bRanged ? GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params) :
		GetWorld()->SweepSingleByChannel(Hit, Start, End, FQuat::Identity, ECC_Visibility, FCollisionShape::MakeSphere(28.f), Params);
	AActor* Target = Hit.GetActor();
	if (auto* Seat = Cast<ABaganRiddenPawn>(Target)) Target = Seat->Rider.Get();
	if (!bHit || !IsEligibleTarget(Target) || !CanAct() || ATempleSite::BlocksPath(GetWorld(), Start, Target->GetActorLocation(), 0.f)) return;
	auto* TargetVitals = Target->FindComponentByClass<UBaganVitalsComponent>();
	if (!TargetVitals || TargetVitals->CurrentHealth <= 0) return;
	auto* Defense = Target->FindComponentByClass<UBaganCombatComponent>();
	if (bStealth && ((Defense && Defense->IsInCombat()) ||
		FVector::DotProduct(Target->GetActorForwardVector(), (Source->GetActorLocation()-Target->GetActorLocation()).GetSafeNormal()) > -.35f)) return;

	float Damage = (EquippedWeapon ? EquippedWeapon->BaseDamage : 10.f) * (bHeavy ? 1.7f : 1.f);
	if (bStealth) Damage *= 4.f;
	if (const auto* Player = Cast<ABaganCharacter>(Source))
	{
		const auto* Hero = Player->GetGameInstance()->GetSubsystem<UProtagonistSubsystem>();
		if (!EquippedWeapon || EquippedWeapon->WeaponType == EBaganWeaponType::UnarmedLethwei) Damage *= Hero->LethweiBonus();
		if (bRanged) Damage *= Hero->BowBonus();
		if (bStealth && EquippedWeapon->WeaponType == EBaganWeaponType::ConcealedDagger) Damage *= Hero->DaggerBonus();
		if (Cast<ABaganNPC>(Target)) Player->GetWantedComponent()->AddHeat(.8f);
	}
	TargetVitals->ApplyBaganDamage(Damage, Source, Defense ? Defense->ArmorTier : EBaganArmorTier::Cloth);
}
