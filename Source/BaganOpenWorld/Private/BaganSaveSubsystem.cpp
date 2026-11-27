#include "BaganSaveSubsystem.h"
#include "BaganSaveGame.h"
#include "BaganCharacter.h"
#include "BaganClimbingComponent.h"
#include "BaganCombatComponent.h"
#include "BaganVitalsComponent.h"
#include "BaganEconomySubsystem.h"
#include "BaganRiddenPawn.h"
#include "BaganMountPawn.h"
#include "Components/CapsuleComponent.h"
#include "TempleSite.h"
#include "DayNightManager.h"
#include "Engine/GameInstance.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "MissionSubsystem.h"
#include "ProtagonistSubsystem.h"
#include "WantedLevelComponent.h"
#include "WorldStateSubsystem.h"

namespace
{
ADayNightManager* FindClock(UWorld* World)
{
	TActorIterator<ADayNightManager> It(World);
	return It ? *It : nullptr;
}

UBaganMissionData* ResolveMission(const UBaganSaveGame& Save, FName Id, const UMissionSubsystem& Missions)
{
	if (const auto* Reference = Save.MissionAssets.Find(Id))
		if (auto* Data = Reference->LoadSynchronous()) return Data->MissionId == Id ? Data : nullptr;
	return Missions.FindMission(Id);
}

bool ValidSnapshot(const FProtagonistSnapshot& Snapshot, const UBaganVitalsComponent& Vitals)
{
	if (Snapshot.Transform.ContainsNaN() || !Snapshot.Transform.GetRotation().IsNormalized() ||
		Snapshot.Transform.GetScale3D().GetMin() <= 0 || !FMath::IsFinite(Snapshot.Health) || !FMath::IsFinite(Snapshot.Stamina) ||
		Snapshot.Health < 0 || Snapshot.Health > Vitals.MaxHealth || Snapshot.Stamina < 0 || Snapshot.Stamina > Vitals.MaxStamina ||
		Snapshot.ArmorTier > EBaganArmorTier::PaLeKwePlate || Snapshot.ActiveRegion > EBaganRegion::Kyaukse) return false;
	if (Snapshot.WeaponAsset.IsNull()) return Snapshot.EquippedWeaponId.IsNone();
	auto* Weapon = Snapshot.WeaponAsset.LoadSynchronous();
	return Weapon && !Snapshot.EquippedWeaponId.IsNone() && Weapon->WeaponId == Snapshot.EquippedWeaponId;
}

bool Validate(const UBaganSaveGame& Save, const UBaganVitalsComponent& Vitals, const UMissionSubsystem& Missions)
{
	if ((Save.bWasRiding && (Save.SafeLanding.ContainsNaN() || Save.RiddenTransform.ContainsNaN() || !Save.RiddenTransform.GetRotation().IsNormalized() || Save.RiddenActorName.IsNone())) || Save.FormatVersion != 1 || Save.ActiveProtagonist > EBaganProtagonistId::MiThaw ||
		!Save.ProtagonistSnapshots.Contains(Save.ActiveProtagonist) || Save.SavedWorldPhase > EBaganWorldPhase::Epilogue_1060_MyinkabaMonQuarter ||
		Save.SavedSeason > EBaganSeason::Monsoon || Save.SilverBalancePe < 0 || Save.LegacyCash < 0 ||
		!FMath::IsFinite(Save.SavedTimeOfDay) || Save.SavedTimeOfDay < 0 || Save.SavedTimeOfDay >= 24) return false;
	for (const auto& Pair : Save.ProtagonistSnapshots)
		if (Pair.Key > EBaganProtagonistId::MiThaw || !ValidSnapshot(Pair.Value, Vitals)) return false;
	for (const auto& Pair : Save.InventoryCounts)
		if (Pair.Key.IsNone() || Pair.Value <= 0) return false;
	TSet<FName> All = Save.CompletedMissions;
	if (!Save.ActiveMissionId.IsNone())
	{
		if (All.Contains(Save.ActiveMissionId)) return false;
		All.Add(Save.ActiveMissionId);
	}
	for (FName Id : All)
	{
		const auto* Mission = ResolveMission(Save, Id, Missions);
		if (!Mission || Id.IsNone()) return false;
		for (FName Required : Mission->PrerequisiteMissions)
			if (Required == Id || !Save.CompletedMissions.Contains(Required)) return false;
	}
	return true;
}
}

bool UBaganSaveSubsystem::CanManualSave(const ABaganCharacter* PlayerChar) const
{
	return IsValid(PlayerChar) && PlayerChar->GetGameInstance() == GetGameInstance() &&
		!PlayerChar->Combat->IsInCombat() && PlayerChar->GetWantedComponent()->GetWantedStars() == 0;
}

