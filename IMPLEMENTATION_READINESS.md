# IllustrationS Android Implementation Readiness

**Status: pre-implementation plan — no application code changes are part of this document.**

This document is the handoff from research/design into implementation. It records the decisions that should be treated as the starting contract, the existing Krita systems to reuse, the known Android constraints, the implementation order, and the acceptance checks. It is intended to prevent the first coding pass from becoming an improvised collection of toolbar changes.

## 1. Project objective

Build a phone-friendly IllustrationS experience on top of the existing Krita painting application and document engine. The goal is not to recreate Krita's desktop shell at a smaller scale, and not to replace the painting engine.

The first phone target is the user's device:

- CPU: Unisoc Tiger T7100, ARMv8-A.
- Android ABI target: arm64-v8a (confirm the installed userspace ABI on-device).
- RAM: 4 GB.
- GPU: PowerVR Rogue GE8322.
- Reported graphics API: OpenGL ES 3.2.
- Display: 720 × 1650 pixels, 6.71 inches, reported 268 dpi.

At 268 effective dpi, the display is approximately 430 × 985 dp. This is an estimate only; implementation must use Android/Qt runtime window dimensions, density and insets.

## 2. Decisions considered settled

### A. Two responsive workspaces

**Portrait (upright phone) is the primary narrow-phone layout:**
- Compact top document bar.
- Compact upper utility strip.
- Canvas as the dominant center area.
- Bottom Main Toolbar with distinct Tool Selector, Properties, Color, Brush/Eraser Toggle, Canvas Only, Undo, Redo, Layers and Back/Document actions.
- Contextual sheets for Layers, Color, Brush Settings and other tool properties.
- No permanent left or right sidebar.

**Landscape retains the original reference composition:**
- Left vertical tool rail.
- Wide central canvas.
- Right-side Layers panel (docked only when sufficient width exists; otherwise an overlay).
- Bottom quick-action bar.
- Floating color, brush and Reference Board surfaces.

**Auto / Portrait / Landscape** is a user-selectable workspace preference. Auto uses actual available window size and insets, not only device rotation. A narrow upright window uses Portrait mode. A sufficiently wide landscape window uses Landscape mode. Tablet/desktop continues to support Krita's existing dock/workspace behavior.

Full layout specification: [ANDROID_UI_DESIGN.md](ANDROID_UI_DESIGN.md).

### B. Main Toolbar is not the Tool Picker

The Portrait Main Toolbar follows ibisPaint's documented separation of controls:

| Control | Exact responsibility |
|---|---|
| Brush/Eraser Toggle | Swap current Brush and Eraser configurations without losing the selected preset. |
| Tool Selector | Tap to open the general Krita Tool Picker; its icon reflects the active tool. |
| Properties | Quick controls for the active tool. For Brush/Eraser, expose Size and Opacity quick sliders and a route to full settings. |
| Color | Color selector, recent colors and palettes. |
| Canvas Only | Distraction-reduced canvas view with a visible way back. |
| Undo / Redo | Existing document undo/redo actions. |
| Layers | Portrait Layers sheet. |
| Back / Document | Document navigation and a deliberate save/discard close flow. |

The **upper utility strip** is separate: View, Selection Area, Stabilizer, Shape, Ruler/Canvas Aids and Material/Resources.

Do not merge these controls into a single generic tool strip.

### C. Tool Picker interaction

- Tap Tool Selector to open the general Tool Picker.
- Tap a tool entry to activate it and close the picker.
- Press and hold a tool entry to open **that exact tool's** settings.
- Provide a visible Settings affordance as an alternative to long-press.
- Brush presets belong inside Brush Properties / Brush Settings, not in the general Tool Picker.
- Long-press settings must not accidentally select the held tool or open settings for the previously active tool.
- The tool picker must display only tools/actions available in the current build and current layer context.

### D. Tool Properties and Stabilizer

Properties shows quick controls for the current tool. It should reuse Krita's existing tool-option widgets/settings rather than introduce duplicate parameters.

