#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"
#include "BaganCharacter.h"
#include "BaganClimbingComponent.h"
#include "BaganCombatComponent.h"
#include "BaganEconomySubsystem.h"
#include "BaganMountPawn.h"
#include "BaganBoatPawn.h"
#include "BaganRiddenPawn.h"
#include "BaganSaveGame.h"
#include "Components/BoxComponent.h"
#include "BaganNPC.h"
#include "BaganPhaseProbe.h"
#include "BaganSaveSubsystem.h"
#include "BaganVitalsComponent.h"
#include "DayNightManager.h"
#include "MissionSubsystem.h"
#include "ProtagonistSubsystem.h"
#include "RoyalAlarmSubsystem.h"
#include "TempleSite.h"
#include "WantedLevelComponent.h"
#include "WorldStateSubsystem.h"
#include "Components/CapsuleComponent.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Engine/URL.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/ScopeExit.h"
#include "UObject/UnrealType.h"
#include "UObject/Package.h"

namespace
{
struct FBaganTestWorld
{
	UGameInstance* Game = nullptr;
	UWorld* World = nullptr;
	ABaganCharacter* Hero = nullptr;
	APlayerController* PC = nullptr;

	FBaganTestWorld()
	{
		Game = NewObject<UGameInstance>(GEngine);
		Game->InitializeStandalone(NAME_None, nullptr);
		UWorld* InitialWorld = Game->GetWorld();
		World = UWorld::CreateWorld(EWorldType::Game, false, TEXT("BaganAutomationPlain"), CreatePackage(*FString::Printf(TEXT("/Temp/BaganTest_%s/BaganAutomationPlain"), *FGuid::NewGuid().ToString())));
		Game->GetWorldContext()->SetCurrentWorld(World);
		World->SetGameInstance(Game);
		InitialWorld->DestroyWorld(false);
		FURL URL;
		World->SetGameMode(URL);
		World->InitializeActorsForPlay(URL);
		World->BeginPlay();
		PC = World->SpawnActor<APlayerController>();
		Hero = Spawn<ABaganCharacter>(FVector(4000,0,120));
		PC->Possess(Hero);
		check(World->GetGameInstance() == Game);
	}

	template<typename T>
	T* Spawn(FVector Location)
	{
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		return World->SpawnActor<T>(T::StaticClass(), Location, FRotator::ZeroRotator, Params);
	}

	~FBaganTestWorld()
	{
		World->BeginTearingDown();
		Game->Shutdown();
		GEngine->DestroyWorldContext(World);
		World->DestroyWorld(false);
	}
};

constexpr auto Flags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter;

UBaganMissionData* MakeMission(FName Id, int32 Reward)
{
	auto* Mission = NewObject<UBaganMissionData>();
	Mission->MissionId = Id;
	Mission->CashReward = Reward;
	return Mission;
}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBaganSanctuaryTest, "BaganOpenWorld.Sanctuary.Overlaps", Flags)
bool FBaganSanctuaryTest::RunTest(const FString&)
{
	FBaganTestWorld Env;
	auto* Hero = Env.Hero;
	Env.Spawn<ATempleSite>(FVector::ZeroVector);
	Env.Spawn<ATempleSite>(FVector(1600,0,0));
	Hero->StartSprint();
	TestEqual(TEXT("Outside sprint speed"), Hero->GetCharacterMovement()->MaxWalkSpeed, 750.f);
	Hero->Combat->DrawOrSheatheWeapon();
	TestTrue(TEXT("Drawn before entry"), Hero->Combat->bWeaponDrawn);
	Hero->GetWantedComponent()->AddHeat(3.f);
	Hero->SetActorLocation(FVector(800,0,120));
	TestTrue(TEXT("Entered both temple bounds"), Hero->IsInSacredZone());
	TestFalse(TEXT("Entry sheathes"), Hero->Combat->bWeaponDrawn);
	TestEqual(TEXT("Entry clears heat"), Hero->GetWantedComponent()->GetCurrentHeat(), 0.f);
	Hero->Combat->DrawOrSheatheWeapon();
	Hero->Combat->PerformHeavyAttack();
	Hero->StartSprint();
	Hero->Jump();
	TestFalse(TEXT("Direct draw rejected"), Hero->Combat->bWeaponDrawn);
	TestFalse(TEXT("Attack rejected"), Hero->Combat->IsInCombat());
	TestEqual(TEXT("Walk enforced"), Hero->GetCharacterMovement()->MaxWalkSpeed, 450.f);
	TestFalse(TEXT("Jump rejected"), Hero->bPressedJump);
	Hero->SetActorLocation(FVector(1800,0,120));
	Hero->SetInSacredZone(false);
	TestTrue(TEXT("Remaining temple protects"), Hero->IsInSacredZone());
	Hero->SetActorLocation(FVector(4000,0,120));
	TestFalse(TEXT("Clear of both bounds"), Hero->IsInSacredZone());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBaganProtectionTest, "BaganOpenWorld.Culture.MonkAndClimbing", Flags)
