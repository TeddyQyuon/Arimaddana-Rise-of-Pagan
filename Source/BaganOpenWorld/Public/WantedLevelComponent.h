#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WantedLevelComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWantedLevelChanged, int32, NewWantedLevel);

/**
 * Tracks Royal Alarm notoriety (0-5): town watch to royal manhunt, with passive cooldown when unseen.
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class BAGANOPENWORLD_API UWantedLevelComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UWantedLevelComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Adds pursuit heat (clamped to MaxHeat) and updates star level if crossed. */
	UFUNCTION(BlueprintCallable, Category = "Wanted")
	void AddHeat(float Amount);

	/** Immediately resets heat and wanted stars to zero (e.g., entering a sacred temple sanctuary). */
	UFUNCTION(BlueprintCallable, Category = "Wanted")
	void ClearHeat();

	/** Updates whether patrols currently have line-of-sight, pausing decay while seen. */
	UFUNCTION(BlueprintCallable, Category = "Wanted")
	void SetSeenByPatrol(bool bSeen);

	/** Returns integer star rating in [0, 5]. */
	UFUNCTION(BlueprintPure, Category = "Wanted")
	int32 GetWantedStars() const;

	/** Returns continuous underlying heat value in [0.0, MaxHeat]. */
	UFUNCTION(BlueprintPure, Category = "Wanted")
	float GetCurrentHeat() const { return CurrentHeat; }

	/** Broadcast whenever the integer star rating changes. */
	UPROPERTY(BlueprintAssignable, Category = "Wanted")
	FOnWantedLevelChanged OnWantedLevelChanged;

	void SetObserver(AActor* Guard, bool bSeen);
	void SetCover(AActor* Zone, float DecayScale);
	bool IsSeen() const;
	bool IsConcealed() const { return !Cover.IsEmpty(); }
protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wanted")
	float CurrentHeat = 0.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Wanted", meta = (ClampMin = "1.0", ClampMax = "5.0"))
	float MaxHeat = 5.0f;

	/** Heat points lost per second once cooldown expires and patrols lose line-of-sight. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Wanted", meta = (ClampMin = "0.01"))
	float HeatDecayRate = 0.15f;

	/** Seconds after last heat increase or patrol sighting before heat begins decaying. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Wanted", meta = (ClampMin = "0.0"))
	float DecayCooldownSeconds = 8.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wanted")
	bool bCurrentlySeenByPatrol = false;

private:
	void NotifyIfStarsChanged();
	TSet<TWeakObjectPtr<AActor>> Observers;
	TMap<TWeakObjectPtr<AActor>, float> Cover;

	float TimeSinceLastAlert = 0.0f;
	int32 LastBroadcastStars = 0;
};
