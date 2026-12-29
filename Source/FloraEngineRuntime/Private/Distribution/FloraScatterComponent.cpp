#include "Distribution/FloraScatterComponent.h"

#include "Data/FloraSpeciesAsset.h"
#include "SurfaceClassification/FloraSurfaceProfile.h"
#include "SurfaceClassification/FloraSurfaceComponent.h"
#include "Exclusion/FloraExclusionVolume.h"
#include "Exclusion/FloraTransitionVolume.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/World.h"
#include "Engine/EngineTypes.h"
#include "EngineUtils.h"
#include "GameFramework/Actor.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "Materials/MaterialInterface.h"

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

UHierarchicalInstancedStaticMeshComponent* UFloraScatterComponent::GetOrCreateInstanceComponent(UFloraSpeciesAsset* ForSpecies)
{
    AActor* Owner = GetOwner();
    if (!Owner || !Owner->GetRootComponent() || !ForSpecies || !ForSpecies->StaticMesh) return nullptr;

    for (UHierarchicalInstancedStaticMeshComponent* Existing : GeneratedInstanceComponents)
    {
        if (Existing && Existing->GetStaticMesh() == ForSpecies->StaticMesh)
        {
            Existing->SetCullDistances(InstanceStartCullDistance, InstanceEndCullDistance);
            return Existing;
        }
    }

    const FName ComponentName = MakeUniqueObjectName(
        Owner, UHierarchicalInstancedStaticMeshComponent::StaticClass(),
        FName(*FString::Printf(TEXT("Flora_%s"), *ForSpecies->GetName())));

    UHierarchicalInstancedStaticMeshComponent* Instances =
        NewObject<UHierarchicalInstancedStaticMeshComponent>(Owner, ComponentName);
    if (!Instances) return nullptr;

    Instances->SetStaticMesh(ForSpecies->StaticMesh);
    Instances->SetMobility(Owner->GetRootComponent()->GetMobility());
    Instances->SetupAttachment(Owner->GetRootComponent());
    Instances->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Instances->SetGenerateOverlapEvents(false);
    Instances->SetCullDistances(InstanceStartCullDistance, InstanceEndCullDistance);
    Owner->AddInstanceComponent(Instances);
    Instances->RegisterComponent();
    GeneratedInstanceComponents.Add(Instances);
    return Instances;
}

UFloraSpeciesAsset* UFloraScatterComponent::ChooseSpecies(FRandomStream& Random) const
{
    float TotalWeight = 0.0f;
    for (const FFloraSpeciesMixEntry& Entry : SpeciesMix)
    {
        if (Entry.Species && Entry.Species->StaticMesh && Entry.Weight > 0.0f)
        {
            TotalWeight += Entry.Weight;
        }
    }

    if (TotalWeight <= KINDA_SMALL_NUMBER) return Species;

    float Pick = Random.FRand() * TotalWeight;
    for (const FFloraSpeciesMixEntry& Entry : SpeciesMix)
    {
        if (!Entry.Species || !Entry.Species->StaticMesh || Entry.Weight <= 0.0f) continue;
        Pick -= Entry.Weight;
        if (Pick <= 0.0f) return Entry.Species;
    }
    return Species;
}

bool UFloraScatterComponent::EvaluateSurfaceRules(
    const FHitResult& Hit, float& OutDensityMultiplier, float& OutMaximumSlope) const
{
    OutDensityMultiplier = 1.0f;
    OutMaximumSlope = 89.9f;

    const AActor* HitActor = Hit.GetActor();
    if (HitActor)
    {
        const UFloraSurfaceComponent* SurfaceComponent = HitActor->FindComponentByClass<UFloraSurfaceComponent>();
        if (SurfaceComponent)
        {
            if (SurfaceComponent->bForceNoGrowth) return false;
            if (SurfaceComponent->SurfaceProfile)
            {
                const UFloraSurfaceProfile* Profile = SurfaceComponent->SurfaceProfile;
                if (!Profile->bAllowGrowth) return false;
                OutDensityMultiplier = FMath::Max(0.0f, Profile->DensityMultiplier);
                if (Profile->bOverrideMaximumSlope)
                    OutMaximumSlope = FMath::Clamp(Profile->MaximumSlopeDegrees, 0.0f, 89.9f);
                return OutDensityMultiplier > 0.0f;
            }
        }
    }

    UPhysicalMaterial* HitPhysicalMaterial = Hit.PhysMaterial.Get();
    UMaterialInterface* HitMaterial = Hit.GetComponent()
        ? Hit.GetComponent()->GetMaterial(Hit.GetElementIndex()) : nullptr;

    for (const UFloraSurfaceProfile* Profile : SurfaceProfiles)
    {
        if (!Profile) continue;
        bool bPhysicalMaterialMatches = false;
        for (const TObjectPtr<UPhysicalMaterial>& Candidate : Profile->PhysicalMaterials)
        {
            if (Candidate == HitPhysicalMaterial && HitPhysicalMaterial)
            {
                bPhysicalMaterialMatches = true;
                break;
            }
        }

        bool bMaterialMatches = false;
        for (const TObjectPtr<UMaterialInterface>& Candidate : Profile->Materials)
        {
            if (Candidate == HitMaterial && HitMaterial)
            {
                bMaterialMatches = true;
                break;
            }
        }

        if (bPhysicalMaterialMatches || bMaterialMatches)
        {
            if (!Profile->bAllowGrowth) return false;
            OutDensityMultiplier = FMath::Max(0.0f, Profile->DensityMultiplier);
            if (Profile->bOverrideMaximumSlope)
                OutMaximumSlope = FMath::Clamp(Profile->MaximumSlopeDegrees, 0.0f, 89.9f);
            return OutDensityMultiplier > 0.0f;
        }
    }

    return bAllowUnclassifiedSurfaces;
}

