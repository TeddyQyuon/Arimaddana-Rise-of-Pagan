#pragma once

#include "CoreMinimal.h"
#include "BaganMissionData.h"
#include "BaganTypes.generated.h"

UENUM(BlueprintType)
enum class EBaganProtagonistId : uint8
{
	NgaPyi,
	MiThaw
};
UENUM(BlueprintType)
enum class EBaganWeaponType : uint8
{
	UnarmedLethwei,
	StraightSword,
	CurvedDha,
	Spear,
	Halberd,
	Mace,
	RecurveBow,
	ConcealedDagger
};
UENUM(BlueprintType)
enum class EBaganArmorTier : uint8
{
	Cloth,
	WrappedSash,
	PaLeKwePlate
};
UENUM(BlueprintType)
enum class EBaganSeason : uint8
{
	CoolDry,
	Hot,
	Monsoon
};
UENUM(BlueprintType)
enum class ESocialStratum : uint8
{
	Ahmudan,
	Athi,
	HpayaKywan,
	Monastic,
	Nobility
};
UENUM(BlueprintType)
enum class EBaganWorldPhase : uint8
{
	Act1_1056_PaganWalls,
	Act2_1057_ThatonExpedition,
	Act3_1058_ShwesandawRising,
	Act3_1059_LokanandaPort,
	Epilogue_1060_MyinkabaMonQuarter
};
USTRUCT(BlueprintType)
struct BAGANOPENWORLD_API FProtagonistSnapshot
{
	GENERATED_BODY()
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category="Bagan")
	FTransform Transform = FTransform::Identity;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category="Bagan")
	float Health = 100.f;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category="Bagan")
	float Stamina = 100.f;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category="Bagan")
	FName EquippedWeaponId;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category="Bagan")
	TSoftObjectPtr<class UBaganWeaponData> WeaponAsset;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category="Bagan")
	EBaganArmorTier ArmorTier = EBaganArmorTier::Cloth;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category="Bagan")
	EBaganRegion ActiveRegion = EBaganRegion::WalledCity;
};

USTRUCT(BlueprintType)
struct BAGANOPENWORLD_API FNPCScheduleSlot
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	int32 StartHour = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	FVector TargetLocation = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	FName ActivityTag;
};
