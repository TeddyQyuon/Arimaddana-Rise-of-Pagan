#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaganInteractable.h"
#include "TempleSite.generated.h"

class UBoxComponent;
class USceneComponent;
class UPrimitiveComponent;
struct FHitResult;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnTempleInfoRequested, const FText&, Name, const FText&, History);

/**
 * Sacred sanctuary in 11th-century Pagan. Entering enforces non-combat sanctity and clears Royal Alarm notoriety;
 * interacting reveals historical and architectural information.
 */
UCLASS()
class BAGANOPENWORLD_API ATempleSite : public AActor, public IBaganInteractable
{
	GENERATED_BODY()

public:
	ATempleSite();
	static bool BlocksPath(UWorld* World, const FVector& Start, const FVector& End, float Radius, float HalfHeight = 0.f);

	//~ Begin IBaganInteractable Interface
	virtual void Interact_Implementation(AActor* InstigatorActor) override;
	virtual FText GetInteractPrompt_Implementation() const override;
	//~ End IBaganInteractable Interface

	/** Broadcast when a player interacts with this temple's plaque/shrine. */
	UPROPERTY(BlueprintAssignable, Category = "Temple")
	FOnTempleInfoRequested OnTempleInfo;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;
	TSet<TWeakObjectPtr<class ABaganCharacter>> Visitors;

	UFUNCTION()
	void OnSacredZoneBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	UFUNCTION()
	void OnSacredZoneEndOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Temple")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Temple")
	TObjectPtr<UBoxComponent> SacredZoneBounds;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Temple")
	TObjectPtr<UBoxComponent> PlaqueBounds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Temple")
	FText TempleName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Temple", meta = (MultiLine = true))
	FText HistoryBlurb;

	/** Whether stepping peacefully into this sacred perimeter clears active pursuit heat. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Temple")
	bool bClearWantedOnEntry = true;
};
