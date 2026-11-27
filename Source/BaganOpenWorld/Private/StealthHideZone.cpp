#include "StealthHideZone.h"
#include "BaganCharacter.h"
#include "BaganCombatComponent.h"
#include "BaganGuardController.h"
#include "BaganRiddenPawn.h"
#include "WantedLevelComponent.h"
#include "ProtagonistSubsystem.h"
#include "Components/BoxComponent.h"
#include "EngineUtils.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"

AStealthHideZone::AStealthHideZone()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = .15f;
	CoverBounds = CreateDefaultSubobject<UBoxComponent>(TEXT("CoverBounds"));
	SetRootComponent(CoverBounds);
	CoverBounds->SetBoxExtent(FVector(350,350,180));
	CoverBounds->SetCollisionProfileName(TEXT("Trigger"));
}

void AStealthHideZone::Tick(float Delta)
{
	Super::Tick(Delta);
	APawn* Pawn = UGameplayStatics::GetPlayerPawn(this, 0);
	auto* Hero = ABaganRiddenPawn::ResolveRider(Pawn);
	auto* Wanted = Hero ? Hero->GetWantedComponent() : nullptr;
	if (LastWanted.IsValid() && LastWanted.Get() != Wanted) LastWanted->SetCover(this, 0.f);
	LastWanted = Wanted;
	bPlayerConcealed = Hero && Hero == Pawn && CoverBounds->IsOverlappingActor(Pawn) &&
		(Hero->Combat->bIsCrouchedStealth || (CoverType == EStealthCoverType::MarketCrowd && Hero->GetVelocity().Size2D() < 180.f));
	if (bPlayerConcealed)
	{
		for (TActorIterator<ABaganGuardController> It(GetWorld()); It; ++It)
		{
			if (It->GetPawn() && FVector::DistSquared(It->GetPawn()->GetActorLocation(), Hero->GetActorLocation()) < FMath::Square(230.f))
			{
				bPlayerConcealed = false;
				break;
			}
		}
	}
	if (Wanted)
	{
		const float Bonus = CoverType == EStealthCoverType::MarketCrowd ? GetGameInstance()->GetSubsystem<UProtagonistSubsystem>()->CrowdDecayBonus() : 1.f;
		Wanted->SetCover(this, bPlayerConcealed ? 2.f*Bonus : 0.f);
	}
}

void AStealthHideZone::EndPlay(const EEndPlayReason::Type Reason)
{
	if (LastWanted.IsValid()) LastWanted->SetCover(this, 0.f);
	Super::EndPlay(Reason);
}
