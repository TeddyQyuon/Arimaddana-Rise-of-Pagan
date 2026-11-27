#pragma once

#include "CoreMinimal.h"
#include "WorldStateSubsystem.h"
#include "GameFramework/Actor.h"
#include "EvolvingLandmarkActor.generated.h"

UCLASS()
class BAGANOPENWORLD_API AEvolvingLandmarkActor : public AActor
{
	GENERATED_BODY()
public:
	AEvolvingLandmarkActor();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	FName LandmarkId;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	TMap<EBaganWorldPhase, TSoftObjectPtr<UStaticMesh>> StageMeshes;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	TObjectPtr<class UStaticMeshComponent> LandmarkMesh;
	UFUNCTION(BlueprintImplementableEvent, Category="Bagan")
	void OnPhaseVisualsUpdated(EBaganWorldPhase Phase);
private:
	UFUNCTION()
	void ApplyStage(EBaganWorldPhase Phase);
	TWeakObjectPtr<UWorldStateSubsystem> State;
};
