#pragma once

#include "CoreMinimal.h"
#include "Engine/TimerHandle.h"
#include "BaganWeaponData.h"
#include "Components/ActorComponent.h"
#include "BaganCombatComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBaganParrySucceeded, AActor*, Attacker);
UCLASS(ClassGroup=(Bagan), meta=(BlueprintSpawnableComponent))
class BAGANOPENWORLD_API UBaganCombatComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	TObjectPtr<UBaganWeaponData> EquippedWeapon;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	EBaganArmorTier ArmorTier = EBaganArmorTier::Cloth;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	bool bWeaponDrawn = false;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	bool bIsParrying = false;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	bool bIsDodging = false;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	bool bIsDrawingBow = false;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	bool bIsCrouchedStealth = false;
	UPROPERTY(BlueprintAssignable, Category="Bagan")
	FBaganParrySucceeded OnParrySucceeded;
	UFUNCTION(BlueprintCallable, Category="Bagan")
	void DrawOrSheatheWeapon();
	UFUNCTION(BlueprintCallable, Category="Bagan")
	void ForceSheatheWeapon();
	UFUNCTION(BlueprintCallable, Category="Bagan")
	void PerformLightAttack();
	UFUNCTION(BlueprintCallable, Category="Bagan")
	void PerformHeavyAttack();
	UFUNCTION(BlueprintCallable, Category="Bagan")
	void StartParry();
	UFUNCTION(BlueprintCallable, Category="Bagan")
	void PerformDodge();
	UFUNCTION(BlueprintCallable, Category="Bagan")
	void StartBowDraw();
	UFUNCTION(BlueprintCallable, Category="Bagan")
	void ReleaseBowShot();
	UFUNCTION(BlueprintCallable, Category="Bagan")
	void TryStealthTakedown();
	UFUNCTION(BlueprintCallable, Category="Bagan")
	void ToggleCrouchedStealth();
	UFUNCTION(BlueprintPure, Category="Bagan")
	bool IsInCombat() const;
	void MarkCombat();
	void ResetTransientState();
	bool Defend(AActor* Attacker);
	UFUNCTION(BlueprintPure, Category="Combat")
	static bool IsEligibleTarget(const AActor* Target);
private:
	bool CanAct() const;
	void Strike(bool bHeavy, bool bRanged, bool bStealth);
	double CombatUntil = -1.;
	double StaggerUntil = -1.;
	double NextAttack = -1.;
	FTimerHandle ParryTimer, DodgeTimer;
};
