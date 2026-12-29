#pragma once

#include "CoreMinimal.h"
#include "Engine/Volume.h"
#include "FloraTransitionVolume.generated.h"

/** Optional soft boundary that fades vegetation density toward a volume's edges. */
UCLASS(BlueprintType)
class FLORAENGINERUNTIME_API AFloraTransitionVolume : public AVolume
{
    GENERATED_BODY()

public:
    AFloraTransitionVolume();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Transition")
    bool bEnabled = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Transition", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float EdgeDensityMultiplier = 0.15f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Transition", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float CoreDensityMultiplier = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Transition", meta = (ClampMin = "0.0"))
    float BlendDistance = 500.0f;

    UFUNCTION(BlueprintPure, Category = "Flora|Transition")
    float GetDensityMultiplierAtPoint(const FVector& Point) const;
};
