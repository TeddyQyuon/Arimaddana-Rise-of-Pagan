#include "BaganGameMode.h"
#include "BaganCharacter.h"

ABaganGameMode::ABaganGameMode()
{
	DefaultPawnClass = ABaganCharacter::StaticClass();
}
