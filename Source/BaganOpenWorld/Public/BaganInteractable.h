#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "BaganInteractable.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class UBaganInteractable : public UInterface
{
	GENERATED_BODY()
};

/**
 * Interface for interactive world actors in Bagan (temple plaques, NPCs, vehicles, evidence).
 */
class BAGANOPENWORLD_API IBaganInteractable
{
	GENERATED_BODY()

public:
	/** Triggered when a player or actor interacts with this object. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	void Interact(AActor* InstigatorActor);

	/** Short UI prompt displayed when the player targets this interactable. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	FText GetInteractPrompt() const;
};
