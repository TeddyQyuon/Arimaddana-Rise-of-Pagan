#include "BaganNPC.h"
#include "AIController.h"
#include "BaganCombatComponent.h"
#include "BaganVitalsComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Navigation/PathFollowingComponent.h"

ABaganNPC::ABaganNPC()
{
	PrimaryActorTick.bCanEverTick = true;

	Combat = CreateDefaultSubobject<UBaganCombatComponent>(TEXT("Combat"));
	Vitals = CreateDefaultSubobject<UBaganVitalsComponent>(TEXT("Vitals"));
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

	if (SchedulePoints.Num() > 0)
	{
		CurrentScheduleIndex = 0;
		MoveToCurrentSchedulePoint();
	}
}

void ABaganNPC::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (SchedulePoints.Num() <= 1)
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
	if (InstigatorController && InstigatorController->GetPawn() && !UBaganCombatComponent::IsEligibleTarget(InstigatorController->GetPawn())) return 0.f;
	const float Applied = Vitals->ApplyBaganDamage(Damage, Causer ? Causer : InstigatorController, Combat->ArmorTier);
	return Applied > 0 ? Super::TakeDamage(Applied, Event, InstigatorController, Causer) : 0.f;
}
