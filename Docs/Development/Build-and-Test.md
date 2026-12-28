# Build and test

## Required environment
- Unreal Engine 5.8
- A C++ toolchain supported by the installed UE 5.8 build (the project owner currently uses Visual Studio 2026/MSVC).

## Install into a test project
1. Clone this repository.
2. Copy the repository folder to `YourProject/Plugins/FloraEngine`.
3. Regenerate project files.
4. Open the project and build the Editor target in Development configuration.
5. Enable the plugin if it is not enabled automatically.

## Runtime smoke test
1. Create a Static Mesh Actor whose mesh blocks the Visibility trace channel.
2. Create a Flora Species data asset and assign a foliage Static Mesh.
3. Add a Flora Scatter Component to an actor with a valid root component.
4. Assign the species and target surface.
5. Call Generate Distribution.
6. Verify that generated instances sit on the target surface, follow surface normals when enabled, and respect the slope limit.
7. Call Clear Distribution and verify the HISM instance count returns to zero.
8. Repeat generation with the same seed and verify deterministic placement.

## Current verification status

The repository contains source and configuration scaffolding only. A successful UnrealBuildTool compile and in-editor smoke test have not yet been performed. Do not treat source publication as proof of compilation.
