#pragma once

#include "CoreMinimal.h"
#include "Engine/Volume.h"
#include "FloraExclusionVolume.generated.h"

/** Any distribution point inside this volume is rejected. */
UCLASS(BlueprintType)
class FLORAENGINERUNTIME_API AFloraExclusionVolume : public AVolume
{
    GENERATED_BODY()

public:
    AFloraExclusionVolume();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Exclusion")
    bool bEnabled = true;

    UFUNCTION(BlueprintPure, Category = "Flora|Exclusion")
    bool ContainsPoint(const FVector& Point) const;
};
