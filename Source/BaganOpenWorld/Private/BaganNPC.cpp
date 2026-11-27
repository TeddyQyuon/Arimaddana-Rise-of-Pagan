#include "BaganNPC.h"
#include "AIController.h"
#include "BaganCharacter.h"
#include "BaganGuardController.h"
#include "BaganNPCMovement.h"
#include "DayNightManager.h"
#include "Components/CapsuleComponent.h"
#include "EngineUtils.h"
#include "BaganCombatComponent.h"
#include "BaganRiddenPawn.h"
#include "BaganVitalsComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Navigation/PathFollowingComponent.h"

ABaganNPC::ABaganNPC(const FObjectInitializer& Initializer)
	: Super(Initializer.SetDefaultSubobjectClass<UBaganNPCMovement>(ACharacter::CharacterMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = true;

	Combat = CreateDefaultSubobject<UBaganCombatComponent>(TEXT("Combat"));
	Vitals = CreateDefaultSubobject<UBaganVitalsComponent>(TEXT("Vitals"));
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	AIControllerClass = AAIController::StaticClass();
}

void ABaganNPC::BeginPlay()
{
	Super::BeginPlay();

	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Movement->MaxWalkSpeed = (Role == ENPCRole::Monk) ? 180.0f : 240.0f;
	}

	BindClock();
	if (!HourlySchedule.IsEmpty() && !Clock.IsValid()) UpdateActivity(6);
	if (HourlySchedule.IsEmpty() && SchedulePoints.Num() > 0)
	{
		CurrentScheduleIndex = 0;
		MoveToCurrentSchedulePoint();
	}
}

void ABaganNPC::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!Clock.IsValid() && !HourlySchedule.IsEmpty()) BindClock();

	const auto* Guard = Cast<ABaganGuardController>(GetController());
	if (!HourlySchedule.IsEmpty() || (Guard && Guard->AlertState != EGuardAlertState::Patrol) || SchedulePoints.Num() <= 1)
	{
		return;
	}

	AAIController* AIController = Cast<AAIController>(GetController());
	if (!AIController)
	{
		return;
	}

	if (AIController->GetMoveStatus() == EPathFollowingStatus::Idle)
	{
		WaitTimer += DeltaTime;
		if (WaitTimer >= WaitTimeAtPoint)
		{
			WaitTimer = 0.0f;
			CurrentScheduleIndex = (CurrentScheduleIndex + 1) % SchedulePoints.Num();
			MoveToCurrentSchedulePoint();
		}
	}
}

void ABaganNPC::MoveToCurrentSchedulePoint()
{
	if (!SchedulePoints.IsValidIndex(CurrentScheduleIndex))
	{
		return;
	}

	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		AIController->MoveToLocation(SchedulePoints[CurrentScheduleIndex], AcceptanceRadius);
	}
}

float ABaganNPC::TakeDamage(float Damage, const FDamageEvent& Event, AController* InstigatorController, AActor* Causer)
{
	if (const auto* Source = InstigatorController ? ABaganRiddenPawn::ResolveRider(InstigatorController->GetPawn()) : nullptr)
		if (!Source->CanUseCombat()) return 0.f;
	const float Applied = Vitals->ApplyBaganDamage(Damage, Causer ? Causer : InstigatorController, Combat->ArmorTier);
	return Applied > 0 ? Super::TakeDamage(Applied, Event, InstigatorController, Causer) : 0.f;
}

void ABaganNPC::SpawnDefaultController()
{
	if (Role == ENPCRole::RoyalGuard) AIControllerClass = ABaganGuardController::StaticClass();
	Super::SpawnDefaultController();
}

void ABaganNPC::BindClock()
{
	TActorIterator<ADayNightManager> It(GetWorld());
	if (!It) return;
	Clock = *It;
	Clock->OnHourChanged.AddUniqueDynamic(this, &ABaganNPC::UpdateActivity);
	if (!HourlySchedule.IsEmpty()) UpdateActivity(Clock->GetCurrentHour());
}

void ABaganNPC::ResumeSchedule()
{
	if (HourlySchedule.IsEmpty()) MoveToCurrentSchedulePoint();
	else UpdateActivity(Clock.IsValid() ? Clock->GetCurrentHour() : 6);
}

void ABaganNPC::UpdateActivity(int32 Hour)
{
	const FNPCScheduleSlot* Current = nullptr;
	int32 LeastAge = 24;
	for (const FNPCScheduleSlot& Slot : HourlySchedule)
	{
		if (Slot.StartHour < 0 || Slot.StartHour > 23) continue;
		const int32 Age = (Hour - Slot.StartHour + 24) % 24;
		if (Age < LeastAge)
		{
			Current = &Slot;
			LeastAge = Age;
		}
	}
	if (!Current) return;
	ActivityTag = Current->ActivityTag;
	if (const auto* Guard = Cast<ABaganGuardController>(GetController()))
		if (Guard->AlertState != EGuardAlertState::Patrol) return;
	if (auto* AI = Cast<AAIController>(GetController())) AI->MoveToLocation(Current->TargetLocation, AcceptanceRadius);
}

void ABaganNPC::EndPlay(const EEndPlayReason::Type Reason)
{
	if (Clock.IsValid()) Clock->OnHourChanged.RemoveDynamic(this, &ABaganNPC::UpdateActivity);
	Super::EndPlay(Reason);
}
