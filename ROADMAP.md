# IllustrationS Roadmap

IllustrationS is a standalone illustration app built on Krita's painting technology. The goal is to keep the mature painting engine while building a more approachable, touch-first creative application. This roadmap separates existing inherited capabilities from planned IllustrationS work.

Nothing marked as planned should be treated as already implemented.

## Guiding principles

- Keep Krita's painting and document engines as the foundation. Do not replace the painting core without measured evidence that it is necessary.
- Treat IllustrationS as a standalone application. LizStudio remains a separate animation application; shared document compatibility is a future interoperability goal, not a runtime dependency.
- Make common drawing tasks discoverable by purpose rather than requiring users to understand Krita's internal engine names.
- Build the phone experience around the canvas, stylus and touch input instead of shrinking a desktop layout.
- Prefer non-destructive editing when it does not make the workflow or performance unreasonable.
- Preserve compatibility: improve visible names and grouping without casually changing resource IDs, file formats or saved-document semantics.

## Roadmap A - Art tools and the reference rendering style

The target rendering language combines bold, clean shapes with selected soft transitions: colored lineart, hard cel shadows, soft blush, shaped hair highlights, and controlled hatching or screentone accents.

### A0. Resource discovery and style mapping

**Status: source audit completed; purpose tags added in this change.**

- Inventory the existing paint engines, default resource bundles, patterns, generators, filters, layer styles and blend-mode infrastructure.
- Group useful presets into Flat Color & Linework, Soft Shading, Highlights & Details, Hatching & Screentones, and Texture & Accents.
- Publish friendly display-name proposals while retaining original resource identifiers.
- Document a practical layer order and rendering workflow.

### A1. Brush naming and discovery

**Planned.**

- Add a preset alias system that displays a clear purpose name first and the original Krita preset name second.
- Add one-sentence descriptions: what the brush is good for, whether it has a hard or soft edge, and whether it is intended for linework, shading, blending, texture or effects.
- Add a stroke preview and thumbnail labels that remain readable at phone sizes.
- Add purpose filters and search: Ink, Flat Color, Soft Shading, Highlights, Texture, Hatching, Screentone, Blender and Effects.
- Keep resource IDs, filenames, checksums and document references unchanged. Aliases must be presentation metadata, not resource renames.
- Let users create personal aliases and favorites without modifying bundled defaults.

### A2. Style-focused workspace

**Planned.**

- Create a compact **Style Shelf** with quick access to linework, base color, shadow, soft shade, highlight and texture tools.
- Make the Style Shelf a mobile-friendly alternative to opening several large dockers.
- Provide quick controls for brush size, opacity, flow, stabilization and color sampling.
- Add a small, non-destructive layer stack starter: Lineart, Flats, Hard Shadows, Soft Shading, Highlights and Details.
- Make layer blend modes easier to select by purpose, with a short explanation and a live preview.

### A3. Cel-shading and soft-light workflow

**Planned.**

- Add a dedicated hard-shadow workflow using ordinary paint layers and common shadow blend modes.
- Add optional soft-shading helpers for blush, bounce light and controlled gradients.
- Provide highlight-shape and edge-light brush groups.
- Make colored lineart easy with nearby-color and layer-color suggestions.
- Add quick controls for clipping, alpha inheritance, selections and masks so shading can stay inside flat-color regions.
- Preserve manual control: helpers should accelerate painting, not automatically repaint the artwork.

### A4. Hatching, screentones and surface texture

**Partially available in the inherited source; IllustrationS presentation is planned.**

- Surface the existing Hatching paint engine, Screentone generator and Halftone filter in a clearly named graphic-tone area.
- Add browsable examples for crosshatch, parallel lines, dots, moire and dynamic tone patterns.
- Improve pattern thumbnails and searchable descriptions.
- Provide subtle texture presets for hair, freckles, grain and decorative accents.
- Make texture intensity and placement easy to control so artwork does not become visually noisy.

### A5. Color finishing and effects

**Partially available in the inherited source; IllustrationS presentation is planned.**

- Surface Color Balance, HSV Adjustment, Gradient Map, Gaussian Blur and Halftone with plain-language descriptions.
- Make adjustment layers and filter masks easier to discover.
- Add safe, reversible quick actions for warm/cool tint, saturation, contrast and local highlight/shadow adjustments.
- Keep expensive filters off the live stroke path unless the device can handle them.
- Add a before/after preview and clear reset controls.

### A6. Brush and style validation

**Planned.**

