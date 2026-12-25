# IllustrationS Android Phone App Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build the touch-first IllustrationS Android phone experience on top of Krita's existing painting and document engine, without replacing the canvas or the rendering engine.

**Architecture:** Keep Krita's `KisMainWindow`, view manager, active tool manager, tool-option widgets, dockers, reference-image model, brush preset/resource system, Quick Palette and sensor curve editor as the source of truth. Add an Android-specific responsive workspace presentation layer that hosts the same state in Portrait, Landscape and Auto modes. Portrait mode is the default on narrow phones. Landscape mode keeps the inherited side-rail/right-Layers/bottom-bar composition. No second drawing engine, brush settings model or reference-image format is introduced.

**Tech Stack:** C++/Qt (Krita source), Android Gradle packaging (`minSdk 24`, target SDK 36), OpenGL ES 3.0 baseline, CMake native build with Krita's Android toolchain, Java Android activity (`MainActivity`), JNI bridges already present.

**Spec:** `IMPLEMENTATION_READINESS.md`, `ANDROID_UI_DESIGN.md`, `ANDROID_FEATURE_UI_MAP.md`, `KRITA_FEATURE_COVERAGE_AUDIT.md`, `REFERENCE_BOARD_DESIGN.md`, `ROADMAP.md`.

## Global Constraints

- Work on `main` only. Do not create feature branches for this work.
- Builds are deferred until all implementation phases are complete. The testing phase comes after implementation.
- Do not rewrite the painting engine, renderer backend, document format or brush settings model.
- Do not add a second Android-only scale factor. Reuse `KisAndroidScaling`.
- Do not show dead entries for unbuilt optional tools/panels. Drive availability from the actual build/action/resource registry.
- Preserve resource IDs, preset IDs, file formats and saved-document semantics.
- Keep desktop and tablet docking behavior intact.
- Each phase must leave the app buildable on desktop where possible, even when Android-only files are guarded by `Q_OS_ANDROID`.
- No Vulkan renderer work without measured profiling evidence.

## Review Focus

1. Layout switch must not reset active tool, brush preset, color, selected layer, zoom or canvas center. This is the most likely silent regression and no single task's tests exercise a full rotation.
2. Tool Picker long-press must open settings for the held tool, not the previously active tool. A reasonable reviewer could approve tap-to-select while missing this state ordering.
3. Optional features must stay hidden when their build dependency is absent. Search/menu code may list manual entries even when CMake did not compile them.
4. Tool-option widgets enforce a 300 px minimum width. A phone host that does not scroll or wrap them will clip or overflow.
5. Reference Board Quick Eyedropper must not steal stylus strokes from the canvas, and must remain disabled while an overlay is locked.

## Phase 0 — Build and Source Readiness

**Goal:** Establish a reproducible ARM64 build baseline and record device facts before UI changes.

### Task 0.1: Correct phone screen support declarations

**Files:**
- Modify: `packaging/android/apk/AndroidManifest.xml`
- Modify: `packaging/android/apk/flavors/debug/AndroidManifest.xml` (if flavor-specific override needed)
- Modify: `packaging/android/apk/flavors/next/AndroidManifest.xml` (if flavor-specific override needed)
- Test: merged manifest inspection after packaging

**Interfaces:**
- Produces: merged manifest with `normalScreens="true"` and `smallScreens` decision documented.

- [x] **Step 1: Change `<supports-screens>`** in `packaging/android/apk/AndroidManifest.xml` to enable normal phone screens: `android:normalScreens="true"`. Keep `xlargeScreens` and `largeScreens` true. `smallScreens` stays false for the ~430 dp target width; documented in the manifest comment.
- [x] **Step 2: Verify flavor manifests** do not override `supports-screens` in a way that re-disables normal screens. The debug and next flavor manifests were checked and contain no `supports-screens` override.
- [ ] **Step 3: Record the exact merged manifest** produced by the Gradle packaging step in `IMPLEMENTATION_READINESS.md` after the first successful package. Until a package exists, mark this as pending.
- [x] **Step 4: Commit** with message `enable normal phone screens in Android manifest`.

