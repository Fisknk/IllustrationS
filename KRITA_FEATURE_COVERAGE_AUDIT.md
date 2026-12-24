# Krita Feature Preservation Audit for IllustrationS

**Status: research and interface plan — no application implementation in this document.**

This audit answers a specific question: which capabilities that make Krita more than a basic mobile drawing app are represented in the IllustrationS phone design, what was under-specified, and what must remain available even when it does not fit on the main screen.

## Executive result

The existing [ANDROID_FEATURE_UI_MAP.md](ANDROID_FEATURE_UI_MAP.md) already covers most of Krita's major tool families and application systems: paint engines, tools, selections, layers/masks, colors, filters, generators, animation, assistants, reference images and many dockers/extensions.

However, the map was not yet complete enough to be an implementation contract. This second audit adds several under-emphasized Krita workflows:

1. **Krita Pop-up Palette** — the on-canvas quick hub for tagged brush presets, foreground/background colors, color history, canvas rotation, zoom, fit/100%, Canvas Only and mirror view.
2. **Brush sensor-response curves** — editable cubic curves that map pressure, tilt, speed, rotation, distance, time and other sensors to brush properties. These are not the Bézier Curve drawing tool.
3. **Resource management** — tags, bundles, import/export, resource folders, disabling resources, favorites, and user-created brush/pattern resources.
4. **Workspaces and input customization** — save/load workspace layouts, configure toolbars/shortcuts, and customize canvas-input profiles.
5. **Advanced transforms and non-destructive animation** — Perspective, Warp, Cage, Liquify, Transform Masks and Animation Curves keyframes.
6. **Canvas-specific Krita workflows** — Wrap Around Mode, Instant Preview, Mirror View, Canvas Only, soft proofing and out-of-gamut warnings.
7. **Platform/build availability** — not every manual feature is built on Android. HDR display output, Small Color Selector, LUT Docker, optional engines and some manual-listed tools require explicit verification.

The design principle remains: **keep Krita's capabilities and connect them to a mobile interface; do not reduce the app to a small preset brush app.** The main workspace is intentionally small. The advanced systems belong in well-named panels, sheets, contextual tool settings and global search.

## 1. Preservation matrix

| Krita capability | In the prior feature map? | Audit result / required action |
|---|---|---|
| Paint engines and brush presets | Yes | Preserve all engines and engine-specific settings that are built. |
| Brush sensor-response curves | Partially | Add an explicit Curve Editor for each supported brush property/sensor pairing. |
| Bézier Curve Tool and Spline Assistant | Yes | Keep them distinct from sensor curves. |
| Krita Pop-up Palette | Under-specified | Add a dedicated mobile Quick Palette entry and preserve its on-canvas functions. |
| Layers, masks and blend modes | Yes | Preserve every built layer/mask type and non-destructive operation. |
| Advanced Transform Tool | Under-specified | Name Free Transform, Perspective, Warp, Cage and Liquify separately. |
| Transform Masks + Animation Curves | Partially | Explicitly preserve non-destructive animated transforms and keyframes. |
| Colorize Mask / Lazy Brush | Yes | Keep contextual to colorizing a line-art layer. |
| Resource tags and bundles | Partially | Add a complete Resource Library/Manager destination, not only brush categories. |
| Workspaces and toolbar customization | Under-specified | Add Workspace Manager and layout/toolbar customization. |
| Canvas input profiles | Under-specified | Add configurable touch/stylus/shortcut profiles. |
| Wrap Around / Instant Preview / Mirror View | Yes | Keep in Canvas/View controls and test on Android. |
| Soft proofing / gamut warnings | Yes | Preserve as color/display tools where supported. |
| HDR display rendering | Overstated previously | Do not promise on Android; current Krita manual documents HDR display support for Windows/Linux only. |
| Animation timeline / onion skin / storyboard | Yes | Preserve; expose as a separate Animation workspace. |
| Optional engines/plugins/dockers | Partially | Runtime/build capability detection must control visibility. |

## 2. Krita Pop-up Palette — preserve it as a first-class feature

Krita has an on-canvas Pop-up Palette that is particularly valuable for mobile because it brings frequent controls close to the drawing point. It is not simply a generic context menu.

The existing source implementation is:
- `libs/ui/kis_popup_palette.cpp`
- `libs/ui/kis_popup_palette.h`

The upstream manual describes the Pop-up Palette as a Krita-specific productivity feature. The current source includes a tagged preset ring, foreground/background color indicators, color selection, recent colors, canvas rotation control, zoom control, fit-to-view and 100% zoom, Canvas Only, mirror controls, a tag selector, and a configurable docker HUD area.

### IllustrationS presentation

Add a **Quick Palette** action to the Portrait Main Toolbar and make it available in Landscape mode as well. The existing radial palette should be adapted for touch rather than replaced by a second radial-menu implementation.

When opened, it should provide:

- A ring or compact radial area of brush presets from the selected resource tag.
- A way to change preset tags (for example, IllustrationS Flat Color & Linework, Soft Shading, Highlights & Details, Hatching & Screentones and Texture & Accents).
- Foreground and background color indicators.
- A compact color selector and recent color history.
- Canvas rotation.
- Zoom slider, Fit Canvas and 100% actions.
- Canvas Only and Mirror View actions.
- A configurable quick-panel area for the On-Canvas Brush Editor / Brush HUD, where that feature is built.

### Mobile input rule

Do not make right-click the only way to open it. The phone UI should provide an explicit Quick Palette button. A stylus secondary button or a user-configurable canvas-input shortcut may also open it where supported.

Do not bind an undocumented one-finger long-press on the canvas by default: that could conflict with drawing, Tool Selector long-press, reference sampling and canvas navigation. Let users configure gestures and provide a visible fallback.

### Touch-specific changes required

- Use touch-sized preset sectors and a clear center region.
- Avoid presenting ten tiny brush slots if the display is too narrow; support scrolling/pages or a larger compact sheet.
- Keep the currently active preset and tag visible.
- Do not lose the selected brush when switching to the Eraser and back.
- Close/dismiss reliably when a selection is made or the user taps outside.
- Keep stylus movement/drawing input routed to the canvas unless the Quick Palette is explicitly open.

## 3. Brush sensor-response curves — this is probably the other curve feature you meant

Krita has a dedicated curve editor for mapping input sensors to brush properties. This is separate from both vector Bézier paths and the Spline Assistant.

Relevant current source:
- `plugins/paintops/libpaintop/KisCurveOptionWidget.cpp`
- `plugins/paintops/libpaintop/KisCurveOptionWidget.h`
- `libs/ui/widgets/kis_curve_widget.cpp`
- `libs/ui/widgets/kis_curve_widget.h`
- `plugins/paintops/libpaintop/KisDynamicSensorFactoryRegistry.cpp`
- `plugins/paintops/libpaintop/KisDynamicSensorIds.h`

The existing `KisCurveWidget` lets users add/move/remove control points, adjust point corner/smooth behavior, and edit a cubic curve. The current brush curve option widget also has presets for Linear, Reverse Linear, J, L, S, Reverse S, U and Arch curves, plus sensor selection, curve enable, common-curve options and strength controls.

### Sensor inputs in this source

The current registry includes:
- Pressure.
- Pressure In.
- Speed.
- Tangential Pressure.
- Rotation.
- X-Tilt and Y-Tilt.
- Tilt Direction and Tilt Elevation.
- Drawing Angle.
- Distance.
- Time.
- Fade.
- Perspective.
- Fuzzy Dab and Fuzzy Stroke.

A sensor is only useful if the active brush engine/property supports it and the input device supplies that data. The UI must not imply that every phone finger input can provide stylus pressure, tilt, rotation or airbrush wheel data. On the target device, report which input events actually arrive.

### IllustrationS Curve Editor

Place it inside Brush Settings > Dynamics for the property being edited (size, opacity, flow, angle, spacing or another supported property).

The mobile editor should provide:

- A large graph with touch-sized control points.
- Sensor selector at the top.
- Preset curve buttons: Linear, Reverse Linear, J, L, S, Reverse S, U and Arch.
- Add point, remove point, reset and undo actions.
- Corner/Smooth point toggle.
- A preview stroke or live response preview where performance allows.
- A simple toggle to enable/disable the curve.
- Strength/range controls when the underlying option exposes them.
- An option to reuse a common curve across supported sensors/properties where Krita exposes that behavior.

Do not rewrite or reinterpret the curve math. Bind the mobile editor to Krita's existing curve settings model so presets remain compatible with existing brush presets.

### Keep the three curve concepts distinct

| Concept | Purpose | UI destination |
|---|---|---|
| Bézier Curve Tool | Draw vector paths with nodes and handles | Tool Picker > Shape & Path |
| Spline Assistant | Create a curved guide that strokes can snap to | Tool Picker > Canvas Aids / Assistant |
| Sensor Response Curve | Map stylus/input data to brush behavior | Brush Settings > Dynamics / Curve Editor |

This distinction should be explicit in help text and search results. A search for “curve” should show all three with their purpose.

## 4. Advanced transformation — do not flatten this into one generic Transform button

Krita's Transform Tool includes several different modes. The manual and source-backed workflows include:

- **Free Transform:** move, scale, rotate, flip and skew.
- **Perspective:** perspective transform and perspective adjustments.
- **Warp:** deform the selection/layer using a warp mesh/grid.
- **Cage:** deform artwork using an editable cage.
- **Liquify:** push/pull/expand/contract artwork using a brush-like interactive transform.

