#include "TempleSite.h"
#include "BaganCharacter.h"
#include "WantedLevelComponent.h"
#include "Components/BoxComponent.h"
#include "EngineUtils.h"
#include "Components/SceneComponent.h"
#include "Kismet/KismetSystemLibrary.h"

ATempleSite::ATempleSite()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	SacredZoneBounds = CreateDefaultSubobject<UBoxComponent>(TEXT("SacredZoneBounds"));
	SacredZoneBounds->SetupAttachment(SceneRoot);
	SacredZoneBounds->SetBoxExtent(FVector(1200.0f, 1200.0f, 400.0f));
	SacredZoneBounds->SetCollisionProfileName(TEXT("Trigger"));
	SacredZoneBounds->SetGenerateOverlapEvents(true);

	PlaqueBounds = CreateDefaultSubobject<UBoxComponent>(TEXT("PlaqueBounds"));
	PlaqueBounds->SetupAttachment(SceneRoot);
	PlaqueBounds->SetBoxExtent(FVector(35,35,60));
	PlaqueBounds->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	PlaqueBounds->SetCollisionResponseToAllChannels(ECR_Ignore);
	PlaqueBounds->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	TempleName = NSLOCTEXT("BaganTemple", "DefaultTempleName", "Shwesandaw Pagoda");
	HistoryBlurb = NSLOCTEXT(
		"BaganTemple",
		"DefaultHistoryBlurb",
		"Traditionally raised by King Anawrahta after the conquest of Thaton (c. 1057) to enshrine sacred hair relics of the Buddha."
	);
}

void ATempleSite::BeginPlay()
{
	Super::BeginPlay();

	if (SacredZoneBounds)
	{
		SacredZoneBounds->OnComponentBeginOverlap.AddDynamic(this, &ATempleSite::OnSacredZoneBeginOverlap);
		SacredZoneBounds->OnComponentEndOverlap.AddDynamic(this, &ATempleSite::OnSacredZoneEndOverlap);
		TArray<AActor*> Initial;
		SacredZoneBounds->GetOverlappingActors(Initial, ABaganCharacter::StaticClass());
		for (AActor* Actor : Initial)
			OnSacredZoneBeginOverlap(SacredZoneBounds, Actor, nullptr, 0, false, FHitResult());
	}
}

void ATempleSite::OnSacredZoneBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (ABaganCharacter* BaganChar = Cast<ABaganCharacter>(OtherActor))
	{
		Visitors.Add(BaganChar);
		BaganChar->UpdateTemple(this, true);

		if (bClearWantedOnEntry)
		{
			if (UWantedLevelComponent* Wanted = BaganChar->GetWantedComponent())
			{
				Wanted->ClearHeat();
			}
		}
	}
}

void ATempleSite::OnSacredZoneEndOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	if (ABaganCharacter* BaganChar = Cast<ABaganCharacter>(OtherActor))
	{
		if (SacredZoneBounds->IsOverlappingActor(BaganChar)) return;
		Visitors.Remove(BaganChar);
		BaganChar->UpdateTemple(this, false);
	}
}

void ATempleSite::EndPlay(const EEndPlayReason::Type Reason)
{
	for (auto Visitor : Visitors)
		if (Visitor.IsValid()) Visitor->UpdateTemple(this, false);
	SacredZoneBounds->OnComponentBeginOverlap.RemoveDynamic(this, &ATempleSite::OnSacredZoneBeginOverlap);
	SacredZoneBounds->OnComponentEndOverlap.RemoveDynamic(this, &ATempleSite::OnSacredZoneEndOverlap);
	Super::EndPlay(Reason);
}

void ATempleSite::Interact_Implementation(AActor* InstigatorActor)
{
	OnTempleInfo.Broadcast(TempleName, HistoryBlurb);

	const FString DisplayMessage = FString::Printf(TEXT("[%s] %s"), *TempleName.ToString(), *HistoryBlurb.ToString());
	UKismetSystemLibrary::PrintString(
		this,
		DisplayMessage,
		true,
		true,
		FLinearColor(0.95f, 0.78f, 0.25f, 1.0f),
		8.0f
	);
}

FText ATempleSite::GetInteractPrompt_Implementation() const
{
	return FText::Format(
		NSLOCTEXT("BaganTemple", "InspectTemplePrompt", "Inspect {0}"),
		TempleName
	);
}

bool ATempleSite::BlocksPath(UWorld* World, const FVector& Start, const FVector& End, float Radius, float HalfHeight)
{
	for (TActorIterator<ATempleSite> It(World); It; ++It)
	{
		const auto* Box = It->SacredZoneBounds.Get();
		if (!Box->IsQueryCollisionEnabled()) continue;
		const auto& Pose = Box->GetComponentTransform();
		const FVector A = Pose.InverseTransformPositionNoScale(Start);
		const FVector B = Pose.InverseTransformPositionNoScale(End);
		const FVector Extent = Box->GetScaledBoxExtent() + FVector(Radius, Radius, FMath::Max(Radius, HalfHeight));
		const FBox Limits(-Extent, Extent);
		if (Limits.IsInsideOrOn(A) || Limits.IsInsideOrOn(B) || FMath::LineBoxIntersection(Limits, A, B, B-A)) return true;
	}
	return false;
}
