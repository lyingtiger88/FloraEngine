#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Distribution/FloraSpeciesMixEntry.h"
#include "FloraScatterComponent.generated.h"

class AFloraExclusionVolume;
class UFloraSpeciesAsset;
class UFloraSurfaceProfile;
class UHierarchicalInstancedStaticMeshComponent;
class UPrimitiveComponent;
struct FHitResult;
struct FCollisionQueryParams;
class UWorld;

/** Deterministic vegetation distribution with surface rules and optional species mixing. */
UCLASS(ClassGroup = (Flora), BlueprintType, Blueprintable, meta = (BlueprintSpawnableComponent))
class FLORAENGINERUNTIME_API UFloraScatterComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UFloraScatterComponent();

    /** Used when SpeciesMix is empty; retained for backwards compatibility. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Distribution")
    TObjectPtr<UFloraSpeciesAsset> Species = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Distribution")
    TArray<FFloraSpeciesMixEntry> SpeciesMix;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Distribution")
    TObjectPtr<UPrimitiveComponent> TargetSurface = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Distribution", meta = (ClampMin = "0.0", ClampMax = "10.0"))
    float DensityMultiplier = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Surface")
    TArray<TObjectPtr<UFloraSurfaceProfile>> SurfaceProfiles;

    /** If true, surfaces without a matching profile keep the legacy growable behavior. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Surface")
    bool bAllowUnclassifiedSurfaces = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Exclusion")
    bool bUseExclusionVolumes = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Distribution")
    bool bUseTransitionVolumes = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Performance", meta = (ClampMin = "0"))
    int32 InstanceStartCullDistance = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Performance", meta = (ClampMin = "0"))
    int32 InstanceEndCullDistance = 0;

    /** Zero disables obstacle checks. Positive values reserve a clear radius around each plant. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Exclusion", meta = (ClampMin = "0.0"))
    float ObstacleClearanceRadius = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Environment")
    bool bUseWorldHeightFilter = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Environment", meta = (EditCondition = "bUseWorldHeightFilter"))
    float MinimumWorldHeight = -100000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Environment", meta = (EditCondition = "bUseWorldHeightFilter"))
    float MaximumWorldHeight = 100000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Distribution")
    int32 RandomSeed = 1337;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Distribution", meta = (ClampMin = "1"))
    int32 MaximumSampleCount = 50000;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Distribution", meta = (ClampMin = "100.0"))
    float TraceHeight = 5000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Distribution", meta = (ClampMin = "100.0"))
    float TraceDepth = 10000.0f;

    UFUNCTION(BlueprintCallable, Category = "Flora|Distribution")
    int32 GenerateDistribution();

    UFUNCTION(BlueprintCallable, Category = "Flora|Distribution")
    void ClearDistribution();

    UFUNCTION(BlueprintPure, Category = "Flora|Distribution")
    int32 GetGeneratedInstanceCount() const;

protected:
    UPROPERTY(Transient)
    TArray<TObjectPtr<UHierarchicalInstancedStaticMeshComponent>> GeneratedInstanceComponents;

private:
    UPrimitiveComponent* ResolveTargetSurface() const;
    UHierarchicalInstancedStaticMeshComponent* GetOrCreateInstanceComponent(UFloraSpeciesAsset* ForSpecies);
    UFloraSpeciesAsset* ChooseSpecies(FRandomStream& Random) const;
    bool EvaluateSurfaceRules(const FHitResult& Hit, float& OutDensityMultiplier, float& OutMaximumSlope) const;
    bool IsPointExcluded(const FVector& Point, UWorld* World, UPrimitiveComponent* Surface,
        const TArray<AFloraExclusionVolume*>& ExclusionVolumes,
        const FCollisionQueryParams& QueryParams) const;
};
