# FloraEngine

**Procedural Vegetation System for Unreal Engine 5.8**

FloraEngine is a modular C++ vegetation system for Unreal Engine. It focuses on practical vegetation authoring: species assets, deterministic distribution, surface eligibility, exclusion zones, species mixing and scalable instanced output.

## Engine compatibility
- Unreal Engine 5.8
- C++
- Runtime and Editor plugin modules

## Implemented runtime features
- Reusable vegetation species data assets.
- Deterministic jittered-grid distribution with a configurable sample cap.
- HISM output, surface-normal alignment, slope filtering, random yaw and scale.
- Surface classification using an actor component, Physical Material or Material Interface.
- Reusable surface profiles with growth permission, density multiplier and optional slope override.
- Explicit no-growth override for roads, roofs and other hard surfaces.
- Exclusion volumes, soft density-transition volumes and optional static-geometry clearance checks.
- Optional world-height filtering.
- Weighted mixing of multiple vegetation species while retaining the original single-species workflow.

## Installation
1. Clone or download this repository into your Unreal project's `Plugins/FloraEngine` directory.
2. Regenerate project files if required.
3. Build the project with Unreal Engine 5.8.
4. Enable FloraEngine in the Plugins window.

## First use
1. Create a Flora Species Asset and assign its Static Mesh, density, scale and slope settings.
2. Add a Flora Scatter Component to an actor and assign the target surface.
3. Call `Generate Distribution` from Blueprint or C++.
4. Ensure the target surface blocks the Visibility trace channel.

## Surface classification
Create a Flora Surface Profile data asset for each surface rule you need, for example Asphalt, Concrete, Rock or Soil. Add the relevant Physical Materials and/or Material Interfaces to the profile, then add the profile to the scatter component's Surface Profiles list. Set `Allow Growth` off for hard surfaces.

Alternatively, add a Flora Surface Component directly to a surface actor and assign its profile. Enable `Force No Growth` for an unconditional exclusion. A component-level profile takes precedence over material matching.

For backward compatibility, unclassified surfaces are allowed by default. Disable `Allow Unclassified Surfaces` when you want an explicit allow-list workflow.

## Exclusion and density controls
- Place a Flora Exclusion Volume around paths, foundations or other no-growth areas.
- Set Obstacle Clearance Radius above zero to reject points close to blocking WorldStatic geometry. Keep it at zero when no obstacle clearance is needed.
- Use Density Multiplier on the scatter component for a global density adjustment and on surface profiles for per-surface density.
- Use Species Mix entries to assign several species with relative weights. If the array is empty, the original Species property is used.
- Enable World Height Filter only when a world-space Z range is required.

## Current limitations
- Surface recognition is rule-based, not AI material recognition. A surface must have a Flora Surface Component or match a configured profile through its Physical Material or Material Interface.
- Obstacle clearance currently queries WorldStatic collision.
- Distribution samples the target component's world-space XY bounds and uses Visibility traces; unusual rotated or overhanging geometry may need a dedicated target surface or exclusion volume.
- Transition-zone painting, lighting-based species filters and a dedicated editor painting tool are not implemented yet.
- HISM provides instancing benefits and configurable instance cull distances; a more advanced distance-based LOD policy and automated performance tests remain future work.

## Development status
Early development. The new runtime code has been committed but has not yet been compiled or smoke-tested against the local Unreal Engine 5.8 installation. Treat the first local build as the integration test before production use.

## Licensing
FloraEngine source code is maintained independently. Third-party assets and reference materials are not included unless their licenses explicitly permit redistribution.

## Reference-aligned structure
The repository mirrors the reference plugin's functional boundaries using Unreal-native Runtime and Editor modules. Folder scaffolding is not feature completion.

See:
- [Reference structure and resource parity](Docs/Architecture/Reference-Structure.md)
- [Module mapping](Docs/Architecture/Module-Mapping.md)
- [Structure inventory](Docs/Development/Structure-Inventory.md)
- [Surface and distribution setup](Docs/Development/Surface-and-Distribution.md)