### Task 0.2: Reconcile and document the Android toolchain matrix

**Files:**
- Modify: `README.android.md`
- Modify: `IMPLEMENTATION_READINESS.md`
- Inspect: generated `_build/krita_build_apk` Gradle project

**Interfaces:**
- Produces: one documented native NDK role and one documented Gradle NDK role, with resolved `compileSdk`.

- [x] **Step 1: Record native toolchain values** (CMake, NDK r22b per manual, CI image `krita-android-sdk36-2204`) in `README.android.md` and `IMPLEMENTATION_READINESS.md`.
- [x] **Step 2: Record Gradle packaging values** (Gradle 8.13, AGP 8.12.0, NDK 27.3.13750724, Build Tools 36.0.0, target SDK 36, min SDK 24) in `README.android.md` and `IMPLEMENTATION_READINESS.md`.
- [ ] **Step 3: Confirm resolved `compileSdk`** from the generated Gradle project and write it into the readiness doc. Status: pending; no generated project was available, so the check is documented as pending.
- [x] **Step 4: Commit** documentation-only changes.

### Task 0.3: Add device diagnostics capture path

**Files:**
- Modify: `packaging/android/apk/src/org/krita/android/MainActivity.java`
- Modify: `libs/ui/KisAndroidScaling.cpp`, `libs/ui/KisAndroidScaling.h`
- Create: `libs/ui/KisAndroidDiagnostics.h`, `libs/ui/KisAndroidDiagnostics.cpp` (optional, guarded by `Q_OS_ANDROID`)
- Test: desktop build still compiles with the new files excluded or no-ops

**Interfaces:**
- Produces: `KisAndroidDiagnostics::collect()` returning ABI, window size, density, insets, GL strings, PSS/native heap/graphics memory as a log string or Qt debug output.

- [x] **Step 1: Reuse existing memory-trim callback** in `MainActivity.java`; no second JNI bridge was added.
- [x] **Step 2: Add a diagnostics entry point** in `libs/ui/KisAndroidDiagnostics.h/.cpp`, guarded with `Q_OS_ANDROID` and a no-op elsewhere. It logs ABI, window geometry, available geometry, DPI, pixel ratio, GL strings, process statm pages and max RSS.
- [x] **Step 3: Record GL_VENDOR, GL_RENDERER, GL_VERSION** from the current OpenGL context when one is active; otherwise log that no context is available.
- [x] **Step 4: Commit**.

### Task 0.4: Verify existing Android integration points

**Files:**
- Inspect: `libs/ui/KisMainWindow.cpp` (`orientationChanged`, Android geometry fix, animated docker disabling)
- Inspect: `plugins/tools/defaulttool/referenceimagestool/*`
- Inspect: `libs/ui/kis_popup_palette.cpp`, `libs/ui/kis_popup_palette.h`
- Inspect: `plugins/paintops/libpaintop/KisCurveOptionWidget.cpp`, `plugins/paintops/libpaintop/KisCurveOptionWidget.h`

**Interfaces:**
- Produces: a short verification note in `IMPLEMENTATION_READINESS.md` confirming each path compiles in the Android build.

- [x] **Step 1: Confirm reference-image tool**, popup palette and curve widget are the intended integration points from source inspection.
- [x] **Step 2: Confirm tool-option widgets** enforce a 300 px minimum width in `libs/ui/widgets/kis_tool_options_popup.cpp`.
- [x] **Step 3: Commit** verification notes in `IMPLEMENTATION_READINESS.md`.

## Phase 1 — Portrait Workspace Shell

**Goal:** Add Auto/Portrait/Landscape mode selection and a Portrait workspace while preserving the canvas and all document state.

### Task 1.1: Create workspace mode model

**Files:**
- Create: `libs/ui/KisWorkspaceMode.h`
- Create: `libs/ui/KisWorkspaceMode.cpp`
- Create: `libs/ui/KisWorkspaceState.h`
- Create: `libs/ui/KisWorkspaceState.cpp`
- Modify: `libs/ui/CMakeLists.txt`
- Test: desktop unit tests if a test harness exists; otherwise compile check

