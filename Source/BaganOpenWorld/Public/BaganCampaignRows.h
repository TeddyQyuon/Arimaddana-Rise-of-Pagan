#pragma once

#include "CoreMinimal.h"
#include "BaganTypes.h"
#include "BaganItemData.h"
#include "Engine/DataTable.h"
#include "BaganCampaignRows.generated.h"

USTRUCT(BlueprintType)
struct BAGANOPENWORLD_API FBaganMissionRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FName MissionId;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FText Title;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FString Protagonist;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FText Location;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	EBaganRegion Region = EBaganRegion::WalledCity;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	int32 SilverRewardKyat = 50;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	TArray<FName> Prerequisites;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FText Objective;
};
USTRUCT(BlueprintType)
struct BAGANOPENWORLD_API FBaganActivityRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FName ActivityId;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FText Title;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FText Objective;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	EBaganRegion Region = EBaganRegion::WalledCity;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	int32 SilverRewardKyat = 0;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FText RewardNote;
};
USTRUCT(BlueprintType)
struct BAGANOPENWORLD_API FBaganPriceRow : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FName ItemId;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FText DisplayName;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FText Description;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	EBaganItemCategory Category = EBaganItemCategory::TradeGood;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	int32 BaseValuePe = 0;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	float WeightKg = 0.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	float HealthRestore = 0.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	float StaminaRestore = 0.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FText PriceBasis;
};
