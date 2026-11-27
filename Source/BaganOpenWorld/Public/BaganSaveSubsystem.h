#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "BaganSaveSubsystem.generated.h"

class ABaganCharacter;
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBaganRestored);
UCLASS()
class BAGANOPENWORLD_API UBaganSaveSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintPure, Category="Bagan")
	bool CanManualSave(const ABaganCharacter* PlayerChar) const;
	UFUNCTION(BlueprintCallable, Category="Bagan")
	bool SaveToSlot(const FString& Slot, int32 UserIndex = 0);
	UFUNCTION(BlueprintCallable, Category="Bagan")
	bool LoadFromSlot(const FString& Slot, int32 UserIndex = 0);
	UPROPERTY(BlueprintAssignable, Category="Bagan")
	FBaganRestored OnGameRestored;
};