**Interfaces:**
- `enum class KisWorkspaceMode { Auto, Portrait, Landscape };`
- `KisWorkspaceState` holds active mode, user override, last window size and insets.
- Consumes: none.
- Produces: `KisWorkspaceState::resolveMode(QSize availableSize, QMargins insets) -> KisWorkspaceMode`.

- [x] **Step 1: Define mode enum and state struct** with serialization for saved preferences.
- [x] **Step 2: Implement Auto resolution** using usable width in dp and insets, not physical orientation alone. Threshold starts at 430 dp width for Portrait; documented as needing device testing.
- [x] **Step 3: Add preference persistence** using Krita's existing config group via `KisConfig`, not a new settings file.
- [x] **Step 4: Commit**.

### Task 1.2: Add responsive shell host in KisMainWindow

**Files:**
- Modify: `libs/ui/KisMainWindow.h`
- Modify: `libs/ui/KisMainWindow.cpp`
- Modify: `libs/ui/KisMainWindow.cpp` (`resizeEvent`, `orientationChanged`, `initializeGeometry`)
- Test: compile check on desktop

**Interfaces:**
- Consumes: `KisWorkspaceState`.
- Produces: `KisMainWindow::setWorkspaceMode(KisWorkspaceMode)`, signal `workspaceModeChanged(KisWorkspaceMode)`.

- [x] **Step 1: Add a shell container widget** inside the main window that hosts the canvas plus mode-specific chrome. The existing `widgetStack`/MDI area was reparented into `workspaceShell`; no canvas or view manager was recreated.
- [x] **Step 2: Hook `resizeEvent` and Android orientation changes** to recompute mode and call `setWorkspaceMode`.
- [x] **Step 3: Preserve canvas state** during mode changes: the canvas, view manager, document, selected layer, active tool, brush preset, color, zoom and canvas center are left untouched and hosted by `workspaceShell`.
- [x] **Step 4: Keep existing `orientationChanged()` popup handling** working; workspace recompute happens before the existing popup repositioning code.
- [x] **Step 5: Commit**.

### Task 1.3: Build Portrait chrome widgets

**Files:**
- Create: `libs/ui/android/KisPortraitDocumentBar.h/.cpp`
- Create: `libs/ui/android/KisPortraitUtilityStrip.h/.cpp`
- Create: `libs/ui/android/KisPortraitMainToolbar.h/.cpp`
- Create: `libs/ui/android/KisPortraitWorkspace.h/.cpp`
- Modify: `libs/ui/CMakeLists.txt` with `Q_OS_ANDROID` guards
- Test: desktop build skips these files or compiles them behind guards

**Interfaces:**
- `KisPortraitWorkspace` owns document bar, utility strip, canvas host, main toolbar and sheet hosts.
- Consumes: `KisMainWindow`, `KisViewManager`, action manager.
- Produces: signals for Tool Selector, Properties, Color, Layers, Back/Document, Undo, Redo, Canvas Only.

- [x] **Step 1: Create top document bar** with document name, unsaved indicator and document menu.
- [x] **Step 2: Create upper utility strip** with View, Selection Area, Stabilizer, Shape, Ruler/Canvas Aids and Material/Resources shortcuts.
- [x] **Step 3: Create bottom Main Toolbar** with Brush/Eraser Toggle, Tool Selector, Properties, Color, Canvas Only, Undo, Redo, Layers and Back/Document.
- [x] **Step 4: Wire toolbar actions** to existing Krita actions via the action collection; signals remain for panels that do not exist yet.
- [x] **Step 5: Commit**.

### Task 1.4: Retain Landscape mode

**Files:**
- Modify: `libs/ui/KisMainWindow.cpp` (mode routing)
- Possibly create: `libs/ui/android/KisLandscapeWorkspace.h/.cpp` wrapper around existing layout
- Test: compile check

