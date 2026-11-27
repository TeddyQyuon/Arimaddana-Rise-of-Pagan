#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "StealthHideZone.generated.h"

UENUM(BlueprintType)
enum class EStealthCoverType : uint8
{
	MarketCrowd,
	TallRiceField,
	BambooAlley,
	ForestScrub
};
UCLASS()
class BAGANOPENWORLD_API AStealthHideZone : public AActor
{
	GENERATED_BODY()
public:
	AStealthHideZone();
	virtual void Tick(float Delta) override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	TObjectPtr<class UBoxComponent> CoverBounds;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	EStealthCoverType CoverType = EStealthCoverType::MarketCrowd;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	bool bPlayerConcealed = false;
private:
	TWeakObjectPtr<class UWantedLevelComponent> LastWanted;
};