- Build a small style test sheet with the same sample forms: hair locks, face planes, eye details, cloth folds and a shadowed sphere.
- Test each curated preset for edge quality, pressure response, texture, color buildup and undo behavior.
- Confirm friendly labels from actual stroke previews rather than relying only on filenames.
- Keep a phone-friendly starter set and leave the full inherited library available for advanced users.

### A7. Reference Board and tracing workflow

**Partially available in the inherited source; phone UI extension planned.** See [REFERENCE_BOARD_DESIGN.md](REFERENCE_BOARD_DESIGN.md).

- Reuse Krita's existing Reference Images tool/model rather than creating a second reference-image engine.
- Build a movable and resizable floating Reference Board inspired by ibisPaint's Reference Window.
- Support multiple reference images, thumbnails, add/remove, previous/next, hide/show and reset position.
- Add Reference Mode and Canvas Overview mode.
- Expose per-image opacity and saturation using the inherited reference-image properties.
- Add long-press Quick Eyedropper with loupe: Reference Pixel in Reference Mode, Canvas Pixel in Canvas Overview, and optional displayed-overlay sampling as an IllustrationS extension.
- Add Place on Canvas / Canvas Overlay mode with canvas-pinned or screen-pinned positioning.
- Add Interaction Lock so drawing input passes through locked overlays; unlock to move, scale or rotate references.
- Keep reference images separate from paint layers and normal artwork export unless explicitly inserted as a paint layer.
- Support embedded-in-document and linked-file storage, including missing-file relinking.
- Profile large reference-image memory use on the 4 GB Android target and avoid redundant full-size image copies.

### A8. Preserve Krita-specific workflows in the phone UI

**Planned; feature mapping expanded.** See [KRITA_FEATURE_COVERAGE_AUDIT.md](KRITA_FEATURE_COVERAGE_AUDIT.md), [ANDROID_FEATURE_UI_MAP.md](ANDROID_FEATURE_UI_MAP.md) and [IMPLEMENTATION_READINESS.md](IMPLEMENTATION_READINESS.md).

- Preserve Krita's Pop-up Palette as a touch-accessible Quick Palette: tagged presets, foreground/background colors, recent colors, canvas rotation, zoom, fit/100%, Canvas Only and Mirror View.
- Adapt the existing editable brush sensor-response Curve Editor for touch, preserving Pressure, Speed, Tilt, Rotation, Distance, Time, Drawing Angle and other supported sensors, plus Linear/Reverse/J/L/S/U/Arch curve presets.
- Keep sensor-response curves distinct from the Bézier Curve Tool and Spline Assistant.
- Preserve advanced Transform modes: Free, Perspective, Warp, Cage and Liquify; keep Transform Masks and Animation Curves integration.
- Expose resource tags, bundles, import/disable/enable, favorites and Resource Manager capabilities through a Resource Library.
- Preserve saved workspaces, toolbar customization, shortcuts and canvas-input profiles.
- Keep Wrap Around, Instant Preview, Mirror View, Canvas Only, soft proofing and gamut warnings available where the Android build supports them.
- Do not promise HDR display output or optional tools/panels unless the current Android build and device actually support them.
- Drive feature visibility from the runtime build/action/resource registry; do not show dead entries for manual-only or unbuilt capabilities.

## Roadmap B - Product and engineering

### B0. Build and hardware baseline

**In progress.**

- Maintain an ARM64 Android target (arm64-v8a).
- Keep OpenGL ES 3.0 as the baseline; use optional GLES capabilities only after runtime detection.
- Reconcile the Android build guide with the Gradle configuration and CI-pinned SDK/NDK versions.
- Add diagnostics for device ABI, renderer, driver, GLES version, native heap, graphics memory and total PSS.
- Validate the Android memory-trim callback and existing tile-swapper path with a real APK.

### B1. Adaptive phone-first interface

**Planned; high priority.** See [ANDROID_UI_DESIGN.md](ANDROID_UI_DESIGN.md) and [IMPLEMENTATION_READINESS.md](IMPLEMENTATION_READINESS.md) for the settled interaction contract and source integration plan.

