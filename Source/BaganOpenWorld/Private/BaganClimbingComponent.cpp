#include "BaganClimbingComponent.h"
#include "Engine/World.h"
#include "BaganCharacter.h"
#include "BaganVitalsComponent.h"
#include "TempleSite.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/GameInstance.h"
#include "ProtagonistSubsystem.h"

UBaganClimbingComponent::UBaganClimbingComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

EBaganClimbSurface UBaganClimbingComponent::Classify(const AActor* Actor) const
{
	if (!IsValid(Actor) || Actor->IsA<ATempleSite>() || Actor->ActorHasTag(TEXT("Bagan.NoClimb.EnshrinedStupa"))) return EBaganClimbSurface::None;
	if (Actor->ActorHasTag(TEXT("Bagan.Climb.CityWall"))) return EBaganClimbSurface::CityWall;
	if (Actor->ActorHasTag(TEXT("Bagan.Climb.TimberRoof"))) return EBaganClimbSurface::TimberRoof;
	if (Actor->ActorHasTag(TEXT("Bagan.Climb.BambooScaffold"))) return EBaganClimbSurface::BambooScaffold;
	if (Actor->ActorHasTag(TEXT("Bagan.Climb.ToddyPalm"))) return EBaganClimbSurface::ToddyPalm;
	return EBaganClimbSurface::None;
}

bool UBaganClimbingComponent::CanClimbActor(const AActor* Candidate) const
{
	return Classify(Candidate) != EBaganClimbSurface::None;
}

bool UBaganClimbingComponent::TryStartClimb()
{
	auto* Character = Cast<ABaganCharacter>(GetOwner());
	if (!Character || !Character->Vitals->HasEnoughStamina(1.f)) return false;
	const FVector Start = Character->GetActorLocation();
	FHitResult Hit;
	if (!GetWorld()->LineTraceSingleByChannel(Hit, Start, Start + Character->GetActorForwardVector()*110.f,
		ECC_Visibility, FCollisionQueryParams(SCENE_QUERY_STAT(BaganClimb), false, Character)) || !CanClimbActor(Hit.GetActor())) return false;
	Contact = Hit.GetActor();
	Surface = Classify(Contact.Get());
	Normal = Hit.ImpactNormal;
	Character->GetCharacterMovement()->StopMovementImmediately();
	Character->GetCharacterMovement()->SetMovementMode(MOVE_Flying);
	SetComponentTickEnabled(true);
	return true;
}

void UBaganClimbingComponent::StopClimb()
{
	if (!IsClimbing()) return;
	Surface = EBaganClimbSurface::None;
	Contact.Reset();
	LateralInput = 0.f;
	auto* Movement = CastChecked<ABaganCharacter>(GetOwner())->GetCharacterMovement();
	Movement->StopMovementImmediately();
	Movement->SetMovementMode(MOVE_Falling);
	SetComponentTickEnabled(false);
}

void UBaganClimbingComponent::TickComponent(float Delta, ELevelTick Type, FActorComponentTickFunction* Tick)
{
	Super::TickComponent(Delta, Type, Tick);
	auto* Character = CastChecked<ABaganCharacter>(GetOwner());
	const FVector Start = Character->GetActorLocation();
	FHitResult Hit;
	if (!GetWorld()->LineTraceSingleByChannel(Hit, Start, Start - Normal*125.f, ECC_Visibility,
		FCollisionQueryParams(SCENE_QUERY_STAT(BaganClimbContact), false, Character)) ||
		Hit.GetActor() != Contact.Get() || !CanClimbActor(Hit.GetActor()) || !Character->Vitals->ConsumeStamina(9.f*Delta))
	{
		StopClimb();
		return;
	}
	Normal = Hit.ImpactNormal;
	const bool bAgile = Surface == EBaganClimbSurface::ToddyPalm || Surface == EBaganClimbSurface::BambooScaffold;
	const float Bonus = bAgile ? Character->GetGameInstance()->GetSubsystem<UProtagonistSubsystem>()->ClimbSpeedBonus() : 1.f;
	const FVector Up = FVector::VectorPlaneProject(FVector::UpVector, Normal).GetSafeNormal();
	const FVector Side = FVector::CrossProduct(Up, -Normal);
	Character->AddActorWorldOffset((Up + Side*LateralInput).GetSafeNormal()*160.f*Delta*Bonus, true);
	LateralInput = 0.f;
}
