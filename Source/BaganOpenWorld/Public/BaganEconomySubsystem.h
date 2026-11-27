#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "BaganItemData.h"
#include "BaganEconomySubsystem.generated.h"

UCLASS()
class BAGANOPENWORLD_API UBaganEconomySubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	int64 SilverBalancePe = 0;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	TMap<FName, int32> InventoryCounts;
	UFUNCTION(BlueprintPure, Category="Bagan")
	static FString FormatSilverKyatPe(int64 Pe);
	UFUNCTION(BlueprintCallable, Category="Bagan")
	bool AddSilverPe(int64 Pe);
	UFUNCTION(BlueprintCallable, Category="Bagan")
	bool SpendSilverPe(int64 Pe);
	UFUNCTION(BlueprintCallable, Category="Bagan")
	bool BuyItem(const UBaganItemData* Item, int32 Qty);
	UFUNCTION(BlueprintCallable, Category="Bagan")
	bool SellItem(const UBaganItemData* Item, int32 Qty, float BarterMultiplier);
	UFUNCTION(BlueprintCallable, Category="Bagan")
	bool AddItem(FName ItemId, int32 Qty);
	UFUNCTION(BlueprintCallable, Category="Bagan")
	bool ConsumeItem(const UBaganItemData* Item, class ABaganCharacter* Character);
	UFUNCTION(BlueprintCallable, Category="Bagan")
	bool EquipItem(FName ItemId, class ABaganCharacter* Character);
	UFUNCTION(BlueprintCallable, Category="Bagan")
	static UBaganItemData* FindItem(FName ItemId);
};