bool FBaganProtectionTest::RunTest(const FString&)
{
	FBaganTestWorld Env;
	auto* Monk = Env.Spawn<ABaganNPC>(FVector::ZeroVector);
	auto* Role = FindFProperty<FEnumProperty>(ABaganNPC::StaticClass(), TEXT("Role"));
	if (!TestNotNull(TEXT("Reflected NPC role"), Role)) return false;
	Role->GetUnderlyingProperty()->SetIntPropertyValue(Role->ContainerPtrToValuePtr<void>(Monk), static_cast<uint64>(ENPCRole::Monk));
	const float Before = Monk->Vitals->CurrentHealth;
	TestFalse(TEXT("Acquisition ignores monks"), UBaganCombatComponent::IsEligibleTarget(Monk));
	TestEqual(TEXT("Monk rejects vitals damage"), Monk->Vitals->ApplyBaganDamage(30,Env.Hero,EBaganArmorTier::Cloth), 0.f);
	TestEqual(TEXT("Monk rejects engine damage"), UGameplayStatics::ApplyDamage(Monk,25,Env.PC,Env.Hero,nullptr), 0.f);
	TestEqual(TEXT("Health preserved"), Monk->Vitals->CurrentHealth, Before);
	auto* Wall = Env.World->SpawnActor<AActor>();
	Wall->Tags.Add(TEXT("Bagan.Climb.CityWall"));
	TestTrue(TEXT("Ordinary wall"), Env.Hero->Climbing->CanClimbActor(Wall));
	Wall->Tags.Add(TEXT("Bagan.NoClimb.EnshrinedStupa"));
	TestFalse(TEXT("Veto wins"), Env.Hero->Climbing->CanClimbActor(Wall));
	auto* Temple = Env.Spawn<ATempleSite>(FVector(9000,0,0));
	Temple->Tags.Add(TEXT("Bagan.Climb.CityWall"));
	TestFalse(TEXT("Temple veto wins"), Env.Hero->Climbing->CanClimbActor(Temple));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBaganMissionTest, "BaganOpenWorld.Campaign.Payout", Flags)
bool FBaganMissionTest::RunTest(const FString&)
{
	FBaganTestWorld Env;
	auto* Missions = Env.Game->GetSubsystem<UMissionSubsystem>();
	auto* Economy = Env.Game->GetSubsystem<UBaganEconomySubsystem>();
	auto* First = MakeMission(TEXT("M01"), 12);
	auto* Second = MakeMission(TEXT("M02"), 8);
	Second->PrerequisiteMissions.Add(First->MissionId);
	TestFalse(TEXT("Prerequisite enforced"), Missions->StartMission(Second));
	TestTrue(TEXT("First started"), Missions->StartMission(First));
	TestTrue(TEXT("First completed"), Missions->CompleteMission());
	TestTrue(TEXT("History retained"), Missions->IsMissionCompleted(First->MissionId));
	TestEqual(TEXT("Legacy cash"), Missions->GetPlayerCash(), int64(12));
	TestEqual(TEXT("Silver by weight"), Economy->SilverBalancePe, int64(192));
	Missions->OnMissionCompleted.Broadcast(First);
	TestFalse(TEXT("Duplicate completion rejected"), Missions->CompleteMission());
	TestFalse(TEXT("Completed mission cannot restart"), Missions->StartMission(First));
	TestEqual(TEXT("No repeated reward"), Economy->SilverBalancePe, int64(192));
	TestTrue(TEXT("Second unlocked"), Missions->StartMission(Second));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBaganTradeTest, "BaganOpenWorld.Trade.AtomicPurchase", Flags)