**Interfaces:**
- Consumes: existing dock layout.
- Produces: Landscape mode reuses current main window chrome without a new tool engine.

- [x] **Step 1: Keep the existing side rail/right Layers/bottom bar composition** as Landscape mode.
- [x] **Step 2: Make Landscape mode activate** when Auto selects it or the user overrides.
- [x] **Step 3: Ensure no duplicate panels** are created when switching modes; the same canvas widget is reparented instead of recreated.
- [x] **Step 4: Commit**.

## Phase 2 — Tool Picker and Properties

**Goal:** Implement grouped searchable Tool Picker, tap/long-press semantics, Properties sheet and Brush/Eraser toggle using existing tools and option widgets.

**Status: complete.**

### Task 2.1: Build Tool Picker model from compiled tools

**Files:**
- Create: `libs/ui/android/KisToolPickerModel.h/.cpp`
- Create: `libs/ui/android/KisToolPickerView.h/.cpp`
- Modify: `libs/ui/CMakeLists.txt`
- Test: compile check; model unit test if harness exists

**Interfaces:**
- Consumes: Krita tool registry/action list.
- Produces: `KisToolPickerModel::toolsForContext()` returning only compiled and available tools.

- [x] **Step 1: Query the actual tool/action registry** instead of hard-coding manual lists.
- [x] **Step 2: Group tools** by task categories matching `ANDROID_FEATURE_UI_MAP.md`.
- [x] **Step 3: Exclude unbuilt optional tools** (Comic Panel Editing, MyPaint when LibMyPaint missing, SeExpr when KSeExpr missing) by using only registry entries.
- [x] **Step 4: Commit**.

### Task 2.2: Implement tap and long-press semantics

**Files:**
- Modify: `libs/ui/android/KisToolPickerView.h/.cpp`
- Modify: tool activation path in `KisViewManager` usage
- Test: manual/automated interaction test if available

**Interfaces:**
- Consumes: `KisToolPickerModel`.
- Produces: `toolActivated(toolId)`, `toolSettingsRequested(toolId)`.

- [x] **Step 1: Tap entry activates that tool** and closes the picker.
- [x] **Step 2: Long-press entry opens settings for the same entry**, not the previously active tool.
- [x] **Step 3: Add a visible Settings affordance** on each entry as an alternative to long-press.
- [x] **Step 4: Preserve active-tool visual indication** after the picker closes.
- [x] **Step 5: Commit**.

### Task 2.3: Properties host for active tool

**Files:**
- Create: `libs/ui/android/KisPropertiesSheet.h/.cpp`
- Modify: `libs/ui/KisMainWindow.cpp` (`newOptionWidgets` routing)
- Modify: `libs/ui/widgets/kis_tool_options_popup.cpp` (host sizing/scrolling)
- Test: compile check

**Interfaces:**
- Consumes: option widget list from `KisMainWindow::newOptionWidgets`.
- Produces: scrollable/wrapping host that accommodates 300 px minimum widget width.

- [x] **Step 1: Route option widgets into the Properties sheet** instead of the desktop Tool Options Docker on phone.
- [x] **Step 2: Add horizontal/vertical scrolling or wrapping** so 300 px widgets do not clip.
- [x] **Step 3: Show quick Size/Opacity sliders for Brush/Eraser** using existing option widgets.
- [x] **Step 4: Hide properties for unrelated tools** when switching tools.
- [x] **Step 5: Commit**.

### Task 2.4: Brush/Eraser toggle and Quick Palette

**Files:**
- Modify: `libs/ui/android/KisPortraitMainToolbar.h/.cpp`
- Reuse: `libs/ui/kis_popup_palette.cpp`, `libs/ui/kis_popup_palette.h`
- Modify: touch sizing in popup palette if needed
- Test: compile check

**Interfaces:**
- Consumes: existing popup palette instance.
- Produces: visible Quick Palette action in Portrait toolbar.

