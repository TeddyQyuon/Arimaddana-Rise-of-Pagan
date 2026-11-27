#include "BaganMountPawn.h"
#include "InputAction.h"
#include "Engine/World.h"
#include "BaganCharacter.h"
#include "BaganVitalsComponent.h"
#include "ProtagonistSubsystem.h"
#include "TempleSite.h"
#include "WorldStateSubsystem.h"
#include "EnhancedInputComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/GameInstance.h"

void ABaganMountPawn::SetupPlayerInputComponent(UInputComponent* Input)
{
	Super::SetupPlayerInputComponent(Input);
	bGalloping = false;
	if (auto* Enhanced = Cast<UEnhancedInputComponent>(Input))
	{
		if (SprintGallopAction)
		{
			Enhanced->BindAction(SprintGallopAction, ETriggerEvent::Triggered, this, &ABaganMountPawn::Gallop);
			Enhanced->BindAction(SprintGallopAction, ETriggerEvent::Completed, this, &ABaganMountPawn::Gallop);
		}
		if (ChargeAction) Enhanced->BindAction(ChargeAction, ETriggerEvent::Started, this, &ABaganMountPawn::TriggerElephantCharge);
	}
}

void ABaganMountPawn::Gallop(const FInputActionValue& Value) { bGalloping = Value.Get<bool>(); }

void ABaganMountPawn::Tick(float Delta)
{
	Super::Tick(Delta);
	if (!Rider) return;
	AddActorWorldRotation(FRotator(0, Axes.X*90.f*Delta, 0));
	if (FMath::IsNearlyZero(Axes.Y)) return;
	float Speed = MountType == EBaganMountType::BurmesePony ? 650.f : MountType == EBaganMountType::OxCart ? 260.f : 380.f;
	const float Cost = Delta * 9.f / GetGameInstance()->GetSubsystem<UProtagonistSubsystem>()->MountedEfficiency();
	const bool bCanGallop = bGalloping && Rider->Vitals->HasEnoughStamina(Cost);
	if (bCanGallop) Speed *= 1.7f;
	const FVector Start = GetActorLocation();
	FVector Ground;
	if (!FindGround(Start + GetActorForwardVector()*Speed*Axes.Y*Delta, Ground)) return;
	const FVector End = Ground + FVector::UpVector*(Hull->GetScaledCapsuleHalfHeight()+2.f);
	if (ATempleSite::BlocksPath(GetWorld(), Start, End, Hull->GetScaledCapsuleRadius(), Hull->GetScaledCapsuleHalfHeight()))
	{
		if (!bBoundaryBlocked) OnMountBlockedBySanctuary.Broadcast();
		bBoundaryBlocked = true;
		return;
	}
	bBoundaryBlocked = false;
	SetActorLocation(End, true);
	if (bCanGallop && !Start.Equals(GetActorLocation())) Rider->Vitals->ConsumeStamina(Cost);
}

void ABaganMountPawn::Dismount()
{
	if (!Rider) return;
	const FVector Side = GetActorRightVector()*(Hull->GetScaledCapsuleRadius() + Rider->GetCapsuleComponent()->GetScaledCapsuleRadius() + 20.f);
	FVector Location;
	if (FindStandingRoom(GetActorLocation()+Side, Location) || FindStandingRoom(GetActorLocation()-Side, Location)) LeaveAt(Location);
}

void ABaganMountPawn::TriggerElephantCharge()
{
	if (!Rider || !Rider->CanUseCombat() || MountType != EBaganMountType::WarElephant ||
		!(bUnlockedByStory || GetGameInstance()->GetSubsystem<UWorldStateSubsystem>()->UnlockedStoryFlags.Contains(TEXT("ElephantCharge")))) return;
	const FVector Start = GetActorLocation(), End = Start + GetActorForwardVector()*280.f;
	if (ATempleSite::BlocksPath(GetWorld(), Start, End, Hull->GetScaledCapsuleRadius())) return;
	TArray<FHitResult> Hits;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(BaganCharge), false, this);
	Params.AddIgnoredActor(Rider.Get());
	GetWorld()->SweepMultiByChannel(Hits, Start, End, FQuat::Identity, ECC_Visibility, FCollisionShape::MakeSphere(80.f), Params);
	for (const auto& Hit : Hits)
		if (IsValid(Hit.GetActor()) && Hit.GetActor()->ActorHasTag(TEXT("Bagan.DestructibleBarricade"))) Hit.GetActor()->Destroy();
}