For the Freehand Brush, the current source provides these native smoothing modes:
- No Smoothing.
- Basic Smoothing.
- Weighted Smoothing.
- Stabilizer.
- Pixel Perfect.

It also has weighted distances at max/min speed, keep-aspect-ratio behavior, tail aggressiveness, smooth pressure, scalable distance, stabilizer sample count, delay radius, finish-line behavior, sensor stabilization and assistant snapping/magnetism options.

Do not label Krita's options with ibisPaint's distinct Real Time / After names as if they were the same algorithm. Any new after-stroke smoothing mode would be a separate IllustrationS feature and needs its own design and performance validation.

### E. Reference Board and Canvas Overlay

Reuse the existing Krita Reference Images model. Do not invent a second reference-image object/storage format.

Two separate experiences:
1. **Floating Reference Board:** a screen-pinned movable/resizable window for Reference Mode and Canvas Overview. It can be hidden/collapsed without deleting references.
2. **Canvas Overlay Reference:** a reference-image object placed over the artwork for tracing/comparison, with opacity and interaction lock. Document-pinned and screen-pinned behavior must be treated as separate positioning modes.

Per-reference opacity and saturation already exist in the inherited reference-image tool. The floating window, Canvas Overview viewport, Quick Eyedropper loupe and overlay interaction lock are planned additions.

Quick sampling must be explicit:
- Reference Mode: Reference Pixel samples the source reference image.
- Canvas Overview: Canvas Pixel maps the point to the document and samples the composited canvas.
- Displayed Overlay Pixel may be offered as an optional IllustrationS extension.
The ibisPaint help describes sampling a canvas color from its Reference Window but does not fully document all coordinate semantics in both modes; validate interaction behavior instead of assuming undocumented behavior.

Full specification: [REFERENCE_BOARD_DESIGN.md](REFERENCE_BOARD_DESIGN.md).

## 3. Feature coverage and availability contract

Use [ANDROID_FEATURE_UI_MAP.md](ANDROID_FEATURE_UI_MAP.md) as the coverage checklist and [KRITA_FEATURE_COVERAGE_AUDIT.md](KRITA_FEATURE_COVERAGE_AUDIT.md) as the second-pass preservation audit. Together they map:
- Painting, vector, selection, transform, fill, text, crop, assistant, reference-image and utility tools.
- Brush engines and their settings.
- Stabilization and pen sensors.
- Rulers, guides, grids, assistants, Bézier curves, spline guides and symmetry.
- Layer types, masks, blend modes and non-destructive effects.
- Color selectors, palettes, channels, profiles and histograms.
- Generators, patterns, filters and image operations.
- Animation tools and panels.
- Dockers and optional extensions.

The main workspace should not show all these features at once. They should be organized into Tool Picker, Properties, Color, Layers, Canvas Aids, Reference Board, Effects, Animation, Document, Studio/More and Global Search.

**Availability rules:**
- The current checkout's CMake build graph is authoritative for what is compiled.
- Optional features must be hidden when their dependency/build option is absent.
- The current tool CMake list does not include every tool described by every version of the online manual. For example, Comic Panel Editing appears in the manual/icon assets but does not have a corresponding plugin in the current top-level tools CMake list.
- MyPaint is conditional on LibMyPaint being found; SeExpr is conditional on KSeExpr being found.
- Small Color Selector and LUT Docker are explicitly excluded from Android in the current docker CMake list.
- Search/menus must not display dead entries merely because an icon or manual page exists.

If a feature has no direct Krita equivalent, label it as a planned IllustrationS extension. Examples include ibisPaint's Smart Shape recognition and a searchable online material marketplace. Native Krita shape tools, Bézier paths, assistants and local resource browsers are not identical replacements.

## 4. Existing source architecture to reuse

### Main window and workspace

