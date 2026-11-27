#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BaganGameMode.generated.h"

/**
 * Default GameMode for Arimaddana: Rise of Pagan, spawning ABaganCharacter as the default pawn.
 */
UCLASS()
class BAGANOPENWORLD_API ABaganGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ABaganGameMode();
};
