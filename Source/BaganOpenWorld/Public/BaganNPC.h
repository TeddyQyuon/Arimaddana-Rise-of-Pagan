#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BaganTypes.h"
#include "BaganNPC.generated.h"

UENUM(BlueprintType)
enum class ENPCRole : uint8
{
	Merchant    UMETA(DisplayName = "Merchant"),
	Monk        UMETA(DisplayName = "Monk"),
	Farmer      UMETA(DisplayName = "Farmer"),
	Artisan     UMETA(DisplayName = "Artisan"),
	RoyalGuard  UMETA(DisplayName = "Royal Guard"),
	Noble       UMETA(DisplayName = "Noble")
};

/**
 * Ambient NPC character supporting 11th-century role classification and daily waypoint patrol scheduling via AAIController.
 */
UCLASS()
class BAGANOPENWORLD_API ABaganNPC : public ACharacter
{
	GENERATED_BODY()

public:
	ABaganNPC(const FObjectInitializer& Initializer = FObjectInitializer::Get());
	virtual void SpawnDefaultController() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;
	void ResumeSchedule();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NPC")
	ESocialStratum SocialStratum = ESocialStratum::Athi;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="NPC")
	TArray<FNPCScheduleSlot> HourlySchedule;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="NPC")
	FName ActivityTag;
	virtual float TakeDamage(float Damage, const FDamageEvent& Event, AController* InstigatorController, AActor* Causer) override;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	TObjectPtr<class UBaganVitalsComponent> Vitals;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	TObjectPtr<class UBaganCombatComponent> Combat;

	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintPure, Category = "NPC")
	ENPCRole GetNPCRole() const { return Role; }

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC")
	ENPCRole Role = ENPCRole::Merchant;

	/** World-space patrol/schedule waypoints cycled sequentially by this NPC. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC|Schedule")
	TArray<FVector> SchedulePoints;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC|Schedule", meta = (ClampMin = "10.0"))
	float AcceptanceRadius = 75.0f;

	/** Pause duration at each waypoint before heading to the next schedule stop. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NPC|Schedule", meta = (ClampMin = "0.0"))
	float WaitTimeAtPoint = 3.0f;

private:
	UFUNCTION()
	void UpdateActivity(int32 Hour);
	void BindClock();
	TWeakObjectPtr<class ADayNightManager> Clock;
	void MoveToCurrentSchedulePoint();

	int32 CurrentScheduleIndex = 0;
	float WaitTimer = 0.0f;
};
