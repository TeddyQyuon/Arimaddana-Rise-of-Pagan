#include "BaganMissionData.h"

FPrimaryAssetId UBaganMissionData::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(FPrimaryAssetType(TEXT("Mission")), MissionId.IsNone() ? GetFName() : MissionId);
}
