#pragma once

#include "CoreMinimal.h"
#include "BaganTypes.h"
#include "Engine/DataAsset.h"
#include "BaganWeaponData.generated.h"

UCLASS(BlueprintType)
class BAGANOPENWORLD_API UBaganWeaponData : public UPrimaryDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FName WeaponId;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	FText DisplayName;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	EBaganWeaponType WeaponType = EBaganWeaponType::UnarmedLethwei;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	float BaseDamage = 10.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	float StaminaCost = 8.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	float ReachCm = 150.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	float ParryWindowSeconds = 0.24f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	bool bSupportsStealthTakedown = false;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	bool bIsRanged = false;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	int32 SilverPricePe = 0;
};