- `libs/ui/KisMainWindow.cpp` owns the application main window and creates QDockWidgets through docker factories.
- `KisMainWindow::createDockWidget()` creates, places, shows/hides and restores dock widgets using saved window-state settings.
- Android-specific main-window code currently fixes the main window to the available screen geometry and listens for orientation changes. The app also disables animated docker movement on Android because those animations have been slow and have caused crashes in some circumstances.
- `KisMainWindow::orientationChanged()` already repositions top-level popup windows when the device rotates. A new responsive workspace must preserve tool/panel state without fighting this popup handling.
- Preserve the existing canvas/view and desktop docking system. Add an Android-specific workspace/presentation layer that changes how controls are hosted; do not replace the canvas.

### Android activity and interface scaling

- `packaging/android/apk/src/org/krita/android/MainActivity.java` already enters full-screen mode in `onStart()`, routes Android back-key handling, handles open-file intents, forwards touchpad generic-motion events to Qt, and forwards `onTrimMemory()` / `onLowMemory()` to native code.
- The memory-pressure callback path is already present. Do not add a second Java callback or duplicate JNI bridge; verify the current native receiver and trim behavior during device testing.
- `packaging/android/apk/src/org/krita/android/ScalingDialog.java` already offers a 5%-step interface-scale slider and a remember/show-on-startup option.
- `libs/ui/KisAndroidScaling.cpp/.h` persists Android scale preferences and changes Qt's platform-screen density adjustment; `KisMainWindow.cpp` listens for scale changes and refreshes the window.
- Reuse this scale mechanism. Do not add a separate IllustrationS scale factor that fights Qt's existing density adjustment. The phone layout must still be measured using the scaled runtime window dimensions and Android system insets.
- The current MainActivity hides system chrome for full-screen drawing. Keep portrait bottom controls above the gesture/navigation area and test immersive-mode transitions so the controls remain reachable.

### Active tool and tool properties

- `libs/ui/KisViewManager.h` exposes the active view's canvas resource provider, tool manager, action manager, input manager, selection manager, node manager, filter manager and image manager.
- `KisMainWindow::newOptionWidgets()` receives the option widgets created by the active tool and forwards them to the existing Tool Options Docker / paint-op box.
- `libs/ui/widgets/kis_tool_options_popup.cpp` currently sets a minimum width of 300 px on each active tool-option widget. This is a concrete phone-layout constraint: a responsive phone host must accommodate these widgets with scrolling/wrapping or a dedicated compact presentation. Do not create duplicate controls that write to a second settings model.
- Existing actions are registered through the application action manager/XMLGUI. Prefer reusing those actions for Undo/Redo, view toggles, assistant visibility, reference visibility, snapping, save/export and other commands.

### Reference images

Existing implementation:
- `plugins/tools/defaulttool/referenceimagestool/ToolReferenceImages.cpp`
- `plugins/tools/defaulttool/referenceimagestool/ToolReferenceImagesWidget.cpp`
- `plugins/tools/defaulttool/referenceimagestool/WdgToolOptions.ui`
- `libs/ui/KisReferenceImage.cpp/.h`
- `libs/ui/KisReferenceImagesDecoration.cpp`
- `libs/ui/flake/KisReferenceImagesLayer.cpp/.h`

Already present: import from file, paste, create from current layer/visible canvas, multiple references, reference collections, transforms, per-image opacity, saturation, keep-aspect-ratio, embedded-versus-linked storage and a source-pixel API.

Planned on top: floating screen-pinned Reference Board, Canvas Overview viewport, explicit sampling modes/loupe, screen-pinned overlay support and input pass-through lock.

### Brush, sensor curves and Pop-up Palette

- The existing Pop-up Palette is implemented in `libs/ui/kis_popup_palette.cpp/.h`. It already includes tagged preset access, color selection/history, rotation, zoom, fit/100%, Canvas Only and mirror features. Add a visible phone action rather than depending on desktop right-click.
- The existing sensor curve editor is `plugins/paintops/libpaintop/KisCurveOptionWidget.cpp/.h` and `libs/ui/widgets/kis_curve_widget.cpp/.h`.
- Dynamic sensor registry and IDs are in `plugins/paintops/libpaintop/KisDynamicSensorFactoryRegistry.cpp` and `KisDynamicSensorIds.h`. Preserve sensor-specific curves and preset shapes. Keep three concepts distinct: Bézier Curve Tool (vector path), Spline Assistant (stroke guide), and Sensor Response Curve (input-to-brush mapping).
- Reuse the existing brush-resource manager and tag model for Quick Palette and Resource Library.

