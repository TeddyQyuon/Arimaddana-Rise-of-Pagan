#include "BaganCharacter.h"
#include "InputAction.h"
#include "BaganInteractable.h"
#include "BaganCombatComponent.h"
#include "BaganRiddenPawn.h"
#include "BaganClimbingComponent.h"
#include "BaganVitalsComponent.h"
#include "ProtagonistSubsystem.h"
#include "TempleSite.h"
#include "PalmLeafJournalWidget.h"
#include "BaganHUDWidget.h"
#include "Engine/GameInstance.h"
#include "WantedLevelComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"

ABaganCharacter::ABaganCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Movement->bOrientRotationToMovement = true;
		Movement->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
		Movement->JumpZVelocity = 500.0f;
		Movement->AirControl = 0.35f;
		Movement->MaxWalkSpeed = WalkSpeed;
		Movement->MinAnalogWalkSpeed = 20.0f;
		Movement->BrakingDecelerationWalking = 2000.0f;
	}

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->SocketOffset = FVector(0.0f, 45.0f, 55.0f);

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;
	JournalClass = UPalmLeafJournalWidget::StaticClass();
	HUDClass = UBaganHUDWidget::StaticClass();
	Climbing = CreateDefaultSubobject<UBaganClimbingComponent>(TEXT("Climbing"));
	Combat = CreateDefaultSubobject<UBaganCombatComponent>(TEXT("Combat"));
	Vitals = CreateDefaultSubobject<UBaganVitalsComponent>(TEXT("Vitals"));
	WantedComponent = CreateDefaultSubobject<UWantedLevelComponent>(TEXT("WantedComponent"));
}

void ABaganCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Movement->MaxWalkSpeed = WalkSpeed;
	}

}

void ABaganCharacter::PawnClientRestart()
{
	Super::PawnClientRestart();
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (!HUD && HUDClass && PlayerController->GetLocalPlayer())
		{
			HUD = CreateWidget<UBaganHUDWidget>(PlayerController, HUDClass);
			if (HUD) HUD->AddToPlayerScreen();
		}
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->RemoveMappingContext(DefaultMappingContext);
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
}

void ABaganCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (ClimbAction)
		{
			EnhancedInputComponent->BindAction(ClimbAction, ETriggerEvent::Started, this, &ABaganCharacter::BeginClimb);
			EnhancedInputComponent->BindAction(ClimbAction, ETriggerEvent::Completed, Climbing.Get(), &UBaganClimbingComponent::StopClimb);
			EnhancedInputComponent->BindAction(ClimbAction, ETriggerEvent::Canceled, Climbing.Get(), &UBaganClimbingComponent::StopClimb);
		}
		if (AttackAction) EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Started, Combat.Get(), &UBaganCombatComponent::PerformLightAttack);
		if (HeavyAttackAction) EnhancedInputComponent->BindAction(HeavyAttackAction, ETriggerEvent::Started, Combat.Get(), &UBaganCombatComponent::PerformHeavyAttack);
		if (ParryAction) EnhancedInputComponent->BindAction(ParryAction, ETriggerEvent::Started, Combat.Get(), &UBaganCombatComponent::StartParry);
		if (DodgeAction) EnhancedInputComponent->BindAction(DodgeAction, ETriggerEvent::Started, Combat.Get(), &UBaganCombatComponent::PerformDodge);
		if (CrouchAction) EnhancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Started, Combat.Get(), &UBaganCombatComponent::ToggleCrouchedStealth);
		if (DrawWeaponAction) EnhancedInputComponent->BindAction(DrawWeaponAction, ETriggerEvent::Started, Combat.Get(), &UBaganCombatComponent::DrawOrSheatheWeapon);
		if (BowAction) EnhancedInputComponent->BindAction(BowAction, ETriggerEvent::Started, Combat.Get(), &UBaganCombatComponent::StartBowDraw);
		if (TakedownAction) EnhancedInputComponent->BindAction(TakedownAction, ETriggerEvent::Started, Combat.Get(), &UBaganCombatComponent::TryStealthTakedown);
		if (SwitchProtagonistAction) EnhancedInputComponent->BindAction(SwitchProtagonistAction, ETriggerEvent::Started, this, &ABaganCharacter::SwitchHero);
		if (ToggleJournalAction) EnhancedInputComponent->BindAction(ToggleJournalAction, ETriggerEvent::Started, this, &ABaganCharacter::ToggleJournal);
		if (BowAction) EnhancedInputComponent->BindAction(BowAction, ETriggerEvent::Completed, Combat.Get(), &UBaganCombatComponent::ReleaseBowShot);
		if (JumpAction)
		{
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ABaganCharacter::StartJumpIfAllowed);
			EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		}

		if (MoveAction)
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABaganCharacter::Move);
		}

		if (LookAction)
		{
			EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ABaganCharacter::Look);
		}

		if (SprintAction)
		{
			EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &ABaganCharacter::StartSprint);
			EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &ABaganCharacter::StopSprint);
		}

		if (InteractAction)
		{
			EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &ABaganCharacter::Interact);
		}
	}
}

void ABaganCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();
	if (!Controller)
	{
		return;
	}

	if (Climbing->IsClimbing())
	{
		Climbing->SetLateralInput(MovementVector.X);
		return;
	}
	const FRotator Rotation = Controller->GetControlRotation();
	const FRotator YawRotation(0.0f, Rotation.Yaw, 0.0f);

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(ForwardDirection, MovementVector.Y);
	AddMovementInput(RightDirection, MovementVector.X);
}

