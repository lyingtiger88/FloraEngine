#include "Data/FloraSpeciesAsset.h"

FPrimaryAssetId UFloraSpeciesAsset::GetPrimaryAssetId() const
{
    return FPrimaryAssetId(TEXT("FloraSpecies"), GetFName());
}