bool FBaganTradeTest::RunTest(const FString&)
{
	FBaganTestWorld Env;
	auto* Economy = Env.Game->GetSubsystem<UBaganEconomySubsystem>();
	auto* Paddy = NewObject<UBaganItemData>();
	Paddy->ItemId = TEXT("PaddyBasket");
	Paddy->BaseValuePe = 8;
	TestEqual(TEXT("Pe formatting"), Economy->FormatSilverKyatPe(200), FString(TEXT("12 kyat 8 pe")));
	TestTrue(TEXT("Initial silver"), Economy->AddSilverPe(20));
	TestTrue(TEXT("Buy two baskets"), Economy->BuyItem(Paddy, 2));
	TestFalse(TEXT("Insufficient silver"), Economy->BuyItem(Paddy, 1));
	TestEqual(TEXT("Balance after rejection"), Economy->SilverBalancePe, int64(4));
	TestEqual(TEXT("Stock after rejection"), Economy->InventoryCounts.FindRef(Paddy->ItemId), 2);
	TestFalse(TEXT("Oversell rejected"), Economy->SellItem(Paddy, 3, 1.f));
	TestFalse(TEXT("Silver overflow rejected"), Economy->AddSilverPe(MAX_int64));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBaganPhaseTest, "BaganOpenWorld.Campaign.PhaseSignals", Flags)
bool FBaganPhaseTest::RunTest(const FString&)
{
	FBaganTestWorld Env;
	auto* State = Env.Game->GetSubsystem<UWorldStateSubsystem>();
	auto* Probe = NewObject<UBaganPhaseProbe>();
	State->OnWorldPhaseChanged.AddDynamic(Probe, &UBaganPhaseProbe::Record);
	const auto Rising = EBaganWorldPhase::Act3_1058_ShwesandawRising;
	TestFalse(TEXT("Shwesandaw initially locked"), State->IsLandmarkUnlocked(TEXT("Shwesandaw")));
	TestTrue(TEXT("Phase advances"), State->AdvanceWorldPhase(Rising));
	TestTrue(TEXT("Shwesandaw unlocked"), State->IsLandmarkUnlocked(TEXT("Shwesandaw")));
	TestFalse(TEXT("Duplicate rejected"), State->AdvanceWorldPhase(Rising));
	TestFalse(TEXT("Regression rejected"), State->AdvanceWorldPhase(EBaganWorldPhase::Act1_1056_PaganWalls));
	TestEqual(TEXT("Exactly one signal"), Probe->Calls, 1);
	TestTrue(TEXT("Signal carries phase"), Probe->LastPhase == Rising);
	State->OnWorldPhaseChanged.RemoveDynamic(Probe, &UBaganPhaseProbe::Record);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBaganHeroTest, "BaganOpenWorld.Heroes.SwitchAndRestore", Flags)
bool FBaganHeroTest::RunTest(const FString&)
{
	FBaganTestWorld Env;
	auto* Heroes = Env.Game->GetSubsystem<UProtagonistSubsystem>();
	auto* Hero = Env.Hero;
	auto* Dha = NewObject<UBaganWeaponData>();
	Dha->WeaponId = TEXT("CurvedDha");
	Hero->Combat->EquippedWeapon = Dha;
	Hero->Combat->ArmorTier = EBaganArmorTier::WrappedSash;
	Hero->Vitals->SetVitals(72, 38);
	const FVector Start = Hero->GetActorLocation();
	TestEqual(TEXT("Palm and scaffold"), Heroes->ClimbSpeedBonus(), 1.25f);
	TestEqual(TEXT("Lethwei"), Heroes->LethweiBonus(), 1.20f);
	TestEqual(TEXT("Gallop efficiency"), Heroes->MountedEfficiency(), 1.25f);
	TestTrue(TEXT("First switch"), Heroes->SwitchProtagonist(Hero));
	TestTrue(TEXT("Second hero starts healthy"), Hero->Vitals->CurrentHealth > 0);
	TestEqual(TEXT("Crowd"), Heroes->CrowdDecayBonus(), 1.35f);
	TestEqual(TEXT("Dagger"), Heroes->DaggerBonus(), 1.50f);
	TestEqual(TEXT("Bow"), Heroes->BowBonus(), 1.20f);
	TestTrue(TEXT("Cipher skill"), Heroes->CanDecryptMonPaliCiphers());
	Hero->SetActorLocation(Start + FVector(200,0,0));
	Hero->GetWantedComponent()->AddHeat(2.1f);
	TestFalse(TEXT("Three-star switch rejected"), Heroes->SwitchProtagonist(Hero));
	Hero->GetWantedComponent()->ClearHeat();
	Hero->Combat->PerformLightAttack();
	Hero->Combat->ForceSheatheWeapon();
	TestFalse(TEXT("Combat persists after sheathing"), Heroes->SwitchProtagonist(Hero));
	Heroes->bOverrideAllowStorySwitch = true;
	TestFalse(TEXT("Null always invalid"), Heroes->SwitchProtagonist(nullptr));
	TestTrue(TEXT("Story switch succeeds"), Heroes->SwitchProtagonist(Hero));
	TestTrue(TEXT("Transform restored"), Hero->GetActorLocation().Equals(Start));
	TestEqual(TEXT("Health restored"), Hero->Vitals->CurrentHealth, 72.f);
	TestEqual(TEXT("Stamina restored"), Hero->Vitals->CurrentStamina, 38.f);
	TestTrue(TEXT("Equipment restored"), Hero->Combat->EquippedWeapon == Dha && Hero->Combat->ArmorTier == EBaganArmorTier::WrappedSash);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBaganSaveTest, "BaganOpenWorld.Save.FreshSession", Flags)
