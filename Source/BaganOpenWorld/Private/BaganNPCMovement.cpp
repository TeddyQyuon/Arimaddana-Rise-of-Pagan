#include "BaganNPCMovement.h"
#include "BaganNPC.h"
#include "TempleSite.h"
#include "Components/CapsuleComponent.h"

bool UBaganNPCMovement::MoveUpdatedComponentImpl(const FVector& Delta, const FQuat& Rotation, bool bSweep, FHitResult* Hit, ETeleportType Teleport)
{
	const auto* NPC = Cast<ABaganNPC>(GetOwner());
	if (NPC && NPC->GetNPCRole() == ENPCRole::RoyalGuard && !Delta.IsNearlyZero())
	{
		const FVector Start = UpdatedComponent->GetComponentLocation();
		const auto* Capsule = NPC->GetCapsuleComponent();
		if (ATempleSite::BlocksPath(GetWorld(), Start, Start+Delta, Capsule->GetScaledCapsuleRadius(), Capsule->GetScaledCapsuleHalfHeight()))
		{
			if (Hit) *Hit = FHitResult();
			return false;
		}
	}
	return Super::MoveUpdatedComponentImpl(Delta, Rotation, bSweep, Hit, Teleport);
}
