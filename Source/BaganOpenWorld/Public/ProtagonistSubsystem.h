#pragma once

#include "CoreMinimal.h"
#include "BaganTypes.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ProtagonistSubsystem.generated.h"

class ABaganCharacter;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBaganSwitched, EBaganProtagonistId, NewProtagonist);
UCLASS()
class BAGANOPENWORLD_API UProtagonistSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	EBaganProtagonistId ActiveProtagonist = EBaganProtagonistId::NgaPyi;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	TMap<EBaganProtagonistId, FProtagonistSnapshot> ProtagonistSnapshots;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	bool bOverrideAllowStorySwitch = false;
	UPROPERTY(BlueprintAssignable, Category="Bagan")
	FBaganSwitched OnProtagonistSwitched;
	UFUNCTION(BlueprintPure, Category="Bagan")
	bool CanSwitchProtagonist(const ABaganCharacter* CurrentChar) const;
	UFUNCTION(BlueprintCallable, Category="Bagan")
	bool SwitchProtagonist(ABaganCharacter* CurrentChar);
	UFUNCTION(BlueprintPure, Category="Bagan")
	float ClimbSpeedBonus() const { return ActiveProtagonist == EBaganProtagonistId::NgaPyi ? 1.25f : 1.f; }
	UFUNCTION(BlueprintPure, Category="Bagan")
	float LethweiBonus() const { return ActiveProtagonist == EBaganProtagonistId::NgaPyi ? 1.20f : 1.f; }
	UFUNCTION(BlueprintPure, Category="Bagan")
	float MountedEfficiency() const { return ActiveProtagonist == EBaganProtagonistId::NgaPyi ? 1.25f : 1.f; }
	UFUNCTION(BlueprintPure, Category="Bagan")
	float CrowdDecayBonus() const { return ActiveProtagonist == EBaganProtagonistId::MiThaw ? 1.35f : 1.f; }
	UFUNCTION(BlueprintPure, Category="Bagan")
	float DaggerBonus() const { return ActiveProtagonist == EBaganProtagonistId::MiThaw ? 1.50f : 1.f; }
	UFUNCTION(BlueprintPure, Category="Bagan")
	float BowBonus() const { return ActiveProtagonist == EBaganProtagonistId::MiThaw ? 1.20f : 1.f; }
	UFUNCTION(BlueprintPure, Category="Bagan")
	bool CanDecryptMonPaliCiphers() const { return ActiveProtagonist == EBaganProtagonistId::MiThaw; }
	FProtagonistSnapshot Capture(const ABaganCharacter* Character) const;
	void Restore(ABaganCharacter* Character, const FProtagonistSnapshot& Snapshot);
};
