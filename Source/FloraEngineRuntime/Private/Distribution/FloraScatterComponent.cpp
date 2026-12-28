#include "Distribution/FloraScatterComponent.h"
#include "Data/FloraSpeciesAsset.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

UFloraScatterComponent::UFloraScatterComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

UPrimitiveComponent* UFloraScatterComponent::ResolveTargetSurface() const
{
    if (TargetSurface) return TargetSurface;
    const AActor* Owner = GetOwner();
    return Owner ? Owner->FindComponentByClass<UPrimitiveComponent>() : nullptr;
}

UHierarchicalInstancedStaticMeshComponent* UFloraScatterComponent::GetOrCreateInstanceComponent()
{
    AActor* Owner = GetOwner();
    if (!Owner || !Owner->GetRootComponent() || !Species || !Species->StaticMesh) return nullptr;

    if (!GeneratedInstances)
    {
        GeneratedInstances = NewObject<UHierarchicalInstancedStaticMeshComponent>(
            Owner, UHierarchicalInstancedStaticMeshComponent::StaticClass(), TEXT("FloraGeneratedInstances"));
        if (!GeneratedInstances) return nullptr;

        GeneratedInstances->SetMobility(Owner->GetRootComponent()->GetMobility());
        GeneratedInstances->SetupAttachment(Owner->GetRootComponent());
        GeneratedInstances->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        GeneratedInstances->SetGenerateOverlapEvents(false);
        Owner->AddInstanceComponent(GeneratedInstances);
        GeneratedInstances->RegisterComponent();
    }

    GeneratedInstances->SetStaticMesh(Species->StaticMesh);
    return GeneratedInstances;
}

int32 UFloraScatterComponent::GenerateDistribution()
{
    ClearDistribution();

    UWorld* World = GetWorld();
    UPrimitiveComponent* Surface = ResolveTargetSurface();
    if (!World || !Surface || !Species || !Species->StaticMesh)
    {
        UE_LOG(LogTemp, Warning, TEXT("FloraEngine: world, target surface and species mesh are required."));
        return 0;
    }

    UHierarchicalInstancedStaticMeshComponent* Instances = GetOrCreateInstanceComponent();
    if (!Instances) return 0;

    const FBoxSphereBounds Bounds = Surface->Bounds;
    const FVector Origin = Bounds.Origin;
    const FVector Extent = Bounds.BoxExtent;
    const float Density = FMath::Max(0.01f, Species->DensityPer100SquareMeters);
    // Unreal world distance is centimetres: 100 square metres = 1,000,000 cm^2.
    const float CellSize = FMath::Sqrt(1000000.0f / Density);
    if (!FMath::IsFinite(CellSize) || CellSize <= KINDA_SMALL_NUMBER) return 0;

    const int32 CountX = FMath::Max(1, FMath::CeilToInt((Extent.X * 2.0f) / CellSize));
    const int32 CountY = FMath::Max(1, FMath::CeilToInt((Extent.Y * 2.0f) / CellSize));
    const int64 Requested = static_cast<int64>(CountX) * static_cast<int64>(CountY);
    const int32 Limit = FMath::Max(1, MaximumSampleCount);
    const float ScaleFactor = Requested > Limit
        ? FMath::Sqrt(static_cast<float>(Requested) / static_cast<float>(Limit)) : 1.0f;
    const float Step = CellSize * ScaleFactor;
    const int32 StepsX = FMath::Max(1, FMath::CeilToInt((Extent.X * 2.0f) / Step));
    const int32 StepsY = FMath::Max(1, FMath::CeilToInt((Extent.Y * 2.0f) / Step));

    FRandomStream Random(RandomSeed);
    FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(FloraEngineScatter), true);
    // Do not ignore the owner: the target surface is often a component on that actor.
    const float MinimumUpDot = FMath::Cos(FMath::DegreesToRadians(
        FMath::Clamp(Species->MaximumSlopeDegrees, 0.0f, 89.9f)));
    int32 Added = 0;
    int32 Attempts = 0;

    for (int32 Y = 0; Y < StepsY && Added < Limit && Attempts < Limit; ++Y)
    {
        for (int32 X = 0; X < StepsX && Added < Limit && Attempts < Limit; ++X)
        {
            ++Attempts;
            const float SX = FMath::Min(Origin.X - Extent.X + (static_cast<float>(X) + Random.FRand()) * Step, Origin.X + Extent.X);
            const float SY = FMath::Min(Origin.Y - Extent.Y + (static_cast<float>(Y) + Random.FRand()) * Step, Origin.Y + Extent.Y);
            const FVector Start(SX, SY, Origin.Z + Extent.Z + TraceHeight);
            const FVector End(SX, SY, Origin.Z - Extent.Z - TraceDepth);

            FHitResult Hit;
            if (!World->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, QueryParams)) continue;
            if (Hit.GetComponent() != Surface) continue;

            const FVector Normal = Hit.ImpactNormal.GetSafeNormal();
            if (FVector::DotProduct(Normal, FVector::UpVector) < MinimumUpDot) continue;

            FQuat Rotation = Species->bAlignToSurfaceNormal
                ? FQuat::FindBetweenNormals(FVector::UpVector, Normal) : FQuat::Identity;
            if (Species->bRandomYaw)
            {
                Rotation = FQuat(Normal, FMath::DegreesToRadians(Random.FRandRange(0.0f, 360.0f))) * Rotation;
            }

            const float MinScale = FMath::Min(Species->MinimumScale, Species->MaximumScale);
            const float MaxScale = FMath::Max(Species->MinimumScale, Species->MaximumScale);
            const float Scale = Random.FRandRange(MinScale, MaxScale);
            const FVector Location = Hit.ImpactPoint + Normal * Species->SurfaceOffset;
            Instances->AddInstance(FTransform(Rotation, Location, FVector(Scale)), true);
            ++Added;
        }
    }

    UE_LOG(LogTemp, Log, TEXT("FloraEngine: generated %d instances for %s (%d samples)."),
        Added, *Species->GetName(), Attempts);
    return Added;
}

void UFloraScatterComponent::ClearDistribution()
{
    if (GeneratedInstances) GeneratedInstances->ClearInstances();
}

int32 UFloraScatterComponent::GetGeneratedInstanceCount() const
{
    return GeneratedInstances ? GeneratedInstances->GetInstanceCount() : 0;
}