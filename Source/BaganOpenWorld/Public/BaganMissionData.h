#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "BaganMissionData.generated.h"

UENUM(BlueprintType)
enum class EBaganRegion : uint8
{
	WalledCity     UMETA(DisplayName = "Arimaddanapura (Walled City)"),
	NyaungU        UMETA(DisplayName = "Nyaung-U"),
	Myinkaba       UMETA(DisplayName = "Myinkaba"),
	Lokananda      UMETA(DisplayName = "Lokananda"),
	EasternPlains  UMETA(DisplayName = "Eastern Plains"),
	Irrawaddy      UMETA(DisplayName = "Irrawaddy River"),
	WestBank       UMETA(DisplayName = "West Bank (Tant Kyi Taung)"),
	MountPopa      UMETA(DisplayName = "Mount Popa"),
	Thaton         UMETA(DisplayName = "Thaton (Instanced)"),
	Kyaukse        UMETA(DisplayName = "Kyaukse (Instanced)")
};

/**
 * Primary Data Asset describing a main story mission or side activity in Arimaddana: Rise of Pagan.
 */
UCLASS(BlueprintType)
class BAGANOPENWORLD_API UBaganMissionData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Mission")
	FString Protagonist;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Mission")
	FText Location;
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mission")
	FName MissionId;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mission")
	FText Title;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mission", meta = (MultiLine = true))
	FText Description;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mission")
	EBaganRegion Region = EBaganRegion::WalledCity;

	/** Reward measured in silver by weight (kyat-tha). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mission", meta = (ClampMin = "0"))
	int32 CashReward = 50;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mission")
	TArray<FName> PrerequisiteMissions;
};