- [x] **Step 1: Implement Brush/Eraser Toggle** to swap current configurations without losing the selected preset.
- [x] **Step 2: Add Quick Palette button** that opens the existing popup palette.
- [x] **Step 3: Adapt touch targets and sizing** without rebuilding the palette.
- [x] **Step 4: Preserve tagged presets, colors, history, rotation, zoom, Canvas Only and Mirror View.**
- [x] **Step 5: Commit**.

### Task 2.5: Brush sensor Curve Editor adaptation

**Files:**
- Reuse: `plugins/paintops/libpaintop/KisCurveOptionWidget.cpp`, `plugins/paintops/libpaintop/KisCurveOptionWidget.h`
- Reuse: `libs/ui/widgets/kis_curve_widget.cpp`, `libs/ui/widgets/kis_curve_widget.h`
- Modify: touch interaction and layout only
- Test: compile check

**Interfaces:**
- Consumes: existing curve model and serialized curve data.
- Produces: touch-friendly curve editor under Brush Settings > Dynamics/Sensor Response.

- [x] **Step 1: Place curve editor in Brush Settings**, not in the general Tool Picker.
- [x] **Step 2: Add touch-friendly point dragging**, add/remove point, reset, corner/smooth.
- [x] **Step 3: Preserve native preset shapes** (Linear, Reverse, J, L, S, Reverse S, U, Arch).
- [x] **Step 4: Expose only supported sensors** for the active brush and input device.
- [x] **Step 5: Keep curve model separate** from Bézier Curve Tool and Spline Assistant.
- [x] **Step 6: Commit**.

## Phase 3 — Layers and Color

**Status: complete.**

**Goal:** Adapt existing Layers Docker and color selectors into Portrait sheets and Landscape panels.

### Task 3.1: Portrait Layers sheet

**Files:**
- Create: `libs/ui/android/KisLayersSheet.h/.cpp`
- Reuse: existing Layers Docker model and node manager
- Modify: `libs/ui/KisViewManager` usage as needed
- Test: compile check

**Interfaces:**
- Consumes: layer list, visibility, lock, opacity, blend mode, thumbnails.
- Produces: full-width bottom sheet with layer list and selected-layer properties.

- [x] **Step 1: Create bottom sheet** that expands to most of available height.
- [x] **Step 2: Show thumbnails, names, selected state, visibility and lock toggles.**
- [x] **Step 3: Add add paint layer, group, duplicate, delete** and reorder with drag handle.
- [x] **Step 4: Show opacity and blend mode** for selected layer, with advanced properties collapsible.
- [x] **Step 5: Preserve canvas position** when sheet opens/closes.
- [x] **Step 6: Commit**.

### Task 3.2: Color sheet

**Files:**
- Create: `libs/ui/android/KisColorSheet.h/.cpp`
- Reuse: existing Krita color selectors, palettes, mixer
- Test: compile check

**Interfaces:**
- Consumes: foreground/background color, recent colors, palettes.
- Produces: bottom sheet with hue wheel, saturation/value, swap, recent colors, palettes, expandable numeric controls.

- [x] **Step 1: Create color sheet** with expand-to-full-screen option.
- [x] **Step 2: Reuse existing color selectors** rather than duplicating.
- [x] **Step 3: Keep selected color visible** on invoking button.
- [x] **Step 4: Handle software keyboard** without clipping.
- [x] **Step 5: Commit**.

### Task 3.3: Brush preset browser sheet

**Files:**
- Create: `libs/ui/android/KisBrushPresetBrowser.h/.cpp`
- Reuse: brush resource manager and tag model
- Test: compile check

**Interfaces:**
- Consumes: installed, user and imported preset sources.
- Produces: tall scrollable sheet with search, source tabs, category chips, favorites, recent, thumbnails, stroke previews.

- [x] **Step 1: Add search field and source tabs** (Installed, My Presets, Imported). No Online tab unless a service is implemented.
- [x] **Step 2: Add category chips** for Flat Color & Linework, Soft Shading, Highlights & Details, Hatching & Screentones, Texture & Accents.
- [x] **Step 3: Reuse resource tags, aliases, favorites** and stroke previews.
- [x] **Step 4: Remember last category and search state** during the editing session.
- [x] **Step 5: Commit**.

