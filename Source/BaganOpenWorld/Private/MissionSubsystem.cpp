#include "MissionSubsystem.h"
#include "BaganMissionData.h"
#include "BaganEconomySubsystem.h"
#include "WorldStateSubsystem.h"
#include "Engine/GameInstance.h"

bool UMissionSubsystem::StartMission(UBaganMissionData* MissionData)
{
	if (!CanStartMission(MissionData))
	{
		return false;
	}

	MissionAssets.Add(MissionData->MissionId, TSoftObjectPtr<UBaganMissionData>(MissionData));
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
	const int64 Reward = FMath::Max(0, FinishedMission->CashReward);
	if (FinishedMission->MissionId.IsNone() || CompletedMissions.Contains(FinishedMission->MissionId) ||
		PlayerCash > MAX_int64 - Reward || !GetGameInstance()->GetSubsystem<UBaganEconomySubsystem>()->AddSilverPe(Reward * 16)) return false;
	ActiveMission = nullptr;
	CompletedMissions.Add(FinishedMission->MissionId);
	PlayerCash += Reward;
	GetGameInstance()->GetSubsystem<UWorldStateSubsystem>()->ApplyMilestone(FinishedMission->MissionId);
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

UBaganMissionData* UMissionSubsystem::FindMission(FName Id) const
{
	if (Id.IsNone()) return nullptr;
	if (const auto* Asset = MissionAssets.Find(Id))
		if (auto* Mission = Asset->LoadSynchronous()) return Mission->MissionId == Id ? Mission : nullptr;
	auto* Mission = LoadObject<UBaganMissionData>(nullptr, *FString::Printf(TEXT("/Game/Data/Missions/DA_%s.DA_%s"), *Id.ToString(), *Id.ToString()));
	return Mission && Mission->MissionId == Id ? Mission : nullptr;
}
