#include "Exclusion/FloraTransitionVolume.h"
#include "Components/BrushComponent.h"

AFloraTransitionVolume::AFloraTransitionVolume()
{
}

float AFloraTransitionVolume::GetDensityMultiplierAtPoint(const FVector& Point) const
{
    if (!bEnabled || !EncompassesPoint(Point, 0.0f) || !GetBrushComponent())
    {
        return 1.0f;
    }

    const FBox Bounds = GetBrushComponent()->Bounds.GetBox();
    const float DistanceToEdge = FMath::Max(0.0f, FMath::Min(
        FMath::Min3(Point.X - Bounds.Min.X, Bounds.Max.X - Point.X, Point.Y - Bounds.Min.Y),
        FMath::Min(Point.Y - Bounds.Max.Y, FMath::Min3(
            Point.Z - Bounds.Min.Z, Bounds.Max.Z - Point.Z, BlendDistance + 1.0f))));

    const float Alpha = BlendDistance <= KINDA_SMALL_NUMBER
        ? 1.0f : FMath::Clamp(DistanceToEdge / BlendDistance, 0.0f, 1.0f);

    return FMath::Lerp(
        FMath::Clamp(EdgeDensityMultiplier, 0.0f, 1.0f),
        FMath::Clamp(CoreDensityMultiplier, 0.0f, 1.0f),
        Alpha);
}
