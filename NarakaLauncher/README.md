# NarakaLauncher

A starter SKSE plugin project for Skyrim Special Edition 1.5.97. The intended feature is a Naraka-inspired melee launcher triggered by a modifier + mouse-button input, with OAR/custom HKX animation support planned.

> **Prototype status:** this repository is an architectural starter, not a finished combat mod. The current code registers an input sink and detects the configured prototype input. It does not yet launch enemies or trigger an animation.

## Target environment

- Skyrim SE runtime: `1.5.97`
- SKSE: matching SE 1.5.97 build
- C++: C++23
- Build integration: CommonLibSSE-NG via CMake
- Animation distribution: OAR conditions + custom HKX files (planned)

## Input binding

The initial code currently detects **Shift + Right Mouse Button** (RMB), based on the correction made during the design discussion. A later configuration message said Shift + Left Mouse Button (LMB); confirm the intended binding before release. See [`docs/INPUT.md`](docs/INPUT.md).

## Repository layout

```text
include/Input/InputHandler.h   Input event sink declaration
src/Input/InputHandler.cpp     Modifier + mouse input detection
src/main.cpp                   SKSE plugin entry point
config/NarakaLauncher.ini      Initial tuning/configuration template
docs/INPUT.md                  Input behavior and implementation notes
```

## Build

1. Install Visual Studio 2022 with the **Desktop development with C++** workload.
2. Install/configure CommonLibSSE-NG and make its CMake package discoverable.
3. Configure and build with CMake, for example:

   ```powershell
   cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
   cmake --build build --config Release
   ```

4. Copy the resulting `NarakaLauncher.dll` to:

   ```text
   Data/SKSE/Plugins/NarakaLauncher.dll
   ```

5. Keep the matching SKSE runtime and CommonLibSSE-NG build environment aligned with Skyrim SE 1.5.97.

Exact CommonLibSSE-NG setup can vary by toolchain; consult its official repository for the current installation instructions.

## Roadmap

- [x] SKSE plugin entry point
- [x] Register input event sink
- [x] Detect Shift + RMB prototype input
- [ ] Read key bindings from INI
- [ ] Track left/right Shift independently
- [ ] Dispatch launcher request on a safe game-thread context
- [ ] Target selection / hit detection
- [ ] Trigger OAR animation using a custom animation event
- [ ] Apply damage and Havok launch response

## License

MIT. See [`LICENSE`](LICENSE).
