#pragma once

#include "CoreMinimal.h"
#include "FloraSpeciesMixEntry.generated.h"

class UFloraSpeciesAsset;

/** Relative selection weight for one species in a scatter component. */
USTRUCT(BlueprintType)
struct FLORAENGINERUNTIME_API FFloraSpeciesMixEntry
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Species Mix")
    TObjectPtr<UFloraSpeciesAsset> Species = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Species Mix", meta = (ClampMin = "0.0"))
    float Weight = 1.0f;
};