- Treat upright **Portrait mode** as the default on narrow phone windows: top document bar, upper utility strip (View, Selection Area, Stabilizer, Shape, Ruler and Material/Resources), central canvas and bottom Main Toolbar.
- The Portrait Main Toolbar separates Brush/Eraser Toggle, Tool Selector, Properties, Color, Canvas Only, Undo, Redo, Layers and Back/Document actions. Properties exposes quick settings for the active tool; Brush/Eraser have quick Size and Opacity sliders.
- In Portrait mode, tapping Tool Selector opens the general Tool Picker; tapping a tool activates it; pressing and holding a tool opens that exact tool's settings. Brush preset selection lives inside Brush Properties, not in the general Tool Picker.
- Use [ANDROID_FEATURE_UI_MAP.md](ANDROID_FEATURE_UI_MAP.md) and [KRITA_FEATURE_COVERAGE_AUDIT.md](KRITA_FEATURE_COVERAGE_AUDIT.md) as the feature coverage checklists.
- Add a touch-accessible Krita Quick Palette and preserve tagged preset selection, color history, canvas rotation, zoom, Canvas Only and Mirror View.
- Adapt the native brush sensor-response Curve Editor for touch, keeping it distinct from Bézier path tools and the Spline Assistant.
- Preserve the advanced Transform modes, resource management, workspaces, input profiles and non-destructive animation features through named panels/settings.
- Retain the existing ibis-inspired **Landscape mode** composition: left vertical tool rail, central canvas, right-side Layers panel and bottom quick-action bar.
- Do not force landscape sidebars into a narrow portrait window or permanently reserve a right-side Layers panel in upright mode.
- Add Auto / Portrait / Landscape workspace preference. Auto should use actual available window dimensions and insets, not physical device orientation alone.
- Preserve active tool, brush, color, selected layer, zoom and canvas center when the window rotates or resizes.
- Correct Android screen support declarations for ordinary phone-sized screens.
- Use adaptive layouts for portrait, landscape, tablet, split-screen and resizable windows.
- Keep Krita's existing tools, document model and painting engine; this is a presentation/layout adaptation, not a drawing-engine rewrite.

### B2. Canvas interaction

**Planned.**

- Make pinch zoom, two-finger pan, rotation and fit-canvas behavior reliable.
- Provide a simple way to switch between finger navigation and finger drawing.
- Make stylus pressure, tilt and barrel-button behavior discoverable.
- Provide a clear gesture reference and customizable shortcuts.
- Keep line stabilization controls easy to reach.

### B3. Memory and document resilience

**In progress.**

- Keep conservative Android tile-store defaults and single-clone animation rendering until device measurements justify changes.
- Verify that memory trimming actually reduces process memory, not only the tile-store metric.
- Reclaim thumbnail, preview and other disposable caches under pressure.
- Profile GPU texture memory and texture-cache lifetimes separately from CPU tile storage.
- Confirm large undo histories and saved documents remain intact when tiles are swapped.
- Monitor available storage and warn before a swap file can exhaust it.

### B4. GPU and brush performance

**Planned.**

- Profile the existing OpenGL ES canvas on the PowerVR Rogue GE8322.
- Record real renderer strings and extension support; do not assume the advertised GLES version proves optional extensions.
- Measure brush latency, texture upload volume, dirty-region updates, layer compositing and canvas redraw time.
- Prefer existing tile/dirty-region updates over full-canvas refreshes.
- Add fallbacks for unsupported formats and driver problems.
- Do not start a Vulkan renderer project unless profiling identifies an unsolved bottleneck in the existing GLES path.

### B5. Saving, export and compatibility

**Planned.**

- Validate open/save and autosave behavior on Android, including interruptions and process recreation.
- Make import/export flows suitable for Android's storage access model.
- Keep .kra compatibility with the inherited Krita format while the IllustrationS/LizStudio shared format is designed.
- Define a documented compatibility layer for assets exchanged with LizStudio.
- Keep each application usable without the other.

### B6. Testing and release readiness

**Planned.**

- Establish repeatable build and install checks for ARM64.
- Test with small, medium and large multi-layer documents.
- Measure painting latency, memory, temperature and battery behavior over sustained sessions.
- Test pressure, undo/redo, transforms, filters, masks, save/reopen and crash recovery.
- Maintain separate verified profiles for low-memory phones and more capable tablets.

## Android phone target: detailed five-phase implementation plan

This is the concrete Android execution plan for the initial low-end phone target. It expands Roadmap B into measurable stages. The order is intentional: establish a trustworthy build and diagnostics before changing rendering behavior, then make the interface usable, make memory adaptive, profile the renderer, and finally establish realistic document limits.

### Phase 1 - Make the Android build and device diagnostics reliable

**Goal: establish a reproducible ARM64 build and trustworthy baseline measurements before changing rendering behavior.**

- Reconcile the Android build guide with the actual Gradle configuration and CI-pinned toolchain versions.
- Keep `arm64-v8a` as the primary Android target.
- Record the actual GPU vendor, renderer, driver version and OpenGL ES version from the running application.
- Record total PSS, native heap and graphics-memory measurements. Keep the different memory categories separate rather than treating one number as total app memory.
- Confirm that the application is using its OpenGL canvas and identify when or why it falls back to the slower software path.
- Make device diagnostics easy to collect from a debug build and include the app/build revision in each report.

### Phase 2 - Make the application usable on phones

**Goal: implement the two responsive workspaces described in [ANDROID_UI_DESIGN.md](ANDROID_UI_DESIGN.md), following the source-backed integration sequence in [IMPLEMENTATION_READINESS.md](IMPLEMENTATION_READINESS.md). Upright Portrait mode is the default for a narrow phone; the supplied side-rail composition is retained as Landscape mode.**

- Build a compact top document bar.
- Add the upper utility strip: View, Selection Area, Stabilizer, Shape, Ruler/Canvas Aids and Material/Resources.
- Implement the Portrait Main Toolbar with separate Brush/Eraser Toggle, Tool Selector, Properties, Color, Canvas Only, Undo, Redo, Layers and Back/Document actions.
- Tool Selector tap opens the general Tool Picker; tapping an entry selects it; long-press opens that exact tool's settings. Brush presets remain inside Brush Properties. Provide an explicit Settings affordance as an alternative to long-press.
- Properties provides quick settings for the active tool; Brush/Eraser expose quick Size and Opacity sliders.
- Adapt Krita's existing Pop-up Palette into a visible touch-sized Quick Palette, preserving tagged presets, colors, recent color history, zoom, rotation, Canvas Only and Mirror View.
- Adapt Krita's existing brush sensor-response Curve Editor for touch, including sensor selection, editable control points, corner/smooth behavior and the native Linear/Reverse/J/L/S/U/Arch presets.
- Implement Portrait Layers and Color sheets; keep the canvas free of permanent left/right rails.
- Adapt Krita's existing Reference Images tool into the movable Reference Board: multiple images, move/resize/hide, per-image opacity/saturation, Canvas Overview and explicit Reference Pixel / Canvas Pixel Quick Eyedropper modes.
- Add Canvas Overlay mode for tracing and comparison, with canvas-pinned/screen-pinned placement and Interaction Lock for drawing pass-through.
- Use [ANDROID_FEATURE_UI_MAP.md](ANDROID_FEATURE_UI_MAP.md) as the feature coverage checklist. Preserve access to source-backed tools, brush engines, stabilizers, Bézier/path tools, assistants/rulers, layers/masks, colors, filters, generators, animation, panels and extensions without putting every feature on the main toolbar.
- Retain **Landscape mode**: left vertical tool rail, wide central canvas, right-side Layers panel (docked only when width permits) and bottom quick-action bar.
- Add Auto / Portrait / Landscape preference using actual available window dimensions and insets; preserve active tool, brush preset, color, selected layer, zoom and canvas center when switching.
- Correct Android screen support declarations for ordinary phone-sized screens and validate touch targets, stylus, finger navigation and panel transitions.
- Preserve Krita's painting engine and document behavior; change interface presentation, not rendering architecture.

The target device reports a 720 × 1650 display at 268 dpi, approximately 430 × 985 dp if that density is used by Android. Confirm the actual window size and density at runtime before locking layout breakpoints.

### Phase 3 - Make memory usage adaptive

**Goal: build on the existing tile store and disk-swapping system while preserving document and undo integrity.**

- Reclaim UI-only caches when the canvas is hidden or the app is under pressure.
- Investigate OpenGL texture-cache reclamation and context-loss recovery.
- Reduce unnecessary duplicate image buffers.
- Review thumbnail, preview and animation cache behavior.
- Monitor tile swapping, temporary-file size and available storage.
- Avoid redundant full-resolution copies for Reference Board images; use display-sized previews where possible while retaining accurate source-pixel sampling.
- Track reference-image memory and linked/embedded storage behavior under memory pressure.
- Tune memory thresholds using actual device measurements rather than estimates alone.
- Preserve undo history and document data when tiles are moved out of memory and later reloaded.
- Verify that trim callbacks reduce total process pressure, not just the tile-store metric.

### Phase 4 - Optimize the renderer for the PowerVR Rogue GE8322

**Goal: optimize the existing OpenGL ES path before considering a new backend.**

- Keep texture formats compatible with the GLES 3.0 baseline.
- Detect optional texture, buffer and floating-point capabilities at runtime.
- Avoid unnecessary full-canvas texture uploads.
- Keep rendering focused on dirty tiles and changed regions.
- Reduce excessive texture copies and unnecessary background rendering.
- Profile brush previews, transparency, masks and layer compositing separately.
- Record driver-specific failures and use safe fallbacks where required.

