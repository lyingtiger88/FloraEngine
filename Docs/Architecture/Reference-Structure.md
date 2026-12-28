# Reference structure and resource parity

FloraEngine retains the feature boundaries of the supplied Graswald Pro reference while using Unreal-native module and asset conventions. This is a structural/behavioral mapping, not a literal source or asset copy.

| Reference area | FloraEngine location |
|---|---|
| core/data | Runtime/Public and Private/Data, Core |
| core/handlers | Runtime/Handlers |
| core/operators | Runtime/Operators plus Distribution and Materials |
| core/packages | Runtime/Packages |
| core/package_manager | Runtime/PackageManager and Editor/PackageManager |
| core/ui | Editor/UI |
| plugins/lod_manager.py | Runtime/LOD |
| simulation | Runtime/Simulation |
| package_creator | Editor/PackageCreator |
| preferences/settings/tools | Editor/Settings and Runtime/Core |
| resources and package payloads | Content/FloraEngine, Resources and Config |

## Resource tree
- Content/FloraEngine/Species: species data assets and presets.
- Content/FloraEngine/Meshes: plugin-owned helper and preview meshes.
- Content/FloraEngine/Materials: master materials, instances and functions.
- Content/FloraEngine/Textures: masks, atlases and lookup textures.
- Content/FloraEngine/Effects: optional effects.
- Content/FloraEngine/Icons: original UI icons and thumbnails.
- Content/FloraEngine/Presets: biome, distribution, wind and LOD presets.
- Content/FloraEngine/Editor: editor-only resources.
- Resources: text schemas, templates and non-UObject resources.
- Config: plugin defaults.

## Completeness policy
Every reference feature area must have an implementation location, owner module, resource policy and verification entry. A directory existing does not mean its feature is implemented. Feature parity is tracked separately.

Third-party source, icons, meshes, textures, presets and package payloads are not copied without explicit redistribution rights. Equivalent resources must be authored independently or sourced under compatible licenses.