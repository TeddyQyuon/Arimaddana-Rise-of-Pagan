#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "BaganCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class UWantedLevelComponent;

/**
 * Third-person playable character supporting Enhanced Input, interaction traces, and sacred-zone rules.
 */
UCLASS()
class BAGANOPENWORLD_API ABaganCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ABaganCharacter();

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** Enters or exits a sacred temple zone, enforcing non-combat and respectful walking pace. */
	UFUNCTION(BlueprintCallable, Category = "Sacred")
	void SetInSacredZone(bool bNewInSacredZone);

	UFUNCTION(BlueprintPure, Category = "Sacred")
	bool IsInSacredZone() const { return bInSacredZone; }

	/** Returns false inside sacred temple compounds where combat actions are disallowed. */
	UFUNCTION(BlueprintPure, Category = "Sacred")
	bool CanUseCombat() const { return !bInSacredZone; }

	UFUNCTION(BlueprintPure, Category = "Components")
	UWantedLevelComponent* GetWantedComponent() const { return WantedComponent; }

protected:
	virtual void BeginPlay() override;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void StartJumpIfAllowed();
	void StartSprint();
	void StopSprint();
	void Interact();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UWantedLevelComponent> WantedComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement", meta = (ClampMin = "50.0"))
	float WalkSpeed = 450.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement", meta = (ClampMin = "100.0"))
	float SprintSpeed = 750.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Interaction", meta = (ClampMin = "50.0"))
	float InteractRange = 300.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Interaction", meta = (ClampMin = "5.0"))
	float InteractTraceRadius = 40.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sacred")
	bool bInSacredZone = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	bool bIsSprinting = false;
};
