#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "BaganNPCMovement.generated.h"

UCLASS()
class BAGANOPENWORLD_API UBaganNPCMovement : public UCharacterMovementComponent
{
	GENERATED_BODY()
protected:
	virtual bool MoveUpdatedComponentImpl(const FVector& Delta, const FQuat& Rotation, bool bSweep, FHitResult* Hit, ETeleportType Teleport) override;
};
