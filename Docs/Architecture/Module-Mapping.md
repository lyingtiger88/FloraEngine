# FloraEngine module mapping

This document records the source package's visible feature boundaries and the corresponding independent Unreal implementation areas. It is an architecture and behavior map, not a port of third-party source code.

## Reference package inventory

The supplied archive is organized around these areas:

- `core/data`: distribution modes, system/settings data, callbacks, support data and generated vertex-group data.
- `core/handlers`: animation, load/save, dirty-state, proxy and version-control lifecycle tasks.
- `core/operators`: distribution, cleanup, export, settings, material, copy and vertex-related actions.
- `core/packages`: package classes, initialization, package operations and package reading.
- `core/package_manager`: package metadata, package operations and management UI.
- `core/ui`: system, material, menu, context, display and support panels.
- `plugins/lod_manager.py`: LOD management feature boundary.
- `simulation`: simulation data, callbacks, turbulence operations and simulation UI.
- `package_creator`: species and variant data, export, validation and authoring UI.
- Root integration: preferences, settings, tools, upgrade flow and add-on registration.

## Unreal implementation map

| Reference area | FloraEngine domain | Unreal-facing responsibility | Status |
|---|---|---|---|
| core/data | Runtime/Data | Species assets, distribution profiles, system settings and shared data types | Foundation started |
| core/operators/distribution.py | Runtime/Distribution | Surface sampling, placement rules, distribution generation | First adapter started |
| core/operators/cleanup.py | Runtime/Distribution | Remove/rebuild generated instances and generated-data cleanup | Basic clear operation |
| core/operators/material.py | Runtime/Materials | Material assignment and vegetation material parameters | Planned |
| core/operators/export.py | Runtime/Export | Export generated vegetation and authoring data | Planned |
| core/handlers | Runtime/Handlers | Lifecycle, persistence, dirty-state and version migration | Planned |
| core/packages | Runtime/Packages | Package schema, reader, validation and asset resolution | Planned |
| core/package_manager | Editor/PackageManager | Discover, install, update and remove asset packages | Planned |
| core/ui | Editor/UI | Details customization, panels, menus and authoring workflow | Planned |
| plugins/lod_manager.py | Runtime/LOD | Distance-based representation and LOD policy | Planned |
| simulation | Runtime/Simulation | Wind, turbulence and simulation controls | Planned |
| package_creator | Editor/PackageCreator | Species/variant authoring, validation and package export | Planned |
| preferences/settings/tools | Editor/Settings | Plugin preferences, project settings and shared utilities | Planned |
| upgrade | Editor/Upgrade | Version checks, migrations and upgrade services | Planned |

## Initial runtime contract

The first runtime implementation establishes three contracts:

1. Species data is a reusable Primary Data Asset, separate from a specific distribution operation.
2. Distribution is invoked through a component and can be called from Blueprint or C++.
3. Generated vegetation is represented with Hierarchical Instanced Static Mesh components.

The first adapter uses deterministic jittered-grid samples, visibility-channel traces, slope filtering, optional surface-normal alignment, random yaw and scale variation. This is a foundation for the full distribution domain, not a claim of feature parity.

## Porting rules

- Preserve the reference feature boundaries and user-visible behavior where technically applicable.
- Translate Blender-specific host integration into Unreal-native APIs without carrying Blender runtime dependencies.
- Keep data, operators, handlers, package management, simulation and UI as separate domains.
- Record unavoidable behavior differences and engine-specific substitutions.
- Do not include third-party source files, icons, package assets or other restricted material in this repository without redistribution permission.
