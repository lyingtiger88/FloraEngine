#include "Exclusion/FloraExclusionVolume.h"

AFloraExclusionVolume::AFloraExclusionVolume()
{
}

bool AFloraExclusionVolume::ContainsPoint(const FVector& Point) const
{
    return bEnabled && EncompassesPoint(Point, 0.0f);
}
