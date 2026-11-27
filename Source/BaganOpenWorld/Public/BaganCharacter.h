#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "BaganTypes.h"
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
	bool IsInSacredZone() const;

	/** Returns false inside sacred temple compounds where combat actions are disallowed. */
	UFUNCTION(BlueprintPure, Category = "Sacred")
	bool CanUseCombat() const { return !IsInSacredZone(); }

	UFUNCTION(BlueprintPure, Category = "Components")
	UWantedLevelComponent* GetWantedComponent() const { return WantedComponent; }

	virtual bool CanJumpInternal_Implementation() const override;
	virtual void Jump() override;
	virtual float TakeDamage(float Damage, const FDamageEvent& Event, AController* InstigatorController, AActor* Causer) override;
	virtual void PawnClientRestart() override;
	UFUNCTION(BlueprintCallable, Category="Movement")
	void StartSprint();
	UFUNCTION(BlueprintCallable, Category="Movement")
	void StopSprint();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Movement")
	TObjectPtr<class UBaganClimbingComponent> Climbing;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Input")
	TObjectPtr<UInputAction> ClimbAction;
	void BeginClimb();
	AActor* InteractionTarget() const;
	void RefreshJournalIfOpen();
	UFUNCTION(BlueprintCallable, Category="Journal")
	void CloseJournal();
	UInputAction* GetJournalAction() const { return ToggleJournalAction; }
	UPROPERTY(EditDefaultsOnly, Category="Journal")
	TSubclassOf<class UPalmLeafJournalWidget> JournalClass;
	UPROPERTY(EditDefaultsOnly, Category="Journal")
	TSubclassOf<class UBaganHUDWidget> HUDClass;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;
	UPROPERTY(Transient)
	TObjectPtr<UPalmLeafJournalWidget> Journal;
	UPROPERTY(Transient)
	TObjectPtr<UBaganHUDWidget> HUD;
	void UpdateTemple(class ATempleSite* Temple, bool bEntered);
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	TObjectPtr<class UBaganCombatComponent> Combat;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Bagan")
	TObjectPtr<class UBaganVitalsComponent> Vitals;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bagan")
	EBaganRegion ActiveRegion = EBaganRegion::WalledCity;
protected:
	void SwitchHero();
	UFUNCTION(BlueprintNativeEvent, Category="Journal")
	void ToggleJournal();
	virtual void ToggleJournal_Implementation();
	TSet<TWeakObjectPtr<ATempleSite>> Temples;
	bool bExplicitSanctuary = false;
	void RefreshSanctuary();
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Input")
	TObjectPtr<UInputAction> AttackAction;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Input")
	TObjectPtr<UInputAction> HeavyAttackAction;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Input")
	TObjectPtr<UInputAction> ParryAction;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Input")
	TObjectPtr<UInputAction> DodgeAction;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Input")
	TObjectPtr<UInputAction> CrouchAction;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Input")
	TObjectPtr<UInputAction> DrawWeaponAction;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Input")
	TObjectPtr<UInputAction> BowAction;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Input")
	TObjectPtr<UInputAction> TakedownAction;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Input")
	TObjectPtr<UInputAction> SwitchProtagonistAction;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Input")
	TObjectPtr<UInputAction> ToggleJournalAction;

	virtual void BeginPlay() override;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void StartJumpIfAllowed();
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
