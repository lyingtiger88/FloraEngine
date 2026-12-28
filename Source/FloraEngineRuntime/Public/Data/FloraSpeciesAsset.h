#pragma once
#include "CoreMinimal.h"
#include "Engine/PrimaryDataAsset.h"
#include "FloraSpeciesAsset.generated.h"

class UStaticMesh;

/** Reusable data definition for one vegetation species. */
UCLASS(BlueprintType)
class FLORAENGINERUNTIME_API UFloraSpeciesAsset : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flora|Species")
    TObjectPtr<UStaticMesh> StaticMesh = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flora|Distribution", meta = (ClampMin = "0.01"))
    float DensityPer100SquareMeters = 35.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flora|Distribution", meta = (ClampMin = "0.01"))
    float MinimumScale = 0.8f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flora|Distribution", meta = (ClampMin = "0.01"))
    float MaximumScale = 1.2f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flora|Distribution", meta = (ClampMin = "0.0", ClampMax = "89.9"))
    float MaximumSlopeDegrees = 45.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flora|Distribution")
    bool bAlignToSurfaceNormal = true;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flora|Distribution")
    bool bRandomYaw = true;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flora|Distribution")
    float SurfaceOffset = 0.0f;

    virtual FPrimaryAssetId GetPrimaryAssetId() const override;
};