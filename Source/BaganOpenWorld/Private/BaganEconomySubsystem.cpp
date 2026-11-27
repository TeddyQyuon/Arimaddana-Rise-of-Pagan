#include "BaganEconomySubsystem.h"
#include "BaganCharacter.h"
#include "BaganVitalsComponent.h"
#include "BaganCombatComponent.h"

FString UBaganEconomySubsystem::FormatSilverKyatPe(int64 Pe)
{
	return FString::Printf(TEXT("%lld kyat %lld pe"), Pe / 16, Pe % 16);
}

bool UBaganEconomySubsystem::AddSilverPe(int64 Pe)
{
	if (Pe < 0 || SilverBalancePe > MAX_int64 - Pe) return false;
	SilverBalancePe += Pe;
	return true;
}

bool UBaganEconomySubsystem::SpendSilverPe(int64 Pe)
{
	if (Pe < 0 || Pe > SilverBalancePe) return false;
	SilverBalancePe -= Pe;
	return true;
}

bool UBaganEconomySubsystem::AddItem(FName ItemId, int32 Qty)
{
	if (ItemId.IsNone() || Qty <= 0 || InventoryCounts.FindRef(ItemId) > MAX_int32 - Qty) return false;
	InventoryCounts.FindOrAdd(ItemId) += Qty;
	return true;
}

bool UBaganEconomySubsystem::BuyItem(const UBaganItemData* Item, int32 Qty)
{
	if (!IsValid(Item) || Item->BaseValuePe < 0 || Qty <= 0) return false;
	const int64 Cost = static_cast<int64>(Item->BaseValuePe) * Qty;
	if (Cost > SilverBalancePe || !AddItem(Item->ItemId, Qty)) return false;
	SilverBalancePe -= Cost;
	return true;
}

bool UBaganEconomySubsystem::SellItem(const UBaganItemData* Item, int32 Qty, float BarterMultiplier)
{
	if (!IsValid(Item) || Item->ItemId.IsNone() || Qty <= 0 || Item->BaseValuePe < 0 ||
		!FMath::IsFinite(BarterMultiplier) || BarterMultiplier <= 0.f) return false;
	int32* Count = InventoryCounts.Find(Item->ItemId);
	if (!Count || *Count < Qty) return false;
	const double Proceeds = static_cast<double>(static_cast<int64>(Item->BaseValuePe) * Qty) * BarterMultiplier;
	if (Proceeds >= static_cast<double>(MAX_int64) || !AddSilverPe(static_cast<int64>(Proceeds))) return false;
	*Count -= Qty;
	if (*Count == 0) InventoryCounts.Remove(Item->ItemId);
	return true;
}

bool UBaganEconomySubsystem::ConsumeItem(const UBaganItemData* Item, ABaganCharacter* Character)
{
	if (!IsValid(Character) || !IsValid(Item) || (Item->Category != EBaganItemCategory::GrainAndFood &&
		Item->Category != EBaganItemCategory::HerbAndRemedy) || Character->GetGameInstance() != GetGameInstance()) return false;
	auto* Vitals = Character->Vitals.Get();
	if (Vitals->CurrentHealth <= 0 || (Item->HealthRestore <= 0 && Item->StaminaRestore <= 0)) return false;
	int32* Count = InventoryCounts.Find(Item->ItemId);
	if (!Count || *Count < 1) return false;
	if (--*Count == 0) InventoryCounts.Remove(Item->ItemId);
	Vitals->SetVitals(Vitals->CurrentHealth + FMath::Max(0.f, Item->HealthRestore),
		Vitals->CurrentStamina + FMath::Max(0.f, Item->StaminaRestore));
	return true;
}

UBaganItemData* UBaganEconomySubsystem::FindItem(FName ItemId)
{
	auto* Item = LoadObject<UBaganItemData>(nullptr, *FString::Printf(TEXT("/Game/Data/Items/DA_%s.DA_%s"), *ItemId.ToString(), *ItemId.ToString()));
	return Item && Item->ItemId == ItemId ? Item : nullptr;
}

bool UBaganEconomySubsystem::EquipItem(FName ItemId, ABaganCharacter* Character)
{
	if (!IsValid(Character) || InventoryCounts.FindRef(ItemId) <= 0 || Character->GetGameInstance() != GetGameInstance()) return false;
	if (ItemId == TEXT("PaLeKwePlate") || ItemId == TEXT("WrappedSash"))
	{
		Character->Combat->ArmorTier = ItemId == TEXT("WrappedSash") ? EBaganArmorTier::WrappedSash : EBaganArmorTier::PaLeKwePlate;
		return true;
	}
	auto* Weapon = LoadObject<UBaganWeaponData>(nullptr, *FString::Printf(TEXT("/Game/Data/Weapons/DA_%s.DA_%s"), *ItemId.ToString(), *ItemId.ToString()));
	if (!Weapon || Weapon->WeaponId != ItemId) return false;
	Character->Combat->ForceSheatheWeapon();
	Character->Combat->EquippedWeapon = Weapon;
	return true;
}
