#include "PalmLeafJournalWidget.h"
#include "BaganEconomySubsystem.h"
#include "BaganCharacter.h"
#include "GameFramework/PlayerController.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputSubsystems.h"
#include "Input/Reply.h"
#include "InputCoreTypes.h"
#include "WorldStateSubsystem.h"
#include "MissionSubsystem.h"
#include "Blueprint/WidgetTree.h"
#include "Components/TextBlock.h"
#include "Components/ScrollBox.h"
#include "Engine/GameInstance.h"

TSharedRef<SWidget> UPalmLeafJournalWidget::RebuildWidget()
{
	if (!WidgetTree->RootWidget)
	{
		Summary = WidgetTree->ConstructWidget<UTextBlock>();
		Summary->SetAutoWrapText(true);
		auto* Scroll = WidgetTree->ConstructWidget<UScrollBox>();
		Scroll->AddChild(Summary);
		WidgetTree->RootWidget = Scroll;
	}
	return Super::RebuildWidget();
}

void UPalmLeafJournalWidget::NativeConstruct()
{
	Super::NativeConstruct();
	SetIsFocusable(true);
	if (auto* Game = GetGameInstance())
	{
		auto* Missions = Game->GetSubsystem<UMissionSubsystem>();
		Missions->OnMissionStarted.AddUniqueDynamic(this, &UPalmLeafJournalWidget::MissionChanged);
		Missions->OnMissionCompleted.AddUniqueDynamic(this, &UPalmLeafJournalWidget::MissionChanged);
		Game->GetSubsystem<UWorldStateSubsystem>()->OnWorldPhaseChanged.AddUniqueDynamic(this, &UPalmLeafJournalWidget::PhaseChanged);
	}
	RefreshJournal();
}

UBaganMissionData* UPalmLeafJournalWidget::ActiveMission() const
{
	return GetGameInstance()->GetSubsystem<UMissionSubsystem>()->GetActiveMission();
}

TArray<FName> UPalmLeafJournalWidget::CompletedMissionIds() const
{
	auto Ids = GetGameInstance()->GetSubsystem<UMissionSubsystem>()->CompletedIds().Array();
	Ids.Sort(FNameLexicalLess());
	return Ids;
}

FString UPalmLeafJournalWidget::SilverBalance() const
{
	auto* Economy = GetGameInstance()->GetSubsystem<UBaganEconomySubsystem>();
	return Economy->FormatSilverKyatPe(Economy->SilverBalancePe);
}

EBaganWorldPhase UPalmLeafJournalWidget::WorldPhase() const
{
	return GetGameInstance()->GetSubsystem<UWorldStateSubsystem>()->CurrentPhase;
}

TArray<FHistoricalCodexEntry> UPalmLeafJournalWidget::UnlockedCodexEntries() const
{
	TArray<FHistoricalCodexEntry> Entries;
	const auto* Table = LoadObject<UDataTable>(nullptr, TEXT("/Game/Data/DT_HistoricalCodex.DT_HistoricalCodex"));
	if (!Table || Table->GetRowStruct() != FHistoricalCodexEntry::StaticStruct()) return Entries;
	Table->ForeachRow<FHistoricalCodexEntry>(TEXT("Journal"), [&](const FName&, const FHistoricalCodexEntry& Entry)
	{
		if (Entry.bUnlocked && WorldPhase() >= Entry.AvailableFrom) Entries.Add(Entry);
	});
	Entries.Sort([](const FHistoricalCodexEntry& A, const FHistoricalCodexEntry& B){ return A.EntryId.LexicalLess(B.EntryId); });
	return Entries;
}

void UPalmLeafJournalWidget::RefreshJournal()
{
	if (Summary)
	{
		FString Text = TEXT("Palm-leaf journal\n") + SilverBalance();
		if (auto* Mission = ActiveMission()) Text += TEXT("\n") + Mission->Title.ToString() + TEXT("\n") + Mission->Description.ToString();
		for (FName Id : CompletedMissionIds()) Text += TEXT("\nCompleted  ") + Id.ToString();
		for (const auto& Entry : UnlockedCodexEntries())
			Text += TEXT("\n\n") + Entry.Title.ToString() + TEXT("\n") + Entry.ChronicleAccount.ToString() + TEXT("\n") + Entry.ArchaeologicalNote.ToString();
		Summary->SetText(FText::FromString(Text));
	}
	OnJournalRefreshed();
}

void UPalmLeafJournalWidget::NativeDestruct()
{
	if (auto* Game = GetGameInstance())
	{
		auto* Missions = Game->GetSubsystem<UMissionSubsystem>();
		Missions->OnMissionStarted.RemoveDynamic(this, &UPalmLeafJournalWidget::MissionChanged);
		Missions->OnMissionCompleted.RemoveDynamic(this, &UPalmLeafJournalWidget::MissionChanged);
		Game->GetSubsystem<UWorldStateSubsystem>()->OnWorldPhaseChanged.RemoveDynamic(this, &UPalmLeafJournalWidget::PhaseChanged);
	}
	Super::NativeDestruct();
}

void UPalmLeafJournalWidget::MissionChanged(UBaganMissionData* Mission) { RefreshJournal(); }
void UPalmLeafJournalWidget::PhaseChanged(EBaganWorldPhase Phase) { RefreshJournal(); }

FReply UPalmLeafJournalWidget::NativeOnKeyDown(const FGeometry& Geometry, const FKeyEvent& KeyEvent)
{
	if (auto* Hero = Cast<ABaganCharacter>(GetOwningPlayerPawn()))
	{
		auto* Input = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetOwningLocalPlayer());
		if (KeyEvent.GetKey() == EKeys::Escape || (Input && Input->QueryKeysMappedToAction(Hero->GetJournalAction()).Contains(KeyEvent.GetKey())))
		{
			Hero->CloseJournal();
			return FReply::Handled();
		}
	}
	return Super::NativeOnKeyDown(Geometry, KeyEvent);
}
