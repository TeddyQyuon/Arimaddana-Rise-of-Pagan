#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Engine/DataTable.h"
#include "BaganTypes.h"
#include "PalmLeafJournalWidget.generated.h"

USTRUCT(BlueprintType)
struct BAGANOPENWORLD_API FHistoricalCodexEntry : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FName EntryId;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FText Title;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FText ChronicleAccount;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FText ArchaeologicalNote;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	EBaganRegion Region = EBaganRegion::WalledCity;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	bool bUnlocked = true;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	EBaganWorldPhase AvailableFrom = EBaganWorldPhase::Act1_1056_PaganWalls;
};
UCLASS()
class BAGANOPENWORLD_API UPalmLeafJournalWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintPure, Category="Bagan")
	UBaganMissionData* ActiveMission() const;
	UFUNCTION(BlueprintPure, Category="Bagan")
	TArray<FName> CompletedMissionIds() const;
	UFUNCTION(BlueprintPure, Category="Bagan")
	TArray<FHistoricalCodexEntry> UnlockedCodexEntries() const;
	UFUNCTION(BlueprintPure, Category="Bagan")
	FString SilverBalance() const;
	UFUNCTION(BlueprintPure, Category="Bagan")
	EBaganWorldPhase WorldPhase() const;
	UFUNCTION(BlueprintCallable, Category="Bagan")
	void RefreshJournal();
	UFUNCTION(BlueprintImplementableEvent, Category="Journal")
	void OnJournalRefreshed();
protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual FReply NativeOnKeyDown(const FGeometry& Geometry, const FKeyEvent& KeyEvent) override;
private:
	UFUNCTION()
	void MissionChanged(UBaganMissionData* Mission);
	UFUNCTION()
	void PhaseChanged(EBaganWorldPhase Phase);
	UPROPERTY(Transient)
	TObjectPtr<class UTextBlock> Summary;
};
