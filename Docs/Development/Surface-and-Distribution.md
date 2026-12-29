# Surface and distribution setup

This guide describes the first runtime workflow for surface-aware vegetation placement.

## 1. Create surface profiles

In the Content Browser, create a **Flora Surface Profile** data asset for each material class that needs a rule.

Suggested starter profiles:

| Profile | Category | Allow Growth | Density Multiplier |
|---|---|---:|---:|
| Soil | Soil | Yes | 1.0 |
| Grass | Grass | Yes | 1.0 |
| Sand | Sand | Yes | 0.65 |
| Rock | Rock | No | 0.0 |
| Asphalt | Asphalt | No | 0.0 |
| Concrete | Concrete | No | 0.0 |
| Brick | Brick | No | 0.0 |
| Metal | Metal | No | 0.0 |

Add the relevant Physical Material assets and/or Material Interfaces to each profile. Category is descriptive metadata; matching is performed against the assigned assets, not by guessing a material's name or appearance.

## 2. Apply a profile

There are two supported workflows:

- **Per actor:** add a Flora Surface Component to the actor and assign its Surface Profile. Enable Force No Growth to block growth regardless of profile.
- **Per scatter component:** add profiles to the Surface Profiles array on Flora Scatter Component. This is useful when the target mesh uses Physical Materials or Material Interfaces to identify multiple surface types.

An actor-level Flora Surface Component takes precedence over material-based matching for that actor.

## 3. Choose the unknown-surface policy

Allow Unclassified Surfaces defaults to true to preserve the original scatter behavior. For strict production scenes, turn it off and explicitly configure every surface that should support growth.

## 4. Add exclusion volumes

Place a Flora Exclusion Volume in the level and scale its brush around roads, building foundations, paths or other areas where no vegetation should appear. Disable the volume to temporarily bypass it without deleting it.

## 5. Configure distribution

- Density Multiplier scales the scatter component's base density.
- Species Mix accepts multiple species and relative weights. For example, weights 60, 25 and 15 produce approximate selection proportions of 60%, 25% and 15%.
- Obstacle Clearance Radius performs an additional WorldStatic collision overlap around each candidate point. It is disabled at zero.
- World Height Filter optionally restricts accepted hit points to a world-space Z interval.
- Maximum Sample Count limits generation work.
- Instance Start Cull Distance and Instance End Cull Distance configure HISM instance culling in world units. Leave both at zero to keep engine culling disabled.

## 6. Generate

The target surface must block the Visibility trace channel. Call Generate Distribution from the component's Blueprint-callable function. Clear Distribution removes the generated instances but keeps the generated HISM components available for the next generation pass.

## Known constraints

- Surface matching is explicit and deterministic. There is no computer-vision or automatic semantic material recognition.
- Obstacle clearance currently checks WorldStatic collision only.
- The distribution sampler uses the target component's world-space XY bounds. Complex rotated meshes, vertical faces and overhangs may need a simpler target surface or exclusion volume.
- A surface profile with a density multiplier above 1 should be included in Surface Profiles so the sampler can allocate enough candidate points for it.
- Transition-volume fading currently uses the brush component's axis-aligned world bounds, so rotated volumes may have an approximate fade boundary.
- HISM instance cull distances are exposed; a custom multi-tier LOD policy and editor painting/preview tools are not included in this implementation pass.
