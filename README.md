# FloraEngine

**Procedural Vegetation System for Unreal Engine 5.8**

FloraEngine is a modular C++ vegetation system for Unreal Engine. Its goal is a complete workflow for vegetation species, distribution, asset packages, simulation, LOD management and ecosystem authoring.

## Engine compatibility
- Unreal Engine 5.8
- C++
- Runtime plugin module

## Implemented foundation
- Runtime and Editor plugin modules.
- Initial FloraEngine workspace tab in the Unreal Editor Window menu.
- Reusable vegetation species data asset.
- Deterministic surface distribution component.
- Jittered grid sampling with density and sample cap.
- Surface-normal alignment, slope filtering, random yaw and scale.
- Hierarchical Instanced Static Mesh output.

## Planned module map

| Domain | Responsibility |
|---|---|
| Data | Species, distribution profiles and shared settings |
| Handlers | Lifecycle, persistence, dirty-state and version management |
| Operators | Distribution, cleanup, export, material and authoring operations |
| Packages | Asset package definitions, validation and loading |
| Package Manager | Package discovery, installation and updates |
| UI | Editor panels, menus and authoring workflows |
| Simulation | Wind and turbulence |
| LOD Manager | Vegetation representation and distance-based quality |
| Package Creator | Species, variants and package validation |

## Installation
1. Copy FloraEngine into the project's Plugins directory.
2. Regenerate project files if needed.
3. Build the project with Unreal Engine 5.8.
4. Enable FloraEngine in the Plugins window.

## First use
1. Create a Flora Species Asset data asset.
2. Assign a Static Mesh and configure density, scale and slope.
3. Add Flora Scatter Component to an Actor.
4. Set the target surface and species asset.
5. Call Generate Distribution from Blueprint or C++.

The first adapter uses visibility-channel traces. The target surface must block Visibility.

## Development status
Early development. The plugin has not yet been compiled against the local Unreal Engine 5.8 toolchain. Distribution, asset packaging, editor authoring, simulation and LOD modules will be implemented incrementally.

## Licensing
FloraEngine source code is maintained independently. Third-party assets and reference materials are not included unless their licenses explicitly permit redistribution.


## Reference-aligned internal structure

The repository mirrors the reference plugin's functional boundaries using Unreal-native Runtime and Editor modules. The tree includes dedicated locations for data, handlers, operators, packages, package management, UI, simulation, LOD, package creation, configuration, source resources and plugin Content assets.

See:
- [Reference structure and resource parity](Docs/Architecture/Reference-Structure.md)
- [Module mapping](Docs/Architecture/Module-Mapping.md)
- [Structure inventory](Docs/Development/Structure-Inventory.md)

Folder scaffolding is not feature completion. The inventory explicitly distinguishes structural coverage from implemented and tested functionality. Third-party source and asset payloads are excluded unless redistribution rights are confirmed.
