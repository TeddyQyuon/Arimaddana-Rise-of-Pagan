#include "BaganActivitySite.h"
#include "Engine/World.h"
#include "BaganCharacter.h"
#include "BaganEconomySubsystem.h"
#include "BaganSaveSubsystem.h"
#include "MissionSubsystem.h"
#include "ProtagonistSubsystem.h"
#include "RoyalAlarmSubsystem.h"
#include "Components/BoxComponent.h"
#include "Engine/GameInstance.h"

ABaganActivitySite::ABaganActivitySite()
{
	InteractionBounds = CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionBounds"));
	SetRootComponent(InteractionBounds);
	InteractionBounds->SetBoxExtent(FVector(50,50,80));
	InteractionBounds->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	InteractionBounds->SetCollisionResponseToAllChannels(ECR_Ignore);
	InteractionBounds->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}

FText ABaganActivitySite::GetInteractPrompt_Implementation() const
{
	return Prompt.IsEmpty() ? NSLOCTEXT("Bagan", "SiteInteract", "Inspect") : Prompt;
}

void ABaganActivitySite::Interact_Implementation(AActor* InstigatorActor)
{
	auto* Hero = Cast<ABaganCharacter>(InstigatorActor);
	if (!Hero) return;
	auto* Game = GetGameInstance();
	auto* Missions = Game->GetSubsystem<UMissionSubsystem>();
	auto* Economy = Game->GetSubsystem<UBaganEconomySubsystem>();
	bool bSuccess = false;
	switch (SiteUse)
	{
	case EBaganSiteUse::OfferMission:
		bSuccess = Missions->StartMission(Missions->FindMission(RecordId));
		break;
	case EBaganSiteUse::CompleteObjective:
		bSuccess = Missions->GetActiveMission() && Missions->GetActiveMission()->MissionId == RecordId && Missions->CompleteMission();
		break;
	case EBaganSiteUse::ReadCipher:
		bSuccess = Game->GetSubsystem<UProtagonistSubsystem>()->CanDecryptMonPaliCiphers() &&
			Missions->GetActiveMission() && Missions->GetActiveMission()->MissionId == RecordId && Missions->CompleteMission();
		break;
	case EBaganSiteUse::BuyGoods:
		bSuccess = Economy->BuyItem(Economy->FindItem(RecordId), Quantity);
		break;
	case EBaganSiteUse::SellGoods:
		bSuccess = Economy->SellItem(Economy->FindItem(RecordId), Quantity, .75f);
		break;
	case EBaganSiteUse::UseRemedy:
		bSuccess = Economy->ConsumeItem(Economy->FindItem(RecordId), Hero);
		break;
	case EBaganSiteUse::EquipGear:
		bSuccess = Economy->EquipItem(RecordId, Hero);
		break;
	case EBaganSiteUse::ChangeDisguise:
		bSuccess = GetWorld()->GetSubsystem<URoyalAlarmSubsystem>()->ApplyDisguiseReset(Hero);
		break;
	case EBaganSiteUse::SaveRest:
		bSuccess = Game->GetSubsystem<UBaganSaveSubsystem>()->SaveToSlot(SaveSlot);
		break;
	case EBaganSiteUse::LoadRest:
		bSuccess = Game->GetSubsystem<UBaganSaveSubsystem>()->LoadFromSlot(SaveSlot);
		break;
	}
	Hero->RefreshJournalIfOpen();
	OnSiteResult(bSuccess);
}
