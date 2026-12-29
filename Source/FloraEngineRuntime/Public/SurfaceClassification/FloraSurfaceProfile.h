#pragma once

#include "CoreMinimal.h"
#include "Engine/PrimaryDataAsset.h"
#include "FloraSurfaceProfile.generated.h"

class UPhysicalMaterial;
class UMaterialInterface;

UENUM(BlueprintType)
enum class EFloraSurfaceCategory : uint8
{
    Unknown,
    Soil,
    Grass,
    Sand,
    Gravel,
    Rock,
    Asphalt,
    Concrete,
    Brick,
    Metal,
    Wood,
    Water,
    Custom
};

/** Reusable rule set describing whether vegetation may grow on a surface. */
UCLASS(BlueprintType)
class FLORAENGINERUNTIME_API UFloraSurfaceProfile : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flora|Surface")
    EFloraSurfaceCategory Category = EFloraSurfaceCategory::Unknown;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flora|Surface")
    bool bAllowGrowth = true;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flora|Surface", meta = (ClampMin = "0.0", ClampMax = "10.0"))
    float DensityMultiplier = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flora|Surface")
    bool bOverrideMaximumSlope = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flora|Surface", meta = (ClampMin = "0.0", ClampMax = "89.9", EditCondition = "bOverrideMaximumSlope"))
    float MaximumSlopeDegrees = 45.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flora|Surface|Detection")
    TArray<TObjectPtr<UPhysicalMaterial>> PhysicalMaterials;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flora|Surface|Detection")
    TArray<TObjectPtr<UMaterialInterface>> Materials;
};
