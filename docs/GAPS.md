# IllustrationS Android Gaps

- Reference Board screen-pinned versus canvas-pinned toggle is not a runtime choice yet (Place on Canvas only adds the image to the reference layer). File: libs/ui/android/KisReferenceBoardWindow.cpp
- Touch is still converted from mouse events, so stylus pass-through to the canvas is not guaranteed. File: libs/ui/android/KisReferenceBoardWindow.cpp
- Canvas Overview refreshes only when the board updates, not during painting. File: libs/ui/android/KisReferenceBoardWindow.cpp
- Color sheet does not wire color history refresh per color addition and does not load a default palette. File: libs/ui/android/KisColorSheet.cpp
- Brush preset browser removed source tabs because source origin is not exposed through the chooser. File: libs/ui/android/KisBrushPresetBrowser.cpp
- Layers sheet visibility/lock toggles act on the active layer only, not per row. File: libs/ui/android/KisLayersSheet.cpp
- Utility strip still emits no dead signals, but several items expose only actions that exist in the build. File: libs/ui/android/KisPortraitUtilityStrip.cpp
- No build or device test has been run for any Android change. File: docs/IMPLEMENTATION_READINESS.md
## Build and static checks (Phase 6.3)

- Desktop compile of non-Android-guarded changes: cmake --build build --target kritaui
- Android CMake configure for arm64-v8a: cmake -S . -B build-android -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK/build/cmake/android.toolchain.cmake -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-24
- Merged manifest inspection: check AndroidManifest.xml for permissions and activity config
- Static check: grep for second brush settings model or reference-image format; none should exist

- Workspace snapshot restore does not fully restore tool, preset, zoom and canvas centre. File: libs/ui/KisWorkspaceState.cpp
- The More panel filters actions by name substring, which can include or miss entries. File: libs/ui/android/KisMorePanel.cpp
- Branding assets are SVG source only; PNG mipmap sizes and splash drawable are not generated. File: packaging/android/apk/assets/branding/
- No icon or layout has been seen on a device yet. File: docs/BRANDING.md

- First-run and empty-state screens are not wired into the app flow yet. File: libs/ui/android/KisPortraitWorkspace.cpp
- Splash drawable and theme are not added yet. File: packaging/android/apk/res/