### Brush and assistants

- Freehand Brush smoothing: `plugins/tools/basictools/kis_tool_brush.cc/.h`.
- Assistant types/build list: `plugins/assistants/Assistants/CMakeLists.txt`.
- Top-level tools build list: `plugins/tools/CMakeLists.txt`.
- Brush engines build list: `plugins/paintops/CMakeLists.txt`.
- Filters and generators: `plugins/filters/CMakeLists.txt`, `plugins/generators/CMakeLists.txt`.
- Dockers: `plugins/dockers/CMakeLists.txt`.
- Extensions: `plugins/extensions/CMakeLists.txt`.

## 5. Android-specific prerequisites and risks

These are prerequisites to resolve before the first device build, not reasons to rewrite the painting engine.

1. **Phone availability:** the base checked-in manifest explicitly sets `normalScreens=false` and `smallScreens=false`, while enabling large/xlarge screens. The activity is resizable and has unspecified orientation, but those attributes do not override the supports-screens restriction. The checked-in debug and next flavor manifests do not currently override the screen-support declaration. Enable and test normal phone screens in the final merged manifest; confirm the final APK manifest, not just the source XML.
2. **Build toolchain:** the repository currently separates native and Gradle packaging pins. Native CMake/dependency setup follows the Krita Android toolchain (the manual documents NDK r22b; CI base-image configuration references that native environment). The Gradle wrapper is 8.13, Android Gradle Plugin is 8.12.0, and the generated Gradle packaging project pins NDK 27.3.13750724, Build Tools 36.0.0, target SDK 36 and min SDK 24. CI image is `krita-android-sdk36-2204`. The Gradle `compileSdk` reads `androidCompileSdkVersion`, not defined directly in the checked-in `build.gradle`; inspect the generated `_build/krita_build_apk` project to confirm it. Keep the native and packaging NDK roles separate; validate the actual resolved CMake environment before changing pins.
3. **Window sizing:** replace assumptions based only on orientation or physical pixels with runtime available window dimensions, Qt's current interface scale, density and Android system insets. The main window is currently fixed to the primary screen's available geometry and has an orientation-change handler; verify that the new responsive shell behaves correctly with full-screen mode, scale changes, rotation, split-screen and keyboard appearance. Preserve canvas center/zoom and active document state when switching workspaces.
4. **Tool option width:** existing option widgets may enforce a 300 px minimum width. Verify how they behave in a ~430 dp portrait window and build a reusable scrollable/sheet host before adapting individual tools.
5. **Gesture conflicts:** reserve different gesture areas/targets for Tool Selector long-press, Reference Board Quick Eyedropper long-press, canvas gestures and stylus drawing. Do not let a reference window steal stylus strokes.
6. **Reference image memory:** reference images may be high resolution. Avoid extra full-size copies; use display-resolution previews while retaining the original pixels for source sampling as needed.
7. **Pointer behavior:** test stylus and finger separately. Make finger navigation/drawing preference explicit and ensure tool menus do not intercept pen strokes.
8. **Android optional features:** hide unavailable panels/actions when their build dependencies are excluded. Do not show a button which opens a desktop-only or unbuilt docker.
9. **Graphics path:** keep Krita's existing OpenGL ES path and runtime capability detection. The Android manifest currently requires GLES 3.0; the reported GE8322 GLES 3.2 capability exceeds that minimum. Confirm the actual GL_VENDOR, GL_RENDERER, GL_VERSION and driver on-device. No Vulkan rewrite is planned; only measured GLES problems justify renderer work.

