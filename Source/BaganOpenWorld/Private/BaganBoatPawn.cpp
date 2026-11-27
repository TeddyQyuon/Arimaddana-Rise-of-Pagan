#include "BaganBoatPawn.h"
#include "BaganCharacter.h"
#include "BaganCombatComponent.h"
#include "DayNightManager.h"
#include "EngineUtils.h"

void ABaganBoatPawn::Tick(float Delta)
{
	Super::Tick(Delta);
	if (!Rider) return;
	AddActorWorldRotation(FRotator(0, Axes.X*65.f*Delta, 0));
	const FVector Forward = GetActorForwardVector();
	PaddleVelocity += Forward*Axes.Y*450.f*Delta;
	const FVector Along = Forward*FVector::DotProduct(PaddleVelocity, Forward);
	PaddleVelocity = Along*FMath::Exp(-.8f*Delta) + (PaddleVelocity-Along)*FMath::Exp(-3.5f*Delta);
	if (!Clock.IsValid())
	{
		TActorIterator<ADayNightManager> It(GetWorld());
		if (It) Clock = *It;
	}
	const float CurrentScale = Clock.IsValid() && Clock->CurrentSeason == EBaganSeason::Monsoon ? 1.6f : 1.f;
	FVector End = GetActorLocation() + (PaddleVelocity + RiverCurrentVelocity*CurrentScale)*Delta;
	End.Z = WaterSurfaceZ;
	FHitResult Hit;
	SetActorLocation(End, true, &Hit);
	if (Rider->IsInSacredZone()) Rider->Combat->ForceSheatheWeapon();
	if (Hit.bBlockingHit) PaddleVelocity = FVector::VectorPlaneProject(PaddleVelocity, Hit.Normal);
}

void ABaganBoatPawn::Disembark()
{
	if (!Rider) return;
	double Nearest = FMath::Square(ShoreReachCm);
	FVector Shore;
	bool bFound = false;
	for (const FVector& Point : ShorePoints)
	{
		const double Distance = FVector::DistSquared(GetActorLocation(), Point);
		FVector Location;
		if (Distance <= Nearest && FindStandingRoom(Point, Location))
		{
			Nearest = Distance;
			Shore = Location;
			bFound = true;
		}
	}
	if (bFound) LeaveAt(Shore);
}