bool UBaganSaveSubsystem::SaveToSlot(const FString& Slot, int32 UserIndex)
{
	auto* Player = ABaganRiddenPawn::ResolveRider(UGameplayStatics::GetPlayerPawn(this, 0));
	auto* Clock = FindClock(GetWorld());
	if (Slot.IsEmpty() || UserIndex < 0 || !Clock || !CanManualSave(Player)) return false;
	auto* Game = GetGameInstance();
	auto* Heroes = Game->GetSubsystem<UProtagonistSubsystem>();
	auto* Economy = Game->GetSubsystem<UBaganEconomySubsystem>();
	auto* Missions = Game->GetSubsystem<UMissionSubsystem>();
	auto* State = Game->GetSubsystem<UWorldStateSubsystem>();
	auto* Save = CastChecked<UBaganSaveGame>(UGameplayStatics::CreateSaveGameObject(UBaganSaveGame::StaticClass()));
	Save->MapPackage = FName(*UGameplayStatics::GetCurrentLevelName(this, true));
	Save->ActiveProtagonist = Heroes->ActiveProtagonist;
	Save->ProtagonistSnapshots = Heroes->ProtagonistSnapshots;
	Save->ProtagonistSnapshots.Add(Heroes->ActiveProtagonist, Heroes->Capture(Player));
	if (const auto* Seat = Cast<ABaganRiddenPawn>(Player->GetAttachParentActor()))
	{
		Save->bWasRiding = true;
		Save->SafeLanding = Seat->GetBoardingLocation();
		Save->RiddenActorName = Seat->GetFName();
		Save->RiddenTransform = Seat->GetActorTransform();
	}
	Save->CompletedMissions = Missions->CompletedMissions;
	Save->ActiveMissionId = Missions->ActiveMission ? Missions->ActiveMission->MissionId : NAME_None;
	Save->MissionAssets = Missions->MissionAssets;
	Save->LegacyCash = Missions->PlayerCash;
	Save->SilverBalancePe = Economy->SilverBalancePe;
	Save->InventoryCounts = Economy->InventoryCounts;
	Save->SavedTimeOfDay = Clock->GetTimeOfDay();
	Save->SavedSeason = Clock->CurrentSeason;
	Save->SavedWorldPhase = State->CurrentPhase;
	Save->UnlockedStoryFlags = State->UnlockedStoryFlags;
	return Validate(*Save, *Player->Vitals, *Missions) && UGameplayStatics::SaveGameToSlot(Save, Slot, UserIndex);
}

bool UBaganSaveSubsystem::LoadFromSlot(const FString& Slot, int32 UserIndex)
{
	if (Slot.IsEmpty() || UserIndex < 0) return false;
	APawn* Pawn = UGameplayStatics::GetPlayerPawn(this, 0);
	auto* Player = ABaganRiddenPawn::ResolveRider(Pawn);
	auto* Clock = FindClock(GetWorld());
	const auto* Save = Cast<UBaganSaveGame>(UGameplayStatics::LoadGameFromSlot(Slot, UserIndex));
	auto* Game = GetGameInstance();
	auto* Missions = Game->GetSubsystem<UMissionSubsystem>();
	if (!Player || !Clock || !Save || Save->MapPackage != FName(*UGameplayStatics::GetCurrentLevelName(this, true)) ||
		!Validate(*Save, *Player->Vitals, *Missions)) return false;
	ABaganRiddenPawn* SavedSeat = nullptr;
	if (Save->bWasRiding)
	{
		for (TActorIterator<ABaganRiddenPawn> It(GetWorld()); It; ++It)
			if (It->GetFName() == Save->RiddenActorName) { SavedSeat = *It; break; }
		if (!SavedSeat || (SavedSeat != Pawn && (SavedSeat->Rider || SavedSeat->GetController()))) return false;
		const FVector SeatPosition = Save->RiddenTransform.GetLocation();
		if (SavedSeat->IsA<ABaganMountPawn>() && ATempleSite::BlocksPath(GetWorld(), SeatPosition, SeatPosition,
			SavedSeat->Hull->GetScaledCapsuleRadius(), SavedSeat->Hull->GetScaledCapsuleHalfHeight())) return false;
	}
	auto* Active = Save->ActiveMissionId.IsNone() ? nullptr : ResolveMission(*Save, Save->ActiveMissionId, *Missions);
	auto* Heroes = Game->GetSubsystem<UProtagonistSubsystem>();
	auto* Economy = Game->GetSubsystem<UBaganEconomySubsystem>();
	auto* State = Game->GetSubsystem<UWorldStateSubsystem>();
	if (auto* Seat = Cast<ABaganRiddenPawn>(Pawn)) Seat->RestoreRiderForLoad();
	Player->Climbing->StopClimb();
	Player->StopSprint();
	Player->SetInSacredZone(false);
	Player->GetWantedComponent()->ClearHeat();
	Missions->ActiveMission = Active;
	Missions->CompletedMissions = Save->CompletedMissions;
	Missions->MissionAssets = Save->MissionAssets;
	Missions->PlayerCash = Save->LegacyCash;
	Economy->SilverBalancePe = Save->SilverBalancePe;
	Economy->InventoryCounts = Save->InventoryCounts;
	Heroes->ActiveProtagonist = Save->ActiveProtagonist;
	Heroes->ProtagonistSnapshots = Save->ProtagonistSnapshots;
	Heroes->bOverrideAllowStorySwitch = false;
	const auto& LiveSnapshot = Heroes->ProtagonistSnapshots.FindChecked(Heroes->ActiveProtagonist);
	Heroes->Restore(Player, LiveSnapshot);
	if (SavedSeat)
	{
		SavedSeat->SetActorTransform(Save->RiddenTransform, false, nullptr, ETeleportType::TeleportPhysics);
		SavedSeat->BoardForRestore(Player, Save->SafeLanding);
	}
	State->UnlockedStoryFlags = Save->UnlockedStoryFlags;
	State->RestorePhase(Save->SavedWorldPhase);
	Clock->SetTimeOfDay(Save->SavedTimeOfDay);
	Clock->SetSeason(Save->SavedSeason);
	Heroes->OnProtagonistSwitched.Broadcast(Heroes->ActiveProtagonist);
	Player->RefreshJournalIfOpen();
	OnGameRestored.Broadcast();
	return true;
}
