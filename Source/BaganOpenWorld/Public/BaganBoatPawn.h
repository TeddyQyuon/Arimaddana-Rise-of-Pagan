#pragma once

#include "CoreMinimal.h"
#include "BaganRiddenPawn.h"
#include "BaganBoatPawn.generated.h"

UENUM(BlueprintType)
enum class EBaganBoatType : uint8
{
	DugoutCanoe,
	MerchantRaft,
	RoyalWarBarge
};
UCLASS()
class BAGANOPENWORLD_API ABaganBoatPawn : public ABaganRiddenPawn
{
	GENERATED_BODY()
public:
	virtual void Tick(float Delta) override;
	UFUNCTION(BlueprintCallable, Category="Bagan")
	void Disembark();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	EBaganBoatType BoatType = EBaganBoatType::DugoutCanoe;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	float WaterSurfaceZ = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	FVector RiverCurrentVelocity = FVector(45,0,0);
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category="Bagan")
	TArray<FVector> ShorePoints;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	float ShoreReachCm = 500.f;
protected:
	virtual void RequestExit() override { Disembark(); }
private:
	FVector PaddleVelocity = FVector::ZeroVector;
	TWeakObjectPtr<class ADayNightManager> Clock;
};
