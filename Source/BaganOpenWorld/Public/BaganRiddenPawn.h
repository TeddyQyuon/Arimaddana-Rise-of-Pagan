#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "BaganInteractable.h"
#include "InputActionValue.h"
#include "BaganRiddenPawn.generated.h"

class ABaganCharacter;
class UInputAction;
UCLASS(Abstract)
class BAGANOPENWORLD_API ABaganRiddenPawn : public APawn, public IBaganInteractable
{
	GENERATED_BODY()
public:
	ABaganRiddenPawn();
	virtual void Interact_Implementation(AActor* InstigatorActor) override;
	virtual FText GetInteractPrompt_Implementation() const override;
	virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
	virtual void Destroyed() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;
	virtual void UnPossessed() override;
	FVector GetBoardingLocation() const { return BoardingLocation; }
	void RestoreRiderForLoad() { LeaveAt(BoardingLocation); }
	static ABaganCharacter* ResolveRider(const APawn* Pawn);
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	TObjectPtr<ABaganCharacter> Rider;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	TObjectPtr<UInputAction> MoveAction;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	TObjectPtr<UInputAction> LookAction;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bagan")
	TObjectPtr<UInputAction> DismountAction;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	TObjectPtr<class UCapsuleComponent> Hull;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	TObjectPtr<class USceneComponent> RiderAttachScene;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	TObjectPtr<class USpringArmComponent> CameraBoom;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	TObjectPtr<class UCameraComponent> Camera;
protected:
	virtual void RequestExit() PURE_VIRTUAL(ABaganRiddenPawn::RequestExit, );
	bool FindGround(const FVector& Point, FVector& Ground) const;
	bool FindStandingRoom(const FVector& Point, FVector& Location) const;
	void LeaveAt(const FVector& Location);
	FVector2D Axes = FVector2D::ZeroVector;
private:
	friend class UBaganSaveSubsystem;
	void BoardForRestore(ABaganCharacter* Character, const FVector& SafeLanding);
	void Board(ABaganCharacter* Character, APlayerController* Driver);
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	bool bRiderHadCollision = true;
	FVector BoardingLocation = FVector::ZeroVector;
};
