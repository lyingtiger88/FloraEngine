#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FloraScatterComponent.generated.h"

class UFloraSpeciesAsset;
class UHierarchicalInstancedStaticMeshComponent;
class UPrimitiveComponent;

/** Deterministic surface distribution adapter using HISM output. */
UCLASS(ClassGroup = (Flora), BlueprintType, Blueprintable, meta = (BlueprintSpawnableComponent))
class FLORAENGINERUNTIME_API UFloraScatterComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UFloraScatterComponent();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Distribution")
    TObjectPtr<UFloraSpeciesAsset> Species = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flora|Distribution")
    TObjectPtr<UPrimitiveComponent> TargetSurface = nullptr;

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
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> GeneratedInstances = nullptr;

private:
    UPrimitiveComponent* ResolveTargetSurface() const;
    UHierarchicalInstancedStaticMeshComponent* GetOrCreateInstanceComponent();
};