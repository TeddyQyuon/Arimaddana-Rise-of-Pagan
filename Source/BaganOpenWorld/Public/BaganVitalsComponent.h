#pragma once

#include "CoreMinimal.h"
#include "BaganTypes.h"
#include "Components/ActorComponent.h"
#include "BaganVitalsComponent.generated.h"

class ADayNightManager;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBaganVitalChanged, float, Value);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBaganDefeated);
UCLASS(ClassGroup=(Bagan), meta=(BlueprintSpawnableComponent))
class BAGANOPENWORLD_API UBaganVitalsComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	UBaganVitalsComponent();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;
	virtual void TickComponent(float Delta, ELevelTick Type, FActorComponentTickFunction* Tick) override;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	float CurrentHealth = 100.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	float MaxHealth = 100.f;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	float CurrentStamina = 100.f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	float MaxStamina = 100.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	bool bInShadeOrWater = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	EBaganSeason CurrentSeason = EBaganSeason::CoolDry;
	UPROPERTY(BlueprintAssignable, Category="Bagan")
	FBaganVitalChanged OnHealthChanged;
	UPROPERTY(BlueprintAssignable, Category="Bagan")
	FBaganVitalChanged OnStaminaChanged;
	UPROPERTY(BlueprintAssignable, Category="Bagan")
	FBaganDefeated OnDefeated;
	UFUNCTION(BlueprintCallable, Category="Bagan")
	bool ConsumeStamina(float Amount);
	UFUNCTION(BlueprintPure, Category="Bagan")
	bool HasEnoughStamina(float Amount) const;
	UFUNCTION(BlueprintCallable, Category="Bagan")
	float ApplyBaganDamage(float RawDamage, AActor* DamageCauser, EBaganArmorTier TargetArmor);
	void SetVitals(float Health, float Stamina);
private:
	void BindClock();
	UFUNCTION()
	void UpdateSeason(EBaganSeason Season);
	float RecoveryDelay = 0.f;
	TWeakObjectPtr<ADayNightManager> Clock;
};
