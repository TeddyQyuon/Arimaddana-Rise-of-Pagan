#pragma once

#include "CoreMinimal.h"
#include "BaganRiddenPawn.h"
#include "BaganMountPawn.generated.h"

UENUM(BlueprintType)
enum class EBaganMountType : uint8
{
	BurmesePony,
	OxCart,
	WarElephant
};
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBaganMountBlocked);
UCLASS()
class BAGANOPENWORLD_API ABaganMountPawn : public ABaganRiddenPawn
{
	GENERATED_BODY()
public:
	virtual void Tick(float Delta) override;
	virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
	UFUNCTION(BlueprintCallable, Category="Bagan")
	void Dismount();
	UFUNCTION(BlueprintCallable, Category="Bagan")
	void TriggerElephantCharge();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	EBaganMountType MountType = EBaganMountType::BurmesePony;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	bool bUnlockedByStory = false;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	TObjectPtr<UInputAction> SprintGallopAction;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	TObjectPtr<UInputAction> ChargeAction;
	UPROPERTY(BlueprintAssignable, Category="Bagan")
	FBaganMountBlocked OnMountBlockedBySanctuary;
protected:
	virtual void RequestExit() override { Dismount(); }
private:
	void Gallop(const FInputActionValue& Value);
	bool bGalloping = false;
	bool bBoundaryBlocked = false;
};
