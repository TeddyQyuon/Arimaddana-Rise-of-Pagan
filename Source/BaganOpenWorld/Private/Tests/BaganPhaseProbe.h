#pragma once

#include "BaganTypes.h"
#include "BaganPhaseProbe.generated.h"

UCLASS(Transient)
class UBaganPhaseProbe : public UObject
{
	GENERATED_BODY()
public:
	int32 Calls = 0;
	EBaganWorldPhase LastPhase = EBaganWorldPhase::Act1_1056_PaganWalls;
	UFUNCTION()
	void Record(EBaganWorldPhase Phase) { ++Calls; LastPhase = Phase; }
};
