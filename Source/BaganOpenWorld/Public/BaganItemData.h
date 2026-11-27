#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "BaganItemData.generated.h"

UENUM(BlueprintType)
enum class EBaganItemCategory : uint8
{
	GrainAndFood,
	TradeGood,
	HerbAndRemedy,
	Manuscript,
	Equipment,
	Offering
};
UCLASS(BlueprintType)
class BAGANOPENWORLD_API UBaganItemData : public UPrimaryDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FName ItemId;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FText DisplayName;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FText Description;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	int32 BaseValuePe = 0;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	float WeightKg = 0.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	float HealthRestore = 0.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	float StaminaRestore = 0.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	EBaganItemCategory Category = EBaganItemCategory::TradeGood;
};