The user's exact Android OS version/build is not yet recorded. The Gradle package configuration has `minSdkVersion 24`; before confirming that the generated APK can install on the phone, collect `adb shell getprop ro.build.version.release`, `adb shell getprop ro.build.version.sdk` and `adb shell getprop ro.product.cpu.abilist`. The checked-in Gradle minimum is API 24, so compare the device's SDK level against that value.

## 6. Implementation sequence after approval

### Phase 0 — Build and source readiness

- Reconcile the native/Gradle Android toolchain matrix. Status: documented in `README.android.md`. Native stage keeps NDK r22b and CI image `krita-android-sdk36-2204`; Gradle packaging keeps Gradle 8.13, AGP 8.12.0, NDK 27.3.13750724, Build Tools 36.0.0, target SDK 36 and min SDK 24. Do not merge the two NDK roles.
- `compileSdk` is supplied by the generated packaging project as `androidCompileSdkVersion`; it is not declared in the checked-in `build.gradle`. Status: pending. Run a real packaging build and read `_build/krita_build_apk` before changing it.
- Verify merged manifest screen eligibility and ARM64 ABI. Status: `packaging/android/apk/AndroidManifest.xml` now sets `android:normalScreens="true"` and keeps `largeScreens`/`xlargeScreens` true; `smallScreens` stays false for the ~430 dp target. Flavor manifests for debug and next do not override `supports-screens`.
- Produce a clean reproducible debug APK. Status: deferred; builds wait until all implementation phases are complete.
- Record actual device renderer, driver, GLES version, PSS, native heap and graphics memory. Status: pending device access; native diagnostics entry point added in `libs/ui/KisAndroidDiagnostics`.
- Verify the existing reference-image, tool-option and brush settings paths in the Android build. Status: source inspection complete; see the verification note in section 7.

### Phase 1 — Portrait workspace shell

- Add Auto/Portrait/Landscape layout selection and a shared workspace state model.
- Create Portrait top document bar, upper utility strip and bottom Main Toolbar.
- Keep existing canvas widget and view manager.
- Reuse active tool/action state; preserve the current document, zoom, canvas center and selected layer.
- Retain the existing side rail/right Layers/bottom toolbar composition as Landscape mode.

### Phase 2 — Tool Picker and Properties

- Build grouped, searchable Tool Picker from actual compiled tools/actions.
- Implement tap-to-select and long-press-to-open-that-tool's settings.
- Add explicit Settings affordance.
- Reuse existing tool option widgets; make the host work at phone width.
- Implement Properties and Brush/Eraser toggle.
- Add quick Size/Opacity and Brush Settings/Preset browser.
- Adapt Krita's Pop-up Palette into a visible, touch-sized Quick Palette; preserve tags, preset slots, color, rotation, zoom and Canvas Only.
- Adapt the existing sensor-response curve editor to touch; preserve curve points, sensor options, preset shapes and saved preset data.

### Phase 3 — Layers and Color

- Adapt the existing Layers Docker model into a Portrait sheet and Landscape docker.
- Preserve layer types, masks, visibility, ordering, opacity, blend modes and non-destructive operations.
- Add the Color selector sheet/panel using current Krita color selectors, palettes and mixer components.

### Phase 4 — Upper utilities and Canvas Aids

- Map View, Selection Area, Stabilizer, Shape, Ruler and Material/Resources shortcuts to the native Krita actions/tools/resources that actually exist.
- Add Canvas Aids organization for guides, grid, assistants, snapping, symmetry and mirror.
- Do not claim ibis-only Smart Shape or online material behavior exists; add separate roadmap items only if desired.

### Phase 5 — Reference Board

- First verify the existing Reference Images tool on Android.
- Add movable/resizable/collapsible Reference Board with Reference and Canvas Overview modes.
- Add per-image opacity/saturation using existing settings.
- Add Reference Pixel and Canvas Pixel Quick Eyedropper paths with a loupe.
- Add Canvas Overlay, placement mode and Interaction Lock.
- Verify embedding, linking, relinking, saving/reopening and export exclusion.

