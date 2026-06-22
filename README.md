# Blazer

A PBRT v4-aligned physically based ray tracer, built while studying [*Physically Based Rendering* (4th ed.)](https://pbr-book.org/4ed/contents).

## Status

- [x] Project scaffold and core utilities (math, spectrum, sampling, TaggedPointer)
- [ ] CMake build and unit tests
- [ ] Camera, shapes, BVH, materials, path tracing
- [ ] Scene parser and official pbrt-v4-scenes integration
- [ ] GPU path (CUDA + OptiX, Ch15)

## Reference

- Book: https://pbr-book.org/4ed
- Reference implementation: `reference/pbrt-v4` (git submodule, read-only)
- Test scenes: `scenes/official` (git submodule)

## Build (Windows)

```powershell
# One-time: install vcpkg dependencies
.\scripts\setup-dev.ps1

# Build
.\scripts\build.ps1 -Config Debug
```

Requires Visual Studio 2022+ with C++ and CMake tools.

## License

Learning project. PBRT reference code is Apache-2.0 (see `reference/pbrt-v4`).