bool FBaganSaveTest::RunTest(const FString&)
{
	const FString Slot = TEXT("BaganTest_") + FGuid::NewGuid().ToString();
	ON_SCOPE_EXIT { UGameplayStatics::DeleteGameInSlot(Slot, 0); };
	{
		FBaganTestWorld Env;
		auto* Clock = Env.Spawn<ADayNightManager>(FVector::ZeroVector);
		auto* Missions = Env.Game->GetSubsystem<UMissionSubsystem>();
		auto* Save = Env.Game->GetSubsystem<UBaganSaveSubsystem>();
		auto* First = Missions->FindMission(TEXT("M01"));
		auto* Second = Missions->FindMission(TEXT("M02"));
		if (!TestNotNull(TEXT("Bootstrap M01 before running this suite"), First) || !TestNotNull(TEXT("M02 asset"), Second)) return false;
		if (!Missions->StartMission(First) || !Missions->CompleteMission() || !Missions->StartMission(Second)) return false;
		Clock->SetTimeOfDay(13.5f);
		Clock->SetSeason(EBaganSeason::Monsoon);
		Env.Hero->Vitals->SetVitals(61, 47);
		auto* Economy = Env.Game->GetSubsystem<UBaganEconomySubsystem>();
		Economy->AddItem(TEXT("RecurveBow"), 1);
		if (!TestTrue(TEXT("Equip generated bow"), Economy->EquipItem(TEXT("RecurveBow"), Env.Hero))) return false;
		Env.Game->GetSubsystem<UWorldStateSubsystem>()->AdvanceWorldPhase(EBaganWorldPhase::Act2_1057_ThatonExpedition);
		Env.Game->GetSubsystem<UBaganEconomySubsystem>()->AddItem(TEXT("PaddyBasket"), 2);
		Env.Hero->GetWantedComponent()->AddHeat(.1f);
		TestFalse(TEXT("Save veto enforced inside writer"), Save->SaveToSlot(Slot));
		Env.Hero->GetWantedComponent()->ClearHeat();
		if (!TestTrue(TEXT("Write slot"), Save->SaveToSlot(Slot))) return false;
	}
	FBaganTestWorld Env;
	auto* Clock = Env.Spawn<ADayNightManager>(FVector::ZeroVector);
	if (!TestTrue(TEXT("Load with fresh subsystems"), Env.Game->GetSubsystem<UBaganSaveSubsystem>()->LoadFromSlot(Slot))) return false;
	auto* Missions = Env.Game->GetSubsystem<UMissionSubsystem>();
	auto* Economy = Env.Game->GetSubsystem<UBaganEconomySubsystem>();
	TestTrue(TEXT("M01 retained"), Missions->IsMissionCompleted(TEXT("M01")));
	TestTrue(TEXT("Active asset resolved"), Missions->GetActiveMission() && Missions->GetActiveMission()->MissionId == TEXT("M02"));
	TestEqual(TEXT("No payout on load"), Economy->SilverBalancePe, Missions->GetPlayerCash()*16);
	TestEqual(TEXT("Legacy reward preserved"), Missions->GetPlayerCash(), int64(50));
	TestEqual(TEXT("Stock restored"), Economy->InventoryCounts.FindRef(TEXT("PaddyBasket")), 2);
	TestTrue(TEXT("Equipped asset resolved"), Env.Hero->Combat->EquippedWeapon && Env.Hero->Combat->EquippedWeapon->WeaponId == TEXT("RecurveBow"));
	TestTrue(TEXT("Phase restored"), Env.Game->GetSubsystem<UWorldStateSubsystem>()->CurrentPhase == EBaganWorldPhase::Act2_1057_ThatonExpedition);
	TestEqual(TEXT("Live health restored"), Env.Hero->Vitals->CurrentHealth, 61.f);
	TestEqual(TEXT("Hour restored"), Clock->GetTimeOfDay(), 13.5f);
	TestTrue(TEXT("Season restored"), Clock->CurrentSeason == EBaganSeason::Monsoon);
	auto* Broken = Cast<UBaganSaveGame>(UGameplayStatics::LoadGameFromSlot(Slot, 0));
	if (!TestNotNull(TEXT("Read back slot payload"), Broken)) return false;
	Broken->ProtagonistSnapshots.FindChecked(Broken->ActiveProtagonist).EquippedWeaponId = TEXT("WrongWeapon");
	Broken->SilverBalancePe = 0;
	UGameplayStatics::SaveGameToSlot(Broken, Slot, 0);
	const int64 Before = Economy->SilverBalancePe;
	TestFalse(TEXT("Invalid equipment rejects entire slot"), Env.Game->GetSubsystem<UBaganSaveSubsystem>()->LoadFromSlot(Slot));
	TestEqual(TEXT("Invalid load leaves silver intact"), Economy->SilverBalancePe, Before);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBaganPossessionTest, "BaganOpenWorld.Travel.RiderAndAlarm", Flags)
