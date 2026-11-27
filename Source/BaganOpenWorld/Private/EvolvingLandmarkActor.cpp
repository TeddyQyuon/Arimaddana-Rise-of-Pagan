#include "EvolvingLandmarkActor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/GameInstance.h"

AEvolvingLandmarkActor::AEvolvingLandmarkActor()
{
	LandmarkMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LandmarkMesh"));
	SetRootComponent(LandmarkMesh);
	LandmarkMesh->SetMobility(EComponentMobility::Movable);
}

void AEvolvingLandmarkActor::BeginPlay()
{
	Super::BeginPlay();
	State = GetGameInstance()->GetSubsystem<UWorldStateSubsystem>();
	State->OnWorldPhaseChanged.AddUniqueDynamic(this, &AEvolvingLandmarkActor::ApplyStage);
	ApplyStage(State->CurrentPhase);
}

void AEvolvingLandmarkActor::ApplyStage(EBaganWorldPhase Phase)
{
	UStaticMesh* Mesh = nullptr;
	if (State->IsLandmarkUnlocked(LandmarkId))
	{
		for (int32 Index = static_cast<int32>(Phase); Index >= 0; --Index)
		{
			if (const auto* Stage = StageMeshes.Find(static_cast<EBaganWorldPhase>(Index)))
			{
				Mesh = Stage->LoadSynchronous();
				break;
			}
		}
	}
	LandmarkMesh->SetStaticMesh(Mesh);
	SetActorEnableCollision(Mesh != nullptr);
	OnPhaseVisualsUpdated(Phase);
}

void AEvolvingLandmarkActor::EndPlay(const EEndPlayReason::Type Reason)
{
	if (State.IsValid()) State->OnWorldPhaseChanged.RemoveDynamic(this, &AEvolvingLandmarkActor::ApplyStage);
	Super::EndPlay(Reason);
}
