#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FloraSurfaceComponent.generated.h"

class UFloraSurfaceProfile;

/** Add to an Actor to explicitly classify its surface for FloraEngine. */
UCLASS(ClassGroup = (Flora), BlueprintType, Blueprintable, meta = (BlueprintSpawnableComponent))
class FLORAENGINERUNTIME_API UFloraSurfaceComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flora|Surface")
    TObjectPtr<UFloraSurfaceProfile> SurfaceProfile = nullptr;

    /** Hard override useful for roads, roofs and intentionally barren surfaces. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flora|Surface")
    bool bForceNoGrowth = false;
};
