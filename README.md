# Precision Save 2.2091 (experimental)

Reduced core port of kxtbit's [HighPrecisionEditor](https://github.com/kxtbit/HighPrecisionEditor), MIT. Not an official release or full feature port. Android only, Geode 6.1.0, Geometry Dash 2.2091. Does not require GMD API. Uses a separate mod ID to avoid impersonating upstream; do not enable both precision mods together.

## Build
Use Geode SDK v6.1.0, CLI 4.0.2, CMake 3.28+, Ninja, Android NDK r29. For known 2.2091 bindings, use geode-sdk/bindings commit 942c5c24e4993ac16f82ab28ade8a010b289f2d3. Build setup based on AapeachEdit BUILD.md and scripts/build-platform.py. Set GEODE_SDK and GEODE_BINDINGS_REPO_PATH to their respective local checkout directories and ANDROID_NDK_HOME to the NDK directory. With those set, run (POSIX shell):

```sh
geode sdk install-binaries --platform android64 --version 6.1.0
cmake -S . -B build -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-23 -DANDROID_STL=c++_shared \
  -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_SCAN_FOR_MODULES=OFF \
  -DFMT_MODULE=OFF -DGEODE_DONT_INSTALL_MODS=ON \
  -DGEODE_DISABLE_PRECOMPILED_HEADERS=OFF
cmake --build build --parallel
```

Geode 6.1.0 SDK compatibility: AapeachEdit's verified build uses a small `FileError` header patch. If your SDK is unpatched and the compiler complains about `constexpr FileError`, apply the included four-constructor-only patch before building (skip if already fixed):

```sh
PATCH="$PWD/geode-6.1.0-fileerror.patch"
git -C "$GEODE_SDK" apply --check "$PATCH" && git -C "$GEODE_SDK" apply "$PATCH"
```

This is a build-time header workaround, not a game or mod feature. The upstream patch is at https://github.com/asd6974511-dotcom/AapeachEdit/blob/main/patches/geode-6.1.0-fileerror.patch. No SDK patch is applied automatically. Expected package: `build/local.precision_save_2091.geode`. On Windows use PowerShell env syntax or the Geode CLI with the Android target.

## Test on a copy of the level
1. Disable other mods that override object serialization; keep AapeachEdit for JS moves.
2. Move a Damage Square's X by one ULP, print its exact value, save and reload, then print it again. Repeat for copy/paste (check relative layout since paste can offset the entire selection).
3. Export the level and inspect keys 2 and 3 before/after. Repeat with only this mod disabled as control.
4. Play the original 240 TPS macro to confirm the level is still possible; measure FW separately.

Position is enabled by default; rotation and scale are opt-in. Only existing fields in GameObject::getSaveString are rewritten. This preserves float32 text precision but does not increase the in-memory coordinate resolution or collision resolution. Y uses the upstream -90 coordinate convention; load arithmetic may still round. Other serialization paths, fields omitted by the game, specialized triggers and editor UI are not covered. The 2.2091 hook signature, scale and inherited rotation/position fields, and Geode 6.1.0 setting API were checked against the specified bindings and headers; actual Geode compilation, device testing, copy/paste and save/reload are not yet verified. Host-only test: `c++ -std=c++20 tests/serialization_test.cpp -o /tmp/precision-test && /tmp/precision-test`.
