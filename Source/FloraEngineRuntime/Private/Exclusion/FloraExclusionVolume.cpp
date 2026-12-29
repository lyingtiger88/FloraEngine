#include "Exclusion/FloraExclusionVolume.h"

AFloraExclusionVolume::AFloraExclusionVolume()
{
    bColored = true;
    BrushColor = FColor(220, 70, 70);
}

bool AFloraExclusionVolume::ContainsPoint(const FVector& Point) const
{
    return bEnabled && EncompassesPoint(Point, 0.0f);
}