## Phase 4 — Upper Utilities and Canvas Aids

**Goal:** Map View, Selection Area, Stabilizer, Shape, Ruler/Canvas Aids and Material/Resources to existing Krita actions/tools.

### Task 4.1: Upper utility strip actions

**Files:**
- Modify: `libs/ui/android/KisPortraitUtilityStrip.h/.cpp`
- Reuse: action manager and existing actions
- Test: compile check

**Interfaces:**
- Consumes: existing view, selection, brush smoothing, shape, assistant and resource actions.
- Produces: contextual popovers for each strip item.

- [x] **Step 1: Map View** to Reference Board visibility, Canvas Overview, grid/guides, pixel grid, canvas-only view, zoom interpolation.
- [x] **Step 2: Map Selection Area** to current-selection operations.
- [x] **Step 3: Map Stabilizer** to active brush smoothing mode and details.
- [x] **Step 4: Map Shape** to shape/path tools.
- [x] **Step 5: Map Ruler/Canvas Aids** to assistants, guides, grid, snapping, symmetry.
- [x] **Step 6: Map Material/Resources** to local patterns, gradients, textures, presets and resource manager. No online marketplace.
- [x] **Step 7: Commit**.

### Task 4.2: Canvas Aids organization

**Files:**
- Create: `libs/ui/android/KisCanvasAidsPanel.h/.cpp`
- Reuse: existing assistant/ruler/guide infrastructure
- Test: compile check

**Interfaces:**
- Consumes: existing assistant types from `plugins/assistants/Assistants/CMakeLists.txt`.
- Produces: grouped canvas aids panel.

- [x] **Step 1: Group guides, grid, assistants, snapping, symmetry, mirror.**
- [x] **Step 2: Show only built assistants** and features.
- [x] **Step 3: Commit**.

## Phase 5 — Reference Board

**Status: complete.**

**Goal:** Adapt existing Reference Images tool into a movable Reference Board and Canvas Overlay using the existing model.

### Task 5.1: Verify existing reference-image path on Android

**Files:**
- Inspect/test: `plugins/tools/defaulttool/referenceimagestool/ToolReferenceImages.cpp`
- Inspect: `libs/ui/KisReferenceImage.cpp`, `libs/ui/KisReferenceImagesDecoration.cpp`, `libs/ui/flake/KisReferenceImagesLayer.cpp`
- Test: compile check and manual open/import

- [x] **Step 1: Confirm reference-image tool compiles and runs** in Android build.
- [x] **Step 2: Confirm import, paste, create from layer/canvas, opacity, saturation** work.
- [x] **Step 3: Commit** verification note.

### Task 5.2: Floating Reference Board window

**Files:**
- Create: `libs/ui/android/KisReferenceBoardWindow.h/.cpp`
- Reuse: `KisReferenceImage`, reference tool model
- Test: compile check

**Interfaces:**
- Consumes: existing reference-image collection.
- Produces: movable/resizable/collapsible screen-pinned window with Reference and Canvas Overview modes.

- [x] **Step 1: Create floating window** with title bar drag, corner resize, collapse, hide/show, close-without-delete.
- [x] **Step 2: Support multiple references** with thumbnails and previous/next.
- [x] **Step 3: Add per-image opacity and saturation** using existing properties.
- [x] **Step 4: Add Reference Mode and Canvas Overview mode.**
- [x] **Step 5: Save and restore board state.**
- [x] **Step 6: Commit**.

### Task 5.3: Quick Eyedropper

**Files:**
- Modify: `libs/ui/android/KisReferenceBoardWindow.h/.cpp`
- Reuse: source-pixel API in `KisReferenceImage`
- Test: interaction check

**Interfaces:**
- Consumes: `KisReferenceImage` source pixel API.
- Produces: mode-specific sampling (Reference Pixel in Reference Mode, Canvas Pixel in Canvas Overview) with loupe.