A Vulkan renderer or a separate drawing backend is not justified before profiling demonstrates a bottleneck that the existing GLES path cannot reasonably solve.

### Phase 5 - Benchmark and establish realistic limits

**Goal: test increasingly demanding documents and establish measured, device-specific expectations.**

Measure:

- Painting responsiveness and brush-stroke latency.
- Layer compositing and visibility toggling.
- Undo and redo, including after memory trimming.
- Canvas zooming, panning and rotation.
- Saving and reopening documents.
- Memory-pressure recovery and tile swapping.
- Long-session stability, temperature and thermal throttling.
- Battery impact during sustained drawing.

Only after these measurements should the project publish recommended canvas sizes, layer counts or mobile-specific performance presets. The suggested test documents below are test cases, not promises about maximum supported artwork.

### Initial on-device document test matrix

Start with 8-bit RGBA documents. Test higher bit depths, large brushes, complex layer effects, masks and animation separately.

| Test | Canvas | Layers | Purpose |
|---|---:|---:|---|
| Small | 2048 × 2048 | 4 | Basic usability |
| Medium | 3072 × 3072 | 6 | Representative workload |
| Stress | 4096 × 4096 | 8 | Memory and rendering limits |

One fully populated 4096 × 4096 RGBA8 pixel buffer is approximately 64 MiB before additional copies, undo data, tile overhead and GPU resources. Several full-size layers and intermediate buffers can multiply the requirement; actual tile allocation depends on what parts of the image are painted.

Use the Android profiling helper at `packaging/android/profile-memory-pressure.sh` to collect `dumpsys meminfo` snapshots around memory-pressure tests. Compare total PSS, native heap and graphics-related figures where the device reports them. PSS is a process memory-accounting measure, not a direct measurement of the app's exclusive physical RAM use.

### Two prerequisites before serious optimization

1. **Keep the Android toolchain stages distinct.** The current `README.android.md` documents the native CMake/dependency workflow's NDK r22b role separately from the generated Gradle packaging project's NDK `27.3.13750724`, Build Tools `36.0.0`, target SDK 36 and min SDK 24. Confirm the actual resolved CMake/CI environment and generated `compileSdk` during a clean packaging build; do not revert to the old Build Tools 30.0.3/34.0.0 guide values or force both stages onto one NDK.
2. **Treat phone screen support as a product requirement.** Correct the Android screen support declarations and validate the interface at the actual device's logical window size before describing phone support as complete.

### Target architecture

The intended architecture keeps the mature drawing engine and adapts the application around it:

1. **IllustrationS mobile interface** — phone layout, tools, layers, touch and stylus gestures.
2. **Shared Krita application systems** — documents, layers, brushes, undo/redo and color management.
3. **Existing tile-based painting engine** — tile storage, disk swapping, projection and compositing.
4. **Existing OpenGL ES renderer** — PowerVR Rogue GE8322 as an initial target, GLES 3.0 compatibility baseline and runtime feature detection.

Do not rewrite Krita's rendering engine or create a separate Android drawing backend unless measured evidence demonstrates that the existing architecture cannot meet the requirements.

## Detailed code plan

See [docs/IMPLEMENTATION_PLAN.md](docs/IMPLEMENTATION_PLAN.md) for the phase-by-phase code plan, including files to reuse or change, new classes, state preservation and compile checks.

## Recommended implementation order

1. Fix normal-phone screen support, reconcile the Android toolchain, and establish a reproducible ARM64 APK build.
2. Validate the existing GLES renderer, input path and Android memory-pressure handling on the target phone.
3. Build the Portrait workspace shell and retain the planned Landscape workspace.
4. Implement Tool Picker, Properties, Brush/Eraser toggle, Quick Palette, brush Curve Editor, Layers and Color.
5. Adapt the Reference Board and Canvas Overlay using Krita's existing reference-image model.
6. Expose Resource Library, workspaces, advanced transforms, Canvas Aids and non-destructive/animation workflows.
7. Tune memory and renderer behavior using real profiling, then complete feature-availability and release tests.

## Initial device test target

- CPU: Unisoc Tiger T7100, ARMv8-A
- ABI target: arm64-v8a (confirm the installed userspace ABI on-device)
- RAM: 4 GB
- GPU: PowerVR Rogue GE8322
- Reported graphics API: OpenGL ES 3.2
- Display: 720 × 1650 pixels, 6.71 inches, reported 268 dpi

This is a starting test target, not a statement that the app has already been benchmarked or certified on the device.
