#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "BaganGuardController.generated.h"

UENUM(BlueprintType)
enum class EGuardAlertState : uint8
{
	Patrol,
	Suspicious,
	Pursuing,
	Searching
};
UCLASS()
class BAGANOPENWORLD_API ABaganGuardController : public AAIController
{
	GENERATED_BODY()
public:
	ABaganGuardController();
	virtual void Tick(float Delta) override;
	virtual void OnUnPossess() override;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	EGuardAlertState AlertState = EGuardAlertState::Patrol;
private:
	TWeakObjectPtr<class UWantedLevelComponent> LastWanted;
	FVector LastSeen = FVector::ZeroVector;
	double SearchUntil = -1.;
};