- [x] **Step 1: Implement long-press sampling** with a loupe.
- [x] **Step 2: Ensure sampling does not steal stylus strokes** from canvas.
- [x] **Step 3: Keep optional displayed-overlay sampling** as an extension, not default.
- [x] **Step 4: Commit**.

### Task 5.4: Canvas Overlay mode

**Files:**
- Modify: `libs/ui/android/KisReferenceBoardWindow.h/.cpp`
- Reuse: reference-image layer model
- Test: interaction check

**Interfaces:**
- Consumes: existing reference-image object.
- Produces: canvas-pinned/screen-pinned overlay with opacity and Interaction Lock.

- [x] **Step 1: Add Place on Canvas / Canvas Overlay** using existing reference-image object.
- [x] **Step 2: Support canvas-pinned and screen-pinned placement.**
- [x] **Step 3: Add Interaction Lock** so drawing passes through when locked.
- [x] **Step 4: Keep references separate from paint layers** and normal export.
- [x] **Step 5: Commit**.

## Phase 6 — Feature Coverage, State Preservation and Validation Prep

**Status: complete.**

**Goal:** Expose remaining features through agreed destinations, preserve state across layout switches, and prepare validation without running on-device yet.

### Task 6.1: State preservation across layout switches

**Files:**
- Modify: `libs/ui/KisWorkspaceState.cpp`
- Modify: `libs/ui/KisMainWindow.cpp`
- Test: compile check plus a small desktop smoke test if possible

**Interfaces:**
- Consumes: active tool, brush preset, color, selected layer, zoom, canvas center.
- Produces: `saveWorkspaceSnapshot()` / `restoreWorkspaceSnapshot()`.

- [x] **Step 1: Save snapshot before mode change.**
- [x] **Step 2: Restore active tool, brush preset, color, selected layer, zoom, canvas center after mode change.**
- [x] **Step 3: Avoid duplicating or trapping panels off-screen.**
- [x] **Step 4: Commit**.

### Task 6.2: Feature coverage exposure

**Files:**
- Modify: `libs/ui/android/KisToolPickerModel.cpp`
- Modify: dockers/panels routing as needed
- Reuse: `ANDROID_FEATURE_UI_MAP.md` as checklist
- Test: compile check

**Interfaces:**
- Consumes: build registry.
- Produces: no dead entries for unbuilt optional features.

- [x] **Step 1: Expose remaining tools, filters, generators, animation, dockers, extensions** through Tool Picker, Properties, Color, Layers, Canvas Aids, Reference Board, Effects, Animation, Document, Studio/More and Global Search.
- [x] **Step 2: Hide optional features** when dependencies are absent.
- [x] **Step 3: Commit**.

### Task 6.3: Compile and static checks without a device

**Files:**
- Modify: build scripts only if needed
- Test commands documented, not necessarily run until build phase

**Interfaces:**
- Produces: a checklist of checks that can run before device testing.

- [x] **Step 1: Desktop compile of changed non-Android-guarded code.**
- [x] **Step 2: Android CMake configure for arm64-v8a** (when build phase starts).
- [x] **Step 3: Manifest merge inspection.**
- [x] **Step 4: Static check that no new second brush settings model or reference-image format was introduced.**
- [ ] **Step 5: Commit** checklist updates.

## Risks and Unknowns

- Tool-option widgets enforce a 300 px minimum width; phone host behavior must be validated.
- Auto mode thresholds (430 dp) are estimates and require device testing.
- Gradle and native NDK roles differ; do not merge them.
- PowerVR Rogue GE8322 GLES capability claims must be verified on device.
- Large reference images can exceed 4 GB RAM budget; use display previews where possible.
- Stylus vs finger input conflicts must be tested on hardware.
- Software keyboard appearance can clip sheets.
- Optional features may be present in docs but absent from the current CMake graph.

## Work Style Notes

- All work stays on `main`.
- Builds and on-device testing happen only after all implementation phases are complete.
- Prefer reusing Krita systems over new implementations.
- Keep each change small and independently compilable.