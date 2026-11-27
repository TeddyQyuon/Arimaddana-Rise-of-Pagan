#include "WorldStateSubsystem.h"

bool UWorldStateSubsystem::AdvanceWorldPhase(EBaganWorldPhase Phase)
{
	if (Phase <= CurrentPhase || Phase > EBaganWorldPhase::Epilogue_1060_MyinkabaMonQuarter) return false;
	RestorePhase(Phase);
	return true;
}

void UWorldStateSubsystem::RestorePhase(EBaganWorldPhase Phase)
{
	CurrentPhase = Phase;
	OnWorldPhaseChanged.Broadcast(Phase);
}

void UWorldStateSubsystem::ApplyMilestone(FName Id)
{
	if (Id == TEXT("M05")) AdvanceWorldPhase(EBaganWorldPhase::Act2_1057_ThatonExpedition);
	if (Id == TEXT("M07")) UnlockedStoryFlags.Add(TEXT("ElephantCharge"));
	if (Id == TEXT("M10")) AdvanceWorldPhase(EBaganWorldPhase::Act3_1058_ShwesandawRising);
	if (Id == TEXT("M12")) AdvanceWorldPhase(EBaganWorldPhase::Act3_1059_LokanandaPort);
	if (Id == TEXT("M15")) AdvanceWorldPhase(EBaganWorldPhase::Epilogue_1060_MyinkabaMonQuarter);
}

bool UWorldStateSubsystem::IsLandmarkUnlocked(FName LandmarkId) const
{
	if (LandmarkId == TEXT("Shwesandaw")) return CurrentPhase >= EBaganWorldPhase::Act3_1058_ShwesandawRising;
	if (LandmarkId == TEXT("Lokananda")) return CurrentPhase >= EBaganWorldPhase::Act3_1059_LokanandaPort;
	if (LandmarkId == TEXT("MyinkabaMonQuarter")) return CurrentPhase >= EBaganWorldPhase::Epilogue_1060_MyinkabaMonQuarter;
	return LandmarkId == TEXT("Shwezigon") || LandmarkId == TEXT("TharabarGate") || LandmarkId == TEXT("Bupaya") ||
		LandmarkId == TEXT("NatHlaungKyaung") || LandmarkId == TEXT("Pahtothamya") || LandmarkId == TEXT("MyinkabaPagoda");
}