The source UI should group these under Tool Picker > Transform, with a contextual mode selector in Properties. Each mode keeps its own options and confirmation/cancel behavior.

Non-destructive transforms:
- Preserve Transform Mask as a layer/mask type.
- Keep transforms editable instead of forcing destructive pixel changes.
- Preserve Transform Mask support on supported layer types (including clone/file layers where the underlying model allows it).
- Preserve Animation Curves integration for animating transform-mask properties.

On a low-memory Android phone, Warp/Cage/Liquify previews can be expensive. Use progress/cancel and avoid recalculating full-resolution previews for every tiny slider movement where the native implementation permits deferred updates. Do not remove the modes just because they are advanced.

## 5. Resource management — more than a brush preset browser

Krita's resource system handles resources such as brush presets, patterns, gradients and other installed assets. Resources can be tagged, disabled, shared, imported and organized. Bundles allow collections of resources and tags to be packaged and shared.

The IllustrationS UI needs a **Resource Library** destination, with focused resource types:

- Brushes / presets.
- Patterns.
- Gradients.
- Brush tips and textures.
- Palettes.
- Gradients and other generators/resources.
- Bundles and imported resource packs.

Common operations:
- Search by name, tag and type.
- Assign multiple tags to a resource.
- Favorite/unfavorite.
- Enable/disable resources without deleting them.
- Import resource files/bundles.
- Export/create a bundle where supported.
- Restore or relink resources when a referenced resource is missing.
- View resource metadata/author/engine details.
- Manage user resource folders and storage location where supported.

Preset browser source tabs remain:
- **Installed** — built-in/current resources.
- **My Presets** — user-created.
- **Imported** — user-added resources.

These are UI groupings over Krita's existing resource model. Do not invent an online resource marketplace or imply that local resources are cloud-synced.

## 6. Workspaces, shortcuts and canvas input

Krita supports saved workspaces and customization of dockers/toolbars, shortcuts and canvas-input combinations. These matter for IllustrationS because advanced workflows should remain configurable without cluttering the phone layout.

Add a **Workspace & Controls** section in Settings:

- Auto / Portrait / Landscape layout preference.
- Save current layout as a workspace and restore/reset layouts.
- Manage visible toolbar buttons and reorder favorites where safe.
- Configure shortcuts and actions.
- Configure canvas-input profiles for touch, stylus, pointer and keyboard.
- Configure stylus button mappings where reported by Android/Qt.
- Provide a gesture reference and conflict checker.

The current Android interface-scale dialog and `KisAndroidScaling` system should remain the scaling authority. Do not create a second independent scale preference.

## 7. Canvas/view workflows to retain

The existing feature map lists most of these, but this audit makes them explicit acceptance items:

| Krita feature | IllustrationS location |
|---|---|
| Canvas Only | Main Toolbar + Quick Palette |
| Full Screen | Document/View menu |
| Wrap Around Mode | Canvas / View |
| Instant Preview Mode | Canvas / Performance |
| Mirror View | Canvas / View + Quick Palette |
| Canvas rotation / reset | Canvas / View + Quick Palette |
| Rulers / ruler units | Canvas Aids |
| Guides / lock guides | Canvas Aids |
| Grid / pixel grid | Canvas Aids |
| Snapping | Canvas Aids + relevant tool Properties |
| Painting Assistants | Canvas Aids + Assistant Tool |
| Painting Previews | Canvas / View |
| Reference Images visibility | View / Reference Board |
| Soft Proofing | Color Management / View |
| Out-of-Gamut Warnings | Color Management / View |
| Undo History / Snapshots | History / Document |

These are not all equivalent: Mirror View mirrors the display without flipping document pixels; mirror painting tools create mirrored strokes. Wrap Around displays a tiled continuation of the image for seamless texture painting.

## 8. Animation — preserve the more advanced Krita workflow

The earlier map includes Timeline, Onion Skin, Animation Curves, Storyboard and Audio references. The complete mobile design should also preserve:

- Frame-by-frame raster keys and frame navigation.
- Playback range, frame rate, preview speed and dropped-frame behavior.
- Onion-skin per-layer configuration and previous/next frame controls.
- Animated scalar properties and the Animation Curves Docker.
- Transform Mask animation using keyframes and curve interpolation where supported.
- Audio reference track placement and volume controls where compiled/supported.
- Storyboard and composition panels.
- Animation export/render settings.

The animation timeline should be a separate workspace or expandable bottom sheet. Do not force it into the normal painting layout. A phone UI can simplify the panel arrangement, but it must not remove timeline/curve capabilities from the project.

## 9. Platform and build limits — preserve features honestly

A feature being described in the current online manual does not mean that it is compiled or supported by this Android build.

