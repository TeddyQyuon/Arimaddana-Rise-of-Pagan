#include "MissionSubsystem.h"
#include "BaganMissionData.h"

bool UMissionSubsystem::StartMission(UBaganMissionData* MissionData)
{
	if (!CanStartMission(MissionData))
	{
		return false;
	}

	ActiveMission = MissionData;
	OnMissionStarted.Broadcast(ActiveMission);
	return true;
}

bool UMissionSubsystem::CompleteMission()
{
	if (!ActiveMission)
	{
		return false;
	}

	UBaganMissionData* FinishedMission = ActiveMission;
	ActiveMission = nullptr;

	if (!FinishedMission->MissionId.IsNone())
	{
		CompletedMissions.Add(FinishedMission->MissionId);
	}

	PlayerCash += FMath::Max(0, FinishedMission->CashReward);
	OnMissionCompleted.Broadcast(FinishedMission);
	return true;
}

bool UMissionSubsystem::IsMissionCompleted(FName MissionId) const
{
	return !MissionId.IsNone() && CompletedMissions.Contains(MissionId);
}

bool UMissionSubsystem::CanStartMission(const UBaganMissionData* MissionData) const
{
	if (!MissionData || ActiveMission != nullptr || MissionData->MissionId.IsNone())
	{
		return false;
	}

	if (IsMissionCompleted(MissionData->MissionId))
	{
		return false;
	}

	for (const FName& PrereqId : MissionData->PrerequisiteMissions)
	{
		if (!IsMissionCompleted(PrereqId))
		{
			return false;
		}
	}

	return true;
}