bool FBaganPossessionTest::RunTest(const FString&)
{
	FBaganTestWorld Env;
	auto* Ground = Env.World->SpawnActor<AActor>();
	auto* Floor = NewObject<UBoxComponent>(Ground);
	Ground->SetRootComponent(Floor);
	Floor->SetBoxExtent(FVector(6000,1000,20));
	Floor->SetCollisionProfileName(TEXT("BlockAll"));
	Floor->RegisterComponent();
	auto* Hero = Env.Hero;
	auto* Pony = Env.Spawn<ABaganMountPawn>(FVector(4160,0,110));
	auto* Alarm = Env.World->GetSubsystem<URoyalAlarmSubsystem>();
	Alarm->RefreshPlayer();
	Hero->GetWantedComponent()->AddHeat(3.2f);
	Hero->SetInSacredZone(true);
	IBaganInteractable::Execute_Interact(Pony, Hero);
	TestTrue(TEXT("Sanctuary blocks direct boarding"), Env.PC->GetPawn() == Hero);
	Hero->SetInSacredZone(false);
	IBaganInteractable::Execute_Interact(Pony, Hero);
	TestTrue(TEXT("Mount possessed"), Env.PC->GetPawn() == Pony);
	TestTrue(TEXT("Resolved rider"), ABaganRiddenPawn::ResolveRider(Env.PC->GetPawn()) == Hero);
	TestTrue(TEXT("Rider collision suspended"), !Hero->GetActorEnableCollision());
	TestTrue(TEXT("Mounted rider retains gate and blockade tier"), Alarm->AreCityGatesLocked() && Alarm->IsRiverBlockadeActive());
	Pony->Dismount();
	TestTrue(TEXT("Grounded dismount restores possession"), Env.PC->GetPawn() == Hero && Hero->GetActorEnableCollision());

	auto* Boat = Env.Spawn<ABaganBoatPawn>(Hero->GetActorLocation()+FVector(180,0,0));
	IBaganInteractable::Execute_Interact(Boat, Hero);
	Boat->Disembark();
	TestTrue(TEXT("No shore keeps rider aboard"), Env.PC->GetPawn() == Boat);
	Boat->ShorePoints.Add(Boat->GetActorLocation()+FVector(200,0,0));
	Boat->Disembark();
	TestTrue(TEXT("Safe shore returns rider"), Env.PC->GetPawn() == Hero);
	IBaganInteractable::Execute_Interact(Boat, Hero);
	Boat->Destroy();
	TestTrue(TEXT("Destroyed craft releases rider"), Env.PC->GetPawn() == Hero && Hero->GetActorEnableCollision());

	auto* Wanted = Hero->GetWantedComponent();
	AActor* WatchA = Env.World->SpawnActor<AActor>();
	AActor* WatchB = Env.World->SpawnActor<AActor>();
	Wanted->SetObserver(WatchA, true);
	Wanted->SetObserver(WatchB, true);
	Wanted->SetObserver(WatchA, false);
	TestFalse(TEXT("Second guard still sees disguise"), Alarm->ApplyDisguiseReset(Hero));
	Wanted->SetObserver(WatchB, false);
	TestTrue(TEXT("Unseen disguise clears alarm"), Alarm->ApplyDisguiseReset(Hero));
	TestFalse(TEXT("City gates open again"), Alarm->AreCityGatesLocked());
	return true;
}

#endif