### Phase 6 — Feature coverage and phone validation

- Expose remaining tools, filters, generators, animation, dockers and extensions through the agreed destinations.
- Verify optional feature visibility from the actual build registry.
- Test portrait, landscape, rotation, split screen, display scaling, system keyboard, stylus and finger input.
- Run the small/medium/stress document matrix and reference-image memory tests on the 4 GB device.
- Tune based on measured behavior, not guessed canvas-size limits.

## Phase 0 source verification note

Checked without a device or build:

- `libs/ui/KisMainWindow.h` / `.cpp`: `orientationChanged()`, `initializeGeometry()`, `resizeEvent` and animated docker disabling are already present and remain the integration points for the responsive shell. The new workspace host must call, not replace, `orientationChanged()`.
- `plugins/tools/defaulttool/referenceimagestool` and `libs/ui/KisReferenceImage*`, `KisReferenceImagesDecoration`, `libs/ui/flake/KisReferenceImagesLayer`: the existing reference-image model is the source for the Reference Board. No second reference-image format is added.
- `libs/ui/kis_popup_palette.cpp` / `.h`: the existing Quick Palette implementation remains the source for the phone Quick Palette.
- `plugins/paintops/libpaintop/KisCurveOptionWidget.cpp` / `.h`: the existing sensor-response curve widget remains the source for touch adaptation.
- `libs/ui/widgets/kis_tool_options_popup.cpp`: active tool-option widgets still enforce a 300 px minimum width. The phone Properties host must scroll or wrap them.
- `packaging/android/apk/AndroidManifest.xml`: `normalScreens` is now true; `smallScreens` remains false. Debug and next flavor manifests do not override `supports-screens`.

Build-only checks that still require a real Android toolchain and device:

- merged manifest output
- ARM64 ABI and install on the 720 x 1650 target
- actual GL strings, PSS, native heap and graphics memory
- reference-image, tool-option and brush settings behavior on Android

## 7. Acceptance checklist before calling the phone UI usable

### Layout and navigation
- A 720 × 1650 phone window uses Portrait mode by default.
- The Main Toolbar and upper utility strip remain reachable at the actual logical density.
- No permanent left/right sidebars appear in narrow Portrait mode.
- Landscape retains the supplied side-rail/right-layer layout.
- Auto/Portrait/Landscape override works and preserves view/document state.

### Tool behavior
- Tap Tool Selector opens the Tool Picker.
- Tap an entry selects it.
- Press-and-hold opens settings for that same entry.
- The explicit Settings affordance works.
- Brush presets are reached through Brush Properties, not Tool Picker.
- Properties reflects the active tool; quick Size/Opacity is shown for Brush/Eraser.
- Stabilizer choices and settings map to the actual Krita smoothing modes.
- Quick Palette opens from a visible action and preserves tagged presets, colors/history, zoom, rotation, Canvas Only and Mirror View.
- Sensor Response Curve is separate from Bézier path drawing and Spline Assistant; sensor curves, point editing, preset shapes and saved curve data work.

### Reference Board
- The board can move, resize, collapse, hide and restore.
- Multiple references can be imported, selected and reordered.
- Per-image opacity/saturation work.
- Reference Pixel and Canvas Pixel sampling are distinct and correct.
- Canvas Overlay can be moved/adjusted and locked while drawing passes through.
- References save/reopen and remain separate from normal paint exports.

### Existing Krita functionality
- Layers/masks, color management, brush engines and sensor curves, selection, all built transform modes, fill, assistants, Quick Palette, resource management, filters, generators, workspaces and animation remain reachable when built.
- No dead entries appear for unbuilt optional tools/panels.
- Desktop/landscape workflows remain intact.

### Device performance
- GLES renderer is confirmed as the active path.
- Brush latency, layer compositing, zoom/pan, undo/redo, saving and memory-pressure recovery are measured.
- Normal drawing remains responsive with a Reference Board open.
- No performance claims or maximum canvas limits are published before real-device testing.

