#include "BaganRiddenPawn.h"
#include "InputAction.h"
#include "Engine/World.h"
#include "BaganCharacter.h"
#include "BaganClimbingComponent.h"
#include "BaganCombatComponent.h"
#include "EnhancedInputComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/PlayerController.h"
#include "TempleSite.h"
#include "RoyalAlarmSubsystem.h"

ABaganRiddenPawn::ABaganRiddenPawn()
{
	AutoPossessAI = EAutoPossessAI::Disabled;
	AIControllerClass = nullptr;
	PrimaryActorTick.bCanEverTick = true;
	Hull = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Hull"));
	SetRootComponent(Hull);
	Hull->InitCapsuleSize(68.f, 85.f);
	Hull->SetCollisionProfileName(TEXT("Pawn"));
	Hull->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	RiderAttachScene = CreateDefaultSubobject<USceneComponent>(TEXT("RiderAttachScene"));
	RiderAttachScene->SetupAttachment(Hull);
	RiderAttachScene->SetRelativeLocation(FVector(0,0,90));
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(Hull);
	CameraBoom->TargetArmLength = 520.f;
	CameraBoom->bUsePawnControlRotation = true;
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
}

ABaganCharacter* ABaganRiddenPawn::ResolveRider(const APawn* Pawn)
{
	if (const auto* Ridden = Cast<ABaganRiddenPawn>(Pawn)) return Ridden->Rider.Get();
	return Cast<ABaganCharacter>(const_cast<APawn*>(Pawn));
}

void ABaganRiddenPawn::Interact_Implementation(AActor* InstigatorActor)
{
	auto* Character = Cast<ABaganCharacter>(InstigatorActor);
	if (!HasAuthority() || !Character || Rider || Controller || Character->IsInSacredZone() ||
		Character->GetAttachParentActor() || ATempleSite::BlocksPath(GetWorld(), Character->GetActorLocation(), GetActorLocation(), Hull->GetScaledCapsuleRadius())) return;
	auto* Driver = Cast<APlayerController>(Character->GetController());
	if (!Driver) return;
	BoardingLocation = Character->GetActorLocation();
	Board(Character, Driver);
}

void ABaganRiddenPawn::BoardForRestore(ABaganCharacter* Character, const FVector& SafeLanding)
{
	check(Character && !Rider && !Controller);
	BoardingLocation = SafeLanding;
	Board(Character, CastChecked<APlayerController>(Character->GetController()));
}

void ABaganRiddenPawn::Board(ABaganCharacter* Character, APlayerController* Driver)
{
	Character->CloseJournal();
	bRiderHadCollision = Character->GetActorEnableCollision();
	Rider = Character;
	Character->Climbing->StopClimb();
	Character->Combat->ForceSheatheWeapon();
	Character->StopSprint();
	Character->GetCharacterMovement()->DisableMovement();
	Character->SetActorEnableCollision(false);
	Character->AttachToComponent(RiderAttachScene, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
	Axes = FVector2D::ZeroVector;
	Driver->Possess(this);
	if (Driver->GetPawn() != this) LeaveAt(BoardingLocation);
	GetWorld()->GetSubsystem<URoyalAlarmSubsystem>()->RefreshPlayer();
}

void ABaganRiddenPawn::LeaveAt(const FVector& Location)
{
	auto* Character = Rider.Get();
	if (!IsValid(Character)) return;
	Rider = nullptr;
	Character->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	Character->SetActorLocation(Location, false, nullptr, ETeleportType::TeleportPhysics);
	Character->SetActorEnableCollision(bRiderHadCollision);
	Character->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	if (Controller) Controller->Possess(Character);
}

void ABaganRiddenPawn::UnPossessed()
{
	Super::UnPossessed();
	if (Rider) LeaveAt(BoardingLocation);
	Axes = FVector2D::ZeroVector;
}

void ABaganRiddenPawn::Destroyed()
{
	if (Rider) LeaveAt(BoardingLocation);
	Super::Destroyed();
}

void ABaganRiddenPawn::EndPlay(const EEndPlayReason::Type Reason)
{
	if (Rider && Reason == EEndPlayReason::Destroyed) LeaveAt(BoardingLocation);
	Super::EndPlay(Reason);
}

bool ABaganRiddenPawn::FindGround(const FVector& Point, FVector& Ground) const
{
	FCollisionQueryParams Params(SCENE_QUERY_STAT(BaganGround), false, this);
	Params.AddIgnoredActor(Rider.Get());
	FHitResult Hit;
	if (!GetWorld()->LineTraceSingleByChannel(Hit, Point + FVector(0,0,160), Point - FVector(0,0,350),
		ECC_WorldStatic, Params) || Hit.ImpactNormal.Z < .7f) return false;
	Ground = Hit.ImpactPoint;
	return true;
}

bool ABaganRiddenPawn::FindStandingRoom(const FVector& Point, FVector& Location) const
{
	if (!Rider || !FindGround(Point, Location)) return false;
	const auto* Capsule = Rider->GetCapsuleComponent();
	Location.Z += Capsule->GetScaledCapsuleHalfHeight() + 2.f;
	return !GetWorld()->OverlapBlockingTestByProfile(Location, FQuat::Identity, Capsule->GetCollisionProfileName(),
		Capsule->GetCollisionShape(), FCollisionQueryParams(SCENE_QUERY_STAT(BaganStandingRoom), false, Rider.Get()));
}

FText ABaganRiddenPawn::GetInteractPrompt_Implementation() const
{
	return Rider ? FText::GetEmpty() : NSLOCTEXT("Bagan", "Board", "Climb aboard");
}

void ABaganRiddenPawn::SetupPlayerInputComponent(UInputComponent* Input)
{
	Super::SetupPlayerInputComponent(Input);
	if (auto* Enhanced = Cast<UEnhancedInputComponent>(Input))
	{
		if (MoveAction)
		{
			Enhanced->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABaganRiddenPawn::Move);
			Enhanced->BindAction(MoveAction, ETriggerEvent::Completed, this, &ABaganRiddenPawn::Move);
		}
		if (LookAction) Enhanced->BindAction(LookAction, ETriggerEvent::Triggered, this, &ABaganRiddenPawn::Look);
		if (DismountAction) Enhanced->BindAction(DismountAction, ETriggerEvent::Started, this, &ABaganRiddenPawn::RequestExit);
	}
}

void ABaganRiddenPawn::Move(const FInputActionValue& Value)
{
	Axes = Value.Get<FVector2D>();
	if (Axes.SizeSquared() > 1.) Axes.Normalize();
}
void ABaganRiddenPawn::Look(const FInputActionValue& Value)
{
	const FVector2D Turn = Value.Get<FVector2D>();
	AddControllerYawInput(Turn.X);
	AddControllerPitchInput(Turn.Y);
}