Current source/build observations:
- The top-level tool CMake list builds Basic, Default, Selection, Crop, Polygon, Polyline, Transform, Dynamic Brush, Karbon, Lazy Brush, Smart Patch, SVG Text, Enclose & Fill and Knife tool modules.
- Comic Panel Editing is described in the manual, but no corresponding module appears in this checkout's top-level `plugins/tools/CMakeLists.txt`; keep it unavailable until proven otherwise.
- MyPaint paint engine is built only when `LibMyPaint_FOUND`.
- SeExpr generator is built only when `KSeExpr_FOUND`.
- Small Color Selector and LUT Docker are excluded from Android in the current docker CMake file.
- QMic/Python integrations and other extensions must be checked for their own runtime dependencies and Android behavior.
- The current Krita HDR Display manual says HDR display output is available on Windows and Linux, not Android. Do not advertise Android HDR canvas output merely because Krita can work with high-bit-depth image documents or has HDR-related code elsewhere. Treat HDR display output as unavailable unless a later Android backend and device test prove it.
- Wide-gamut color selector, ICC profile management, proofing and high-bit-depth document support should be surfaced only where the actual Android build and Qt/color-management stack support them.

The UI must be driven by the compiled tool/action/docker/resource registry wherever possible. If an optional feature is missing, hide it or show a truthful unavailable state—never a dead button.

## 10. Implementation handoff — what gets added to the previous plan

Add these to the existing implementation sequence:

1. **Quick Palette:** adapt `KisPopupPalette` for touch-sized targets; expose it from the Portrait Main Toolbar and the Landscape interface. Keep the existing favorites/tags/color history/zoom/rotation/mirror/Canvas Only functions.
2. **Curve Editor:** adapt `KisCurveWidget`/ `KisCurveOptionWidget` inside brush settings. Make points, presets and sensor selection usable by touch; preserve preset serialization.
3. **Transform Modes:** provide an explicit mode selector for Free, Perspective, Warp, Cage and Liquify; reuse existing tool options and masks.
4. **Resource Library:** expose tag/bundle/import/enable-disable functions using the current resource model.
5. **Workspace & Controls:** expose saved layouts, toolbar configuration, shortcuts and canvas input profiles.
6. **Feature registry:** build a runtime menu model from actual `KoToolManager::toolActionList()`, action collection and registered docker/resource capabilities. Keep manual-only or dependency-missing features out of the active menu.

### New acceptance tests

- Open Quick Palette from a visible button without right-click; select a brush from a tag; change color; zoom/rotate; close; return to drawing.
- Confirm Brush/Eraser toggling preserves the last brush preset.
- Edit pressure/tilt response curves with touch; add/remove points; apply Linear/S/J/etc presets; save/reopen a brush preset and confirm curve data persists.
- Confirm Bézier path drawing, Spline Assistant snapping and sensor curves are separate and independently searchable.
- Verify every Transform mode is visible only when built and that non-destructive Transform Masks remain editable.
- Import, tag, disable, re-enable and bundle resources without losing existing presets.
- Save and restore Portrait and Landscape workspaces without changing the document or canvas state.
- Verify the Android build never exposes HDR display, Small Color Selector, LUT Docker, MyPaint, SeExpr or manual-only tools unless that capability is actually compiled and usable.

## 11. References

### Current IllustrationS source
- `libs/ui/kis_popup_palette.cpp/.h`
- `plugins/paintops/libpaintop/KisCurveOptionWidget.cpp/.h`
- `libs/ui/widgets/kis_curve_widget.cpp/.h`
- `plugins/paintops/libpaintop/KisDynamicSensorFactoryRegistry.cpp`
- `plugins/paintops/libpaintop/KisDynamicSensorIds.h`
- `plugins/tools/tool_transform2/`
- `libs/image/layerstyles/`
- `plugins/dockers/animation/`
- `plugins/dockers/brushhud/`
- `plugins/extensions/resourcemanager/`

### Official Krita documentation
- [Pop-up Palette](https://docs.krita.org/en/reference_manual/popup-palette.html)
- [Resource Management](https://docs.krita.org/en/reference_manual/resource_management.html)
- [Workspace and Interface Navigation](https://docs.krita.org/en/user_manual/getting_started/navigation.html)
- [View Menu](https://docs.krita.org/en/reference_manual/main_menu/view_menu.html)
- [Transform Tool](https://docs.krita.org/en/reference_manual/tools/transform.html)
- [Transform Masks](https://docs.krita.org/en/reference_manual/layers_and_masks/transformation_masks.html)
- [Animation Timeline](https://docs.krita.org/en/reference_manual/dockers/animation_timeline.html)
- [Animation with Krita](https://docs.krita.org/en/user_manual/animation.html)
- [HDR Display limitations](https://docs.krita.org/en/reference_manual/hdr_display.html)

This audit expands the design coverage; it does not claim that the mobile interface is implemented or that every optional feature is present in the Android binary.