## 8. Explicit non-goals

- No new drawing engine or separate Android paint backend.
- No Vulkan renderer rewrite without measured evidence.
- No copy of ibisPaint branding, proprietary icons, assets or online service.
- No reimplementation of existing Krita tool/brush/document settings in parallel.
- No removal of the Pop-up Palette, brush sensor curves, resource tagging/bundles, saved workspaces, advanced transforms or non-destructive animation merely to simplify the phone interface.
- No renaming of original preset IDs or file formats just to make the UI friendlier.
- No claim that planned UI exists until it is built and verified.

## 9. Research references

### Official ibisPaint documentation

- [Main Toolbar and Tool Selection](https://ibispaint.com/lecture/index.jsp?no=4)
- [Reference Window](https://ibispaint.com/lecture/index.jsp?lang=en&no=166)
- [View Menu and Grid](https://ibispaint.com/lecture/index.jsp?no=168)
- [Quick Eyedropper / Color Sampling](https://ibispaint.com/lecture/index.jsp?no=15)
- [Stabilizer](https://ibispaint.com/lecture/index.jsp?no=50)
- [Brush Parameters](https://ibispaint.com/lecture/index.jsp?no=118)
- [Layer Window Details](https://ibispaint.com/lecture/index.jsp?no=156)
- [Shape Tool and Smart Shape](https://ibispaint.com/lecture/index.jsp?no=214)
- [Material Tool](https://ibispaint.com/lecture/index.jsp?no=42)

### Official Krita documentation

- [Krita Tools](https://docs.krita.org/en/reference_manual/tools.html)
- [Freehand Brush Tool and smoothing](https://docs.krita.org/en/reference_manual/tools/freehand_brush.html)
- [Assistant Tool](https://docs.krita.org/en/reference_manual/tools/assistant.html)
- [Transform Tool](https://docs.krita.org/en/reference_manual/tools/transform.html)
- [Selections](https://docs.krita.org/en/user_manual/selections.html)
- [Layers Docker](https://docs.krita.org/en/reference_manual/dockers/layers.html)
- [Reference Images Tool](https://docs.krita.org/en/reference_manual/tools/reference_images_tool.html)
- [Pop-up Palette](https://docs.krita.org/en/reference_manual/popup-palette.html)
- [Resource Management](https://docs.krita.org/en/reference_manual/resource_management.html)
- [View Menu](https://docs.krita.org/en/reference_manual/main_menu/view_menu.html)
- [Transform Masks](https://docs.krita.org/en/reference_manual/layers_and_masks/transformation_masks.html)
- [Animation Timeline](https://docs.krita.org/en/reference_manual/dockers/animation_timeline.html)
- [HDR Display limitations](https://docs.krita.org/en/reference_manual/hdr_display.html)

This readiness plan does not modify the application. It defines the work and validation that should precede and guide the first implementation pass.

## Reference-image path verification (Phase 5.1)

Confirmed in source:
- `plugins/tools/defaulttool/CMakeLists.txt` compiles `referenceimagestool/ToolReferenceImages.cpp`, `ToolReferenceImagesWidget.cpp`, `KisReferenceImageCollection.cpp`, `ReferenceImageCropStrategy.cpp` and `ReferenceImageCropCommand.cpp` into `krita_flaketools`.
- `libs/ui/CMakeLists.txt` compiles `KisReferenceImagesDecoration.cpp`, `KisReferenceImage.cpp` and `flake/KisReferenceImagesLayer.cpp` into `kritaui`.
- `ToolReferenceImages` uses `KisReferenceImage::fromFile`, `KisReferenceImageCollection`, and `KisReferenceImagesLayer`.
- `KisReferenceImage` exposes opacity/saturation/crop/filename and save/load helpers.

Still needs a device:
- No Android build or run was performed in this environment.
- Runtime loading of reference images, canvas decoration, and touch interaction are unverified.
