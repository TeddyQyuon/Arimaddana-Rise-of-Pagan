#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BaganClimbingComponent.generated.h"

UENUM(BlueprintType)
enum class EBaganClimbSurface : uint8
{
	None,
	CityWall,
	TimberRoof,
	BambooScaffold,
	ToddyPalm
};
UCLASS(ClassGroup=(Bagan), meta=(BlueprintSpawnableComponent))
class BAGANOPENWORLD_API UBaganClimbingComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	UBaganClimbingComponent();
	virtual void TickComponent(float Delta, ELevelTick Type, FActorComponentTickFunction* Tick) override;
	UFUNCTION(BlueprintPure, Category="Bagan")
	bool CanClimbActor(const AActor* Candidate) const;
	UFUNCTION(BlueprintCallable, Category="Bagan")
	bool TryStartClimb();
	UFUNCTION(BlueprintCallable, Category="Bagan")
	void StopClimb();
	UFUNCTION(BlueprintPure, Category="Bagan")
	bool IsClimbing() const { return Surface != EBaganClimbSurface::None; }
	void SetLateralInput(float Axis) { LateralInput = Axis; }
private:
	EBaganClimbSurface Classify(const AActor* Actor) const;
	EBaganClimbSurface Surface = EBaganClimbSurface::None;
	TWeakObjectPtr<AActor> Contact;
	FVector Normal = FVector::ForwardVector;
	float LateralInput = 0.f;
};