bool UFloraScatterComponent::IsPointExcluded(
    const FVector& Point, UWorld* World, UPrimitiveComponent* Surface,
    const TArray<AFloraExclusionVolume*>& ExclusionVolumes,
    const FCollisionQueryParams& QueryParams) const
{
    for (const AFloraExclusionVolume* Volume : ExclusionVolumes)
    {
        if (Volume && Volume->ContainsPoint(Point)) return true;
    }

    if (ObstacleClearanceRadius > 0.0f && World)
    {
        FCollisionQueryParams ObstacleParams(QueryParams);
        if (Surface) ObstacleParams.AddIgnoredComponent(Surface);

        const FVector ProbeCenter = Point + FVector::UpVector * (ObstacleClearanceRadius + 2.0f);
        if (World->OverlapAnyTestByChannel(
            ProbeCenter,
            FQuat::Identity,
            ECC_WorldStatic,
            FCollisionShape::MakeSphere(ObstacleClearanceRadius),
            ObstacleParams))
        {
            return true;
        }
    }
    return false;
}

int32 UFloraScatterComponent::GenerateDistribution()
{
    ClearDistribution();

    UWorld* World = GetWorld();
    UPrimitiveComponent* Surface = ResolveTargetSurface();
    if (!World || !Surface)
    {
        UE_LOG(LogTemp, Warning, TEXT("FloraEngine: world and target surface are required."));
        return 0;
    }

    TArray<UFloraSpeciesAsset*> AvailableSpecies;
    float WeightedDensity = 0.0f;
    float TotalWeight = 0.0f;

    if (SpeciesMix.Num() > 0)
    {
        for (const FFloraSpeciesMixEntry& Entry : SpeciesMix)
        {
            if (!Entry.Species || !Entry.Species->StaticMesh || Entry.Weight <= 0.0f) continue;
            AvailableSpecies.Add(Entry.Species);
            WeightedDensity += Entry.Species->DensityPer100SquareMeters * Entry.Weight;
            TotalWeight += Entry.Weight;
        }
    }
    if (AvailableSpecies.Num() == 0)
    {
        if (!Species || !Species->StaticMesh)
        {
            UE_LOG(LogTemp, Warning, TEXT("FloraEngine: assign a species or at least one valid species mix entry."));
            return 0;
        }
        AvailableSpecies.Add(Species);
        WeightedDensity = Species->DensityPer100SquareMeters;
        TotalWeight = 1.0f;
    }

    const float BaseDensity = FMath::Max(0.01f, WeightedDensity / FMath::Max(TotalWeight, KINDA_SMALL_NUMBER));
    const float GlobalDensity = FMath::Clamp(DensityMultiplier, 0.0f, 10.0f);
    if (GlobalDensity <= 0.0f) return 0;

    float MaximumProfileDensityMultiplier = 1.0f;
    if (const AActor* SurfaceOwner = Surface->GetOwner())
    {
        if (const UFloraSurfaceComponent* SurfaceComponent = SurfaceOwner->FindComponentByClass<UFloraSurfaceComponent>())
        {
            if (SurfaceComponent->SurfaceProfile && SurfaceComponent->SurfaceProfile->bAllowGrowth)
            {
                MaximumProfileDensityMultiplier = FMath::Max(MaximumProfileDensityMultiplier,
                    FMath::Clamp(SurfaceComponent->SurfaceProfile->DensityMultiplier, 0.0f, 10.0f));
            }
        }
    }
    for (const UFloraSurfaceProfile* Profile : SurfaceProfiles)
    {
        if (Profile && Profile->bAllowGrowth)
            MaximumProfileDensityMultiplier = FMath::Max(MaximumProfileDensityMultiplier,
                FMath::Clamp(Profile->DensityMultiplier, 0.0f, 10.0f));
    }

    const FBoxSphereBounds Bounds = Surface->Bounds;
    const FVector Origin = Bounds.Origin;
    const FVector Extent = Bounds.BoxExtent;

    // Unreal uses centimetres: 100 square metres = 1,000,000 square centimetres.
    const float SamplingDensity = BaseDensity * GlobalDensity * MaximumProfileDensityMultiplier;
    const float CellSize = FMath::Sqrt(1000000.0f / FMath::Max(0.01f, SamplingDensity));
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
    QueryParams.bReturnPhysicalMaterial = true;
    TArray<AFloraExclusionVolume*> ExclusionVolumes;
    if (bUseExclusionVolumes)
    {
        for (TActorIterator<AFloraExclusionVolume> It(World); It; ++It)
        {
            ExclusionVolumes.Add(*It);
        }
    }

    TArray<AFloraTransitionVolume*> TransitionVolumes;
    if (bUseTransitionVolumes)
    {
        for (TActorIterator<AFloraTransitionVolume> It(World); It; ++It)
        {
            TransitionVolumes.Add(*It);
        }
    }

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

            float SurfaceDensityMultiplier = 1.0f;
            float ProfileMaximumSlope = 89.9f;
            if (!EvaluateSurfaceRules(Hit, SurfaceDensityMultiplier, ProfileMaximumSlope)) continue;

            if (bUseTransitionVolumes)
            {
                for (const AFloraTransitionVolume* Volume : TransitionVolumes)
                {
                    if (Volume) SurfaceDensityMultiplier *= Volume->GetDensityMultiplierAtPoint(Hit.ImpactPoint);
                }
            }

            const float DensityAcceptance = FMath::Clamp(
                SurfaceDensityMultiplier / MaximumProfileDensityMultiplier, 0.0f, 1.0f);
            if (Random.FRand() > DensityAcceptance) continue;

            if (bUseWorldHeightFilter &&
                (Hit.ImpactPoint.Z < FMath::Min(MinimumWorldHeight, MaximumWorldHeight) ||
                 Hit.ImpactPoint.Z > FMath::Max(MinimumWorldHeight, MaximumWorldHeight)))
                continue;

            if (IsPointExcluded(Hit.ImpactPoint, World, Surface, ExclusionVolumes, QueryParams)) continue;

            UFloraSpeciesAsset* SelectedSpecies = ChooseSpecies(Random);
            if (!SelectedSpecies || !SelectedSpecies->StaticMesh) continue;

            const FVector Normal = Hit.ImpactNormal.GetSafeNormal();
            const float MaximumSlope = FMath::Min(
                FMath::Clamp(SelectedSpecies->MaximumSlopeDegrees, 0.0f, 89.9f),
                ProfileMaximumSlope);
            const float MinimumUpDot = FMath::Cos(FMath::DegreesToRadians(MaximumSlope));
            if (FVector::DotProduct(Normal, FVector::UpVector) < MinimumUpDot) continue;

            UHierarchicalInstancedStaticMeshComponent* Instances = GetOrCreateInstanceComponent(SelectedSpecies);
            if (!Instances) continue;

            FQuat Rotation = SelectedSpecies->bAlignToSurfaceNormal
                ? FQuat::FindBetweenNormals(FVector::UpVector, Normal) : FQuat::Identity;
            if (SelectedSpecies->bRandomYaw)
            {
                Rotation = FQuat(Normal, FMath::DegreesToRadians(Random.FRandRange(0.0f, 360.0f))) * Rotation;
            }

            const float MinScale = FMath::Min(SelectedSpecies->MinimumScale, SelectedSpecies->MaximumScale);
            const float MaxScale = FMath::Max(SelectedSpecies->MinimumScale, SelectedSpecies->MaximumScale);
            const float Scale = Random.FRandRange(MinScale, MaxScale);
            const FVector Location = Hit.ImpactPoint + Normal * SelectedSpecies->SurfaceOffset;
            Instances->AddInstance(FTransform(Rotation, Location, FVector(Scale)), true);
            ++Added;
        }
    }

    UE_LOG(LogTemp, Log, TEXT("FloraEngine: generated %d instances from %d samples across %d species."),
        Added, Attempts, AvailableSpecies.Num());
    return Added;
}

void UFloraScatterComponent::ClearDistribution()
{
    for (UHierarchicalInstancedStaticMeshComponent* Instances : GeneratedInstanceComponents)
    {
        if (Instances) Instances->ClearInstances();
    }
}

int32 UFloraScatterComponent::GetGeneratedInstanceCount() const
{
    int32 Total = 0;
    for (const UHierarchicalInstancedStaticMeshComponent* Instances : GeneratedInstanceComponents)
    {
        if (Instances) Total += Instances->GetInstanceCount();
    }
    return Total;
}
