#pragma once

#include "CoreMinimal.h"
#include "BaganTypes.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "WorldStateSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBaganPhaseChanged, EBaganWorldPhase, Phase);
UCLASS()
class BAGANOPENWORLD_API UWorldStateSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	EBaganWorldPhase CurrentPhase = EBaganWorldPhase::Act1_1056_PaganWalls;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	TSet<FName> UnlockedStoryFlags;
	UPROPERTY(BlueprintAssignable, Category="Bagan")
	FBaganPhaseChanged OnWorldPhaseChanged;
	UFUNCTION(BlueprintCallable, Category="Bagan")
	bool AdvanceWorldPhase(EBaganWorldPhase Phase);
	UFUNCTION(BlueprintPure, Category="Bagan")
	bool IsLandmarkUnlocked(FName LandmarkId) const;
	void ApplyMilestone(FName Id);
	void RestorePhase(EBaganWorldPhase Phase);
};
