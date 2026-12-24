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

## Roadmap B - Product and engineering

### B0. Build and hardware baseline

**In progress.**

- Maintain an ARM64 Android target (arm64-v8a).
- Keep OpenGL ES 3.0 as the baseline; use optional GLES capabilities only after runtime detection.
- Reconcile the Android build guide with the Gradle configuration and CI-pinned SDK/NDK versions.
- Add diagnostics for device ABI, renderer, driver, GLES version, native heap, graphics memory and total PSS.
- Validate the Android memory-trim callback and existing tile-swapper path with a real APK.

### B1. Phone-first interface

**Planned; high priority.**

- Correct Android screen support declarations for ordinary phone-sized screens.
- Use adaptive layouts for portrait and landscape.
- Keep the canvas dominant and move secondary panels into compact drawers, sheets or contextual popovers.
- Make brush, color, layer and undo controls reachable with one hand where practical.
- Increase touch target sizes without wasting the available canvas area.
- Support stylus and finger input as separate interaction modes.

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

## Recommended implementation order

1. Fix screen support declarations and establish a reproducible ARM64 APK build.
2. Validate the current renderer and memory-pressure path on the target phone.
3. Build the phone-first canvas and compact tool/layer interface.
4. Add the Style Shelf, purpose tags and preset display aliases.
5. Tune memory, cache and texture behavior using real profiling data.
6. Refine advanced effects, screentones and non-destructive finishing.
7. Expand compatibility and release testing.

## Initial device test target

- CPU: Unisoc Tiger T7100, ARMv8-A
- ABI target: arm64-v8a (confirm the installed userspace ABI on-device)
- RAM: 4 GB
- GPU: PowerVR Rogue GE8322
- Reported graphics API: OpenGL ES 3.2
- Display: 720 × 1650 pixels, 6.71 inches, reported 268 dpi

This is a starting test target, not a statement that the app has already been benchmarked or certified on the device.