void ABaganCharacter::BeginClimb() { Climbing->TryStartClimb(); }

void ABaganCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D LookAxisVector = Value.Get<FVector2D>();
	if (!Controller)
	{
		return;
	}

	AddControllerYawInput(LookAxisVector.X);
	AddControllerPitchInput(LookAxisVector.Y);
}

void ABaganCharacter::StartJumpIfAllowed()
{
	if (!bInSacredZone)
	{
		Jump();
	}
}

void ABaganCharacter::StartSprint()
{
	if (IsInSacredZone())
	{
		return;
	}

	bIsSprinting = true;
	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Movement->MaxWalkSpeed = SprintSpeed;
	}
}

void ABaganCharacter::StopSprint()
{
	bIsSprinting = false;
	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Movement->MaxWalkSpeed = WalkSpeed;
	}
}

AActor* ABaganCharacter::InteractionTarget() const
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return nullptr;
	}

	const FVector TraceStart = GetActorLocation() + FVector(0.0f, 0.0f, 50.0f);
	const FVector AimDirection = Controller ? Controller->GetControlRotation().Vector() : GetActorForwardVector();
	const FVector TraceEnd = TraceStart + (AimDirection * InteractRange);

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(BaganInteractTrace), false, this);
	FHitResult HitResult;

	const bool bHit = World->SweepSingleByChannel(
		HitResult,
		TraceStart,
		TraceEnd,
		FQuat::Identity,
		ECC_Visibility,
		FCollisionShape::MakeSphere(InteractTraceRadius),
		QueryParams
	);

	if (bHit && HitResult.GetActor() && HitResult.GetActor()->GetClass()->ImplementsInterface(UBaganInteractable::StaticClass()))
	{
		return HitResult.GetActor();
	}
	return nullptr;
}

void ABaganCharacter::Interact()
{
	if (AActor* Target = InteractionTarget()) IBaganInteractable::Execute_Interact(Target, this);
}

bool ABaganCharacter::IsInSacredZone() const
{
	// An attached rider has collision disabled and cannot receive overlap notifications.
	return bInSacredZone || (GetAttachParentActor() &&
		ATempleSite::BlocksPath(GetWorld(), GetActorLocation(), GetActorLocation(), GetCapsuleComponent()->GetScaledCapsuleRadius()));
}

void ABaganCharacter::SetInSacredZone(bool bNewInSacredZone)
{
	bExplicitSanctuary = bNewInSacredZone;
	RefreshSanctuary();
}

void ABaganCharacter::UpdateTemple(ATempleSite* Temple, bool bEntered)
{
	if (bEntered) Temples.Add(Temple);
	else Temples.Remove(Temple);
	RefreshSanctuary();
}

void ABaganCharacter::RefreshSanctuary()
{
	for (auto It = Temples.CreateIterator(); It; ++It)
		if (!It->IsValid()) It.RemoveCurrent();
	bInSacredZone = bExplicitSanctuary || !Temples.IsEmpty();
	if (bInSacredZone)
	{
		Combat->ForceSheatheWeapon();
		StopSprint();
		StopJumping();
	}
}

void ABaganCharacter::Jump()
{
	if (!IsInSacredZone()) Super::Jump();
}

bool ABaganCharacter::CanJumpInternal_Implementation() const
{
	return !IsInSacredZone() && Super::CanJumpInternal_Implementation();
}

void ABaganCharacter::SwitchHero()
{
	GetGameInstance()->GetSubsystem<UProtagonistSubsystem>()->SwitchProtagonist(this);
}

void ABaganCharacter::ToggleJournal_Implementation()
{
	if (Journal)
	{
		CloseJournal();
		return;
	}
	auto* PC = Cast<APlayerController>(Controller);
	if (!PC || !PC->IsLocalController() || !JournalClass) return;
	Journal = CreateWidget<UPalmLeafJournalWidget>(PC, JournalClass);
	if (!Journal) return;
	Journal->AddToPlayerScreen(10);
	FInputModeUIOnly Mode;
	Mode.SetWidgetToFocus(Journal->TakeWidget());
	PC->SetInputMode(Mode);
	PC->bShowMouseCursor = true;
	StopSprint();
}

void ABaganCharacter::RefreshJournalIfOpen()
{
	if (Journal) Journal->RefreshJournal();
}

void ABaganCharacter::CloseJournal()
{
	if (!Journal) return;
	if (auto* PC = Journal->GetOwningPlayer())
	{
		PC->SetInputMode(FInputModeGameOnly());
		PC->bShowMouseCursor = false;
	}
	Journal->RemoveFromParent();
	Journal = nullptr;
}

void ABaganCharacter::EndPlay(const EEndPlayReason::Type Reason)
{
	CloseJournal();
	if (HUD) HUD->RemoveFromParent();
	Super::EndPlay(Reason);
}

float ABaganCharacter::TakeDamage(float Damage, const FDamageEvent& Event, AController* InstigatorController, AActor* Causer)
{
	if (const auto* Source = InstigatorController ? ABaganRiddenPawn::ResolveRider(InstigatorController->GetPawn()) : nullptr)
		if (!Source->CanUseCombat()) return 0.f;
	const float Applied = Vitals->ApplyBaganDamage(Damage, Causer ? Causer : InstigatorController, Combat->ArmorTier);
	return Applied > 0 ? Super::TakeDamage(Applied, Event, InstigatorController, Causer) : 0.f;
}
