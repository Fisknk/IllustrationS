# IllustrationS Android Feature-to-UI Map

**Status: design and source inventory — not yet implemented.**

This document maps the tools and major feature systems present in the IllustrationS/Krita source tree into the planned phone interface. It complements [ANDROID_UI_DESIGN.md](ANDROID_UI_DESIGN.md), which defines Portrait and Landscape layouts.

The reference screenshots and ibisPaint documentation show three separate layers of control:

1. The **Tool Selector** opens the menu for choosing the active tool.
2. The **Properties** action opens quick settings for the current tool.
3. The **upper utility strip** provides shortcuts such as View, Selection Area, Stabilizer, Shape, Ruler and Material/Resources.

These must not be confused. Tapping the brush-shaped Tool Selector opens the general Tool Picker. Tapping a tool activates it. Pressing and holding a tool opens that exact tool's settings. Brush presets live in Brush Properties, not in the Tool Picker.

## 1. Interface model: mirror the useful ibisPaint structure, keep Krita capabilities

The official ibisPaint interface has two distinct control regions. IllustrationS should preserve that separation.

### Main toolbar (Portrait mode, bottom edge)

The official ibisPaint Main Toolbar documents these separate controls: Brush/Eraser toggle, Tool Selector, Properties, Color, Fullscreen View, Undo, Redo, Layer and Back. Their roles are:

| Main-toolbar action | IllustrationS behavior |
|---|---|
| Brush/Eraser Toggle | Switch between the current Brush and Eraser configurations without losing the selected brush preset. |
| Tool Selector | Show the active tool icon; tap to open the general Tool Picker. |
| Properties | Show quick properties for the active tool. For Brush/Eraser, expose quick Size and Opacity sliders and a route to full settings. |
| Color | Open the Color selector, recent colors and palettes. |
| Canvas Only / Fullscreen | Toggle a distraction-reduced canvas while retaining a visible way to restore controls. |
| Undo / Redo | Invoke Krita's current document undo/redo actions. |
| Layers | Open the Portrait Layers sheet. |
| Back / Document | Return to document navigation or close the current document through a save/discard flow. |

The toolbar may scroll horizontally on narrow screens. Keep touch targets comfortable; move lower-frequency actions to a labelled More menu rather than squeezing the icons smaller.

### Tool Selector and per-tool settings

Keep three distinct actions:

- **Tap Tool Selector:** open the general Tool Picker.
- **Tap a tool entry:** activate that tool.
- **Press and hold a tool entry:** open that specific tool's settings.

The long-press must act on the tool being held, not on whichever tool was previously active. Provide an explicit Settings affordance as an alternative so long-press is not the only way to discover the option.

Brush preset selection belongs inside **Brush Properties / Brush Settings**. It is not the general Tool Picker. The current-tool button may show a brush icon while Brush is active, but tapping it still opens the general Tool Picker.

### Upper utility strip (Portrait mode, below the document bar)

The official ibisPaint upper-right row contains View, Selection Area, Stabilizer, Shape, Ruler and Material actions. IllustrationS should map those concepts as follows:

| ibisPaint control | IllustrationS destination |
|---|---|
| View | Canvas / View menu: Reference Board, Canvas Overview, grid, guides, pixel grid, zoom interpolation, canvas-only view |
| Selection Area | Current-selection operations: replace/add/subtract/intersect, invert, feather, grow/shrink and deselect |
| Stabilizer | Active Brush smoothing quick control and detailed stabilization settings |
| Shape | Shape & Path tools: Line, Rectangle, Ellipse, Polygon, Polyline and Bézier Curve |
| Ruler | Canvas Aids: Krita assistants, rulers/guides, grid, snapping and symmetry |
| Material | Local Resources: patterns, gradients, textures, presets and resource manager |

The Material action should browse resources already available in IllustrationS. It must not imply an online asset marketplace or ibisPaint's online Material collection exists in this project.

This strip is a row of shortcuts, not a second Tool Picker or permanent docker. Each item opens a compact popover/panel; advanced controls stay in their full settings area.

### Properties and contextual options

The Properties button is not the Tool Picker. It displays quick options for the current tool. Examples:

| Active tool | Quick Properties | Full settings |
|---|---|---|
| Freehand Brush | Smoothing mode, assistant snap, brush size/opacity shortcut | Brush preset, all smoothing parameters, sensors, tip, texture, blending and engine controls |
| Eraser | Size, opacity, smoothing | Eraser preset and dynamics |
| Line / Shape | Stroke, fill, aspect/angle constraint, snapping | Shape geometry, line/fill rendering, antialiasing |
| Bézier Curve | Fill/stroke and curve/node shortcuts | Node behavior, handles, angle delta and path options |
| Freehand Path | Stroke/fill and simplify/close actions where supported | Path-specific settings |
| Selection | Replace/add/subtract/intersect and quick feather/invert | Grow/shrink, border, feather, smooth and selection-mask settings |
| Transform | Move/scale/rotate shortcuts and interpolation | Free Transform, Perspective, Warp, Cage, Mesh and Liquify (where built) |
| Fill / Enclose & Fill | Reference source, threshold, contiguous/expanded fill | Gap closing, grow/shrink, feather, antialiasing and other fill parameters |
| Gradient | Gradient preset, foreground/background and gradient type | Geometry, repeat, reverse, opacity and color stops |
| Assistant | Assistant type, visibility, snapping state | Assistant points, guides, snapping strength and assistant-specific settings |
| Color Sampler | Current layer / all visible source and foreground/background target | Radius/averaging and color-space sampling |
| Text / Vector | Font or selected-shape summary, fill/stroke | Text properties, SVG/vector shape options and path editing |
| Crop | Apply/cancel and constrain ratio | Crop dimensions, aspect ratio and crop behavior |

Only show properties that exist for the active tool. Tool settings are surfaced from Krita's existing per-tool option widgets/action system; IllustrationS should not invent a second set of brush or document parameters.

## 2. Krita Quick Palette

Krita's existing Pop-up Palette is a distinctive on-canvas quick-access feature, not just a generic context menu. The phone interface should preserve it as **Quick Palette**.

Source:
- `libs/ui/kis_popup_palette.cpp`
- `libs/ui/kis_popup_palette.h`

Provide a visible Quick Palette action in the Portrait Main Toolbar and a matching Landscape shortcut. Preserve:
- Tagged brush preset ring.
- Foreground/background color indicators.
- Color selector and recent-color history.
- Canvas rotation control.
- Zoom, Fit Canvas and 100% zoom.
- Canvas Only.
- Mirror View.
- Configurable on-canvas docker/HUD area, including Brush HUD where built.

Do not require right-click on a phone. A dedicated visible action is the default; optional stylus-secondary-button and custom canvas-input mappings can be configured. Avoid assigning a default one-finger long-press on the canvas because it conflicts with drawing, Tool Picker long-press and Reference Board Quick Eyedropper.

See [KRITA_FEATURE_COVERAGE_AUDIT.md](KRITA_FEATURE_COVERAGE_AUDIT.md) for the detailed mobile adaptation and tests.

## 2. Global navigation and feature discovery

- **Tool Picker:** every source-backed tool, grouped by task; secondary tools are searchable.
- **Properties:** quick settings for the active tool; full settings are also reached by long-press on its Tool Picker entry.
- **Brush Presets:** a separate browser inside Brush Properties, with categories, favorites, recent brushes, search, thumbnails and stroke previews.
- **Quick Palette:** adapt Krita's existing on-canvas Pop-up Palette for tagged brush presets, foreground/background colors, recent colors, canvas rotation, zoom, Fit/100%, Canvas Only and Mirror View.
- **Color:** color wheel/selector, numeric fields, recent colors, palettes and mixer.
- **Layers:** layer stack, layer types, masks and selected-layer properties.
- **Canvas Aids:** rulers, guides, grid, assistants, snapping, symmetry and mirror axes.
- **Reference Board:** floating references and Canvas Overview, separate from document paint layers.
- **Effects:** filters, adjustments, generators and patterns.
- **Animation:** timeline, onion skin, animation curves, audio-reference controls and storyboard where supported.
- **Studio / More:** panels, image operations, resource management, diagnostics and optional extensions.
- **Global Search:** search tools, actions, panels, filters, generators and settings by Krita name or plain-language IllustrationS description.

Keep the main workspace sparse. Do not remove a feature just because it does not fit on a phone toolbar; put it in a clearly named destination.

## 3. Tool Picker: complete tool inventory and grouping

The current official Krita tools reference lists the following tools. The source tree contains the corresponding plugin groups under `plugins/tools/`, including `basictools`, `selectiontools`, `tool_crop`, `tool_polygon`, `tool_polyline`, `tool_transform2`, `tool_dyna`, `tool_lazybrush`, `tool_smart_patch`, `svgtexttool`, `tool_enclose_and_fill`, `tool_knife` and `karbonplugins`.

The phone Tool Picker should group them by task:

### A. Paint and stroke tools

| Tool | IllustrationS menu label | Placement |
|---|---|---|
| Freehand Brush | Brush | Primary |
| Straight Line | Line | Shape & Path group |
| Rectangle | Rectangle | Shape & Path group |
| Ellipse | Ellipse | Shape & Path group |
| Polygon | Polygon | Shape & Path group |
| Polyline | Polyline | Shape & Path group |
| Bézier Curve | Bézier Curve | Shape & Path group |
| Freehand Path | Freehand Path | Shape & Path group |
| Dynamic Brush | Dynamic Brush | Advanced paint tools |
| Multibrush | Symmetry / Multibrush | Advanced paint tools |
| Calligraphy | Calligraphy | Advanced paint tools |
| Comic Panel Editing | Comic Panels | Official manual-listed, but no corresponding plugin is listed in this checkout's plugins/tools/CMakeLists.txt; keep hidden until build/runtime availability is verified |
| Lazy Brush | Colorize Mask Editor | Color / Advanced group; appears when working with a Colorize Mask |
| Knife tool (vector-layer shape cutter) | Cut / Split Vector Shape | Vector / Comic group; contextual to vector layers |

### B. Selection tools

| Tool | IllustrationS menu label | Placement |
|---|---|---|
| Rectangular Selection | Rectangle Select | Primary selection group |
| Elliptical Selection | Ellipse Select | Primary selection group |
| Freehand Selection | Lasso Select | Primary selection group |
| Polygonal Selection | Polygon Select | Selection More |
| Contiguous Selection | Similar Region / Contiguous Select | Selection More |
| Path Selection | Path Select | Selection More |
| Similar Color Selection | Similar Color Select | Selection More |
| Magnetic Selection | Magnetic Lasso | Selection More |

Selection operations must also remain available: replace, add, subtract, intersect, invert, deselect, select all, select opaque, grow, shrink, border, feather and smooth, subject to the operations supported by the active selection.

### C. Edit, transform and utility tools

| Tool | IllustrationS menu label | Placement |
|---|---|---|
| Shape Selection | Select Vector/Object | Vector group |
| Shape Edit | Edit Vector Nodes | Vector group |
| Text | Text | Primary / Create group |
| Crop | Crop | Edit group |
| Move | Move Layer/Object | Primary / Edit group |
| Transform | Transform | Primary / Edit group |
| Fill | Fill | Primary |
| Enclose and Fill | Enclose & Fill | Fill group |
| Gradient | Gradient | Primary / Fill group |
| Color Sampler | Eyedropper / Color Sampler | Primary |
| Colorize Mask | Colorize Mask | Color / Advanced |
| Lazy Brush | Colorize Mask Editor | Color / Advanced; edits key strokes on a Colorize Mask |
| Smart Patch | Smart Patch / Remove Object | Retouch group |
| Assistant | Assistants & Rulers | Canvas aids group |
| Reference Images | Reference Board & Canvas Overlay | Canvas Aids / Reference Board; uses Krita's existing reference-image layer and tool |
| Measure | Measure | Canvas aids group |
| Zoom | Zoom | Navigation |
| Pan | Hand / Pan | Navigation |

The phone menu should keep Brush, Eraser, Color Sampler, Fill, Selection, Transform and Hand/Pan easy to reach. The rest should be grouped, searchable and customizable. Eraser is a brush mode/preset behavior in Krita as well as a common user-facing tool choice; the phone UI may provide a convenient Eraser entry without inventing a separate painting engine.

## 4. Brush engines: expose as preset behavior, not 18 top-level tools

Krita's source tree has these brush-engine modules under `plugins/paintops/`. The user should usually select a preset by the result they want; the engine name can appear in Brush Settings > Engine / Advanced.

| Brush engine | Friendly explanation | UI location |
|---|---|---|
| Bristle | Bristle and dry-brush behavior | Brush Settings > Engine |
| Chalk | Chalk-like marks | Brush Settings > Engine |
| Clone | Paint from a sampled source area | Brush Settings > Engine / Retouch |
| Color Smudge | Smear and mix existing color | Brush Settings > Engine |
| Curve | Curve-based brush marks | Brush Settings > Engine |
| Deform | Push, pull or deform pixels | Brush Settings > Engine / Effects |
| Dyna | Dynamically shaped strokes | Brush Settings > Engine |
| Filter | Paint a filter effect through a stroke | Brush Settings > Engine / Effects |
| Grid | Grid-pattern brush | Brush Settings > Engine |
| Hatching | Parallel lines and crosshatching | Brush Settings > Engine / Texture |
| MyPaint | MyPaint-compatible brush behavior, if built | Brush Settings > Engine |
| Particle | Particle-based brush effects | Brush Settings > Engine / Effects |
| Pixel | Standard dab-based painting engine | Brush Settings > Engine |
| Quick | Simplified/quick brush engine | Brush Settings > Engine |
| Shape | Shape-based brush stamps | Brush Settings > Engine |
| Sketch | Sketch-like strokes | Brush Settings > Engine |
| Spray | Spray and particle distribution | Brush Settings > Engine |
| Tangent Normal | Tangent-space normal-map painting | Brush Settings > Engine / Technical |

The MyPaint engine is conditional on `LibMyPaint_FOUND` in the source build. Do not show it as available if the engine was not compiled.

### Current source/build availability rules

The current checkout's top-level `plugins/tools/CMakeLists.txt` explicitly adds Basic, Default, Selection, Crop, Polygon, Polyline, Transform, Dynamic Brush, Karbon, Lazy Brush, Smart Patch, SVG Text, Enclose & Fill and Knife tool modules. This is the more reliable availability check than relying on a tool icon or a newer manual page.

Other current build conditions:
- MyPaint brush engine: built only when `LibMyPaint_FOUND`.
- SeExpr generator: built only when `KSeExpr_FOUND`.
- Small Color Selector docker: excluded on Android by the `NOT ANDROID` condition.
- LUT docker: excluded on Android by the `NOT ANDROID` condition (and requires OCIO).
- The official Krita Manual may describe tools that are not included in this exact fork snapshot. The Comic Panel tool appears in the manual and has icon assets in this source tree, but no matching plugin directory is in the current top-level tools CMake list. Do not surface it as available until verified in an actual Android build.

The phone UI should query the compiled tool/action/resource registry where possible. Build-time availability takes precedence over static menu definitions; hide absent features or label them unavailable rather than showing dead buttons.

### Brush Settings sections

Organize the inherited brush editor into understandable sections:

1. **Preset** — brush thumbnail, stroke preview, search, IllustrationS tags, favorites and recently used.
2. **Basic** — size, opacity, flow, spacing, angle/rotation and aspect ratio.
3. **Tip** — generated or bitmap tip, shape, texture, mask and source.
4. **Dynamics** — pressure, tilt, speed, rotation, direction, distance, fade and other supported sensors.
5. **Stabilization** — no/basic/weighted/stabilizer, speed-sensitive smoothing, delay and sensor smoothing.
6. **Color & blending** — color source, mixing, blending mode and relevant engine-specific behavior.
7. **Texture** — texture source, scale, strength, pattern and application mode.
8. **Advanced / Engine** — engine-specific controls, masked brush and less common parameters.
9. **Sensor Curves** — an editable curve for each supported brush-property/input-sensor pairing, with sensor selector, curve presets, control points and reset.

Keep the full inherited settings available. Use progressive disclosure, not a reduced brush engine.

## 5. Stabilization and stroke behavior

The actual Krita Freehand Brush options in this source use five smoothing modes. These are the names the IllustrationS UI should expose; do not copy ibisPaint's separate Real Time / After labels as if they were Krita modes.

### Smoothing modes

| Krita mode | IllustrationS label | Meaning |
|---|---|---|
| No Smoothing | Off | Direct input; lowest added correction/latency |
| Basic Smoothing | Basic | Light correction for small input irregularities |
| Weighted Smoothing | Weighted | Speed-sensitive smoothing with adjustable distance behavior |
| Stabilizer | Stabilizer | Averages input and can make the stroke trail behind the cursor |
| Pixel Perfect | Pixel | Pixel-art oriented correction |

### Actual settings in the current source

**Weighted smoothing**
- Distance at Max Speed — smoothing distance for fast strokes.
- Distance at Min Speed — smoothing distance for slow strokes.
- Keep Aspect Ratio — available for the weighted distance relationship.
- Tail Aggressiveness — controls the weighted smoothing response.
- Smooth Pressure — applies smoothing to pressure input too.
- Use Scalable Distance — scales smoothing distance with zoom.

**Stabilizer**
- Sample Count — strength/amount of input averaging.
- Delay — optional radius in which the brush is held back.
- Finish Line — whether the stroke is extended to the intended endpoint after release.
- Stabilize Sensors — smooth supported pen sensors such as pressure and other input data.

**Assistant snapping**
- Snap to Assistants.
- Magnetism / snap strength.
- Snap to Single Line — avoid competing assistant lines.
- Snap Eraser — separately allow or disable snapping while erasing.

The source also has action names for switching directly between No Smoothing, Basic, Weighted, Stabilizer and Pixel Perfect. The quick Stabilizer button can cycle or open a compact mode chooser; a small settings arrow opens these mode-specific details.

### Sensor-response curves (separate from Bézier drawing paths)

Krita also has an editable cubic curve widget for mapping input sensors to brush properties. This is likely the graph/curve control that can be confused with the Bézier Curve drawing tool, but they are different features.

The current dynamic sensor registry contains Pressure, Pressure In, Speed, Tangential Pressure, Rotation, X-Tilt, Y-Tilt, Tilt Direction, Tilt Elevation, Drawing Angle, Distance, Time, Fade, Perspective, Fuzzy Dab and Fuzzy Stroke. Only show sensors supported by the selected paint property/engine and available input device.

The existing curve widget supports adding, moving and removing control points, corner/smooth behavior and curve presets:
- Linear and Reverse Linear.
- J and L.
- S and Reverse S.
- U and Arch.

IllustrationS should expose this as **Brush Settings > Dynamics > Response Curve**. Use a larger touch graph, visible add/remove/reset actions and the existing serialized curve model. Do not replace it with a generic Bézier path editor.

Relevant source:
- `plugins/paintops/libpaintop/KisCurveOptionWidget.cpp/.h`
- `libs/ui/widgets/kis_curve_widget.cpp/.h`
- `plugins/paintops/libpaintop/KisDynamicSensorFactoryRegistry.cpp`
- `plugins/paintops/libpaintop/KisDynamicSensorIds.h`

### Mapping ibisPaint stabilizer behavior accurately

ibisPaint documents a different stabilizer model: Real Time or After correction, constant and fast-stroke correction, and shared or per-brush settings. IllustrationS should not pretend those names map one-to-one to Krita's source implementation. Use Krita's five real modes and their real parameters. A future IllustrationS-only after-stroke correction mode would be a new feature and must be designed/benchmarked separately.

Recommended interaction:
- Tap the Stabilizer shortcut to open the mode chooser or cycle through Krita's existing smoothing modes.
- Long-press the Brush tool or open Brush Properties for the full settings.
- Keep Off readily accessible for low-latency detail work.
- Do not force strong smoothing across every brush.

Relevant source:
- `plugins/tools/basictools/kis_tool_brush.cc`
- `plugins/tools/basictools/kis_tool_brush.h`

## 6. Rulers, grids, guides, assistants and curves

These are related but distinct systems. The UI should keep them together under **Canvas Aids**, while explaining what each does.

### A. Canvas rulers and guides

These are view overlays and alignment aids, not the same thing as the assistant tool.

- Show/hide canvas rulers.
- Pointer marker on rulers.
- Units and ruler configuration.
- Show/hide guides.
- Lock guides.
- Show/hide grid.
- Pixel grid.
- Snapping controls.
- Show/hide painting assistants.
- Show/hide reference images.

Surface the most common actions in the upper View/Ruler utility strip and in tool Properties when relevant. Put units, subdivisions and detailed grid configuration in Canvas Aids.

### B. Painting Assistants

The Assistant Tool creates and edits geometry on the canvas; Freehand Brush can snap to those assistants. Include the full assistant type selector:

- Ellipse.
- Concentric Ellipse.
- Perspective Ellipse.
- Perspective (the current source uses a Perspective Assistant; its options include perspective/vertical-ruler behavior).
- Ruler.
- Infinite Ruler.
- Parallel Ruler.
- Spline (cubic Bézier guide).
- Vanishing Point.
- Fisheye Point.
- Two Point.
- Curvilinear Perspective.

Do not list Perspective Grid as a separate assistant type unless a distinct implementation is added; the current Assistant source list has Perspective Assistant, not a separate Perspective Grid assistant class.

For assistants, expose: add assistant, select assistant type, show/hide, lock, delete, snapping toggle, snap strength, and Snap Single. Assistant-specific settings such as grid density, vertical ruler and vanishing-point helper lines belong in the assistant settings sheet.

### C. Bézier curves — the name you were thinking of

The correct spelling is **Bézier Curve**.

Krita has two different features that are useful here:

- **Bézier Curve Tool:** creates a path by placing nodes and dragging direction handles. Intermediate nodes can have separate incoming and outgoing directions. On a vector layer, the path can be edited with Shape Edit.
- **Spline Assistant:** creates a cubic Bézier guide from four points. A brush stroke can snap along that guide.

Also preserve:
- Freehand Path Tool for drawing a path by hand.
- Shape Edit Tool for adjusting vector path nodes and handles.
- Curve Brush Engine as a separate brush engine; it is not the same as the Bézier Curve Tool.

The Path & Curves group should show simple choices: Line, Freehand Path, Bézier Curve, Polygon and Polyline. The Assistant Tool owns the Spline Assistant. Do not add a made-up “Bezier stabilizer” or merge the path tool and assistant into one control.

### D. Symmetry and multibrush

Expose horizontal/vertical mirror toggles and moveable mirror axes as quick canvas aids. Full settings include:
- Horizontal mirror.
- Vertical mirror.
- Hide/lock mirror axes and move axis to canvas center.
- Multibrush modes: Symmetry, Mirror, Translate, Snowflake, Copy Translate and Copy Translate at Interval.
- Instance count, origin/axis, radius and interval controls.

Mirror Tools can work with more stroke-based tools than the Freehand Brush alone; Multibrush is its own multi-instance painting tool. Keep these distinctions in the UI.

## 7. Layers, masks and object management

The Layer panel should be a phone-friendly sheet/drawer, but it must preserve all underlying Krita layer types and operations.

### Layer types to support

- Paint Layer.
- Vector Layer.
- Group Layer.
- Clone Layer.
- File Layer.
- Fill Layer.
- Filter Layer.
- Filter Mask.
- Transform Mask.
- Transparency Mask.
- Selection Mask.
- Layer Styles.
- Split Alpha operations.

### Common layer actions

- Add layer, group and supported mask types.
- Rename, duplicate, delete, merge down, flatten visible and reorder.
- Toggle visibility and lock.
- Opacity.
- Blend/composite mode.
- Alpha inheritance and clipping behavior.
- Alpha lock / preserve alpha.
- Color labels and name filtering.
- Group pass-through.
- Layer properties and metadata.
- Copy layers between documents where supported.

### Non-destructive operations

Expose these from a prominent **Add effect / mask** action on the selected layer:

- Filter Mask.
- Filter Layer.
- Transform Mask.
- Transparency Mask.
- Selection Mask.
- Layer Style.

Do not hide non-destructive editing only inside a context menu. Explain which operations preserve the original pixels and which are destructive.

## 8. Color, palettes and channels

Create one main **Color** panel with sub-tabs instead of many separate desktop color dockers.

| Existing Krita feature | Phone UI |
|---|---|
| Advanced Color Selector | Main hue wheel / value picker |
| Artistic Color Selector | Alternative color selection mode |
| Specific Color Selector / Color Sliders | Numeric RGB/HSV/CMYK and hex fields |
| Wide Gamut Color Selector | Advanced color mode, when supported |
| Digital Color Mixer | Color mixing panel |
| Palette Docker | Palette grids, groups and document palettes |
| Gamut Masks | Palette/design aid |
| Channels | Channel visibility and channel operations |
| Histogram | Image/layer analysis panel |
| LUT Management | Advanced color management, where built |

Also preserve document color-space/profile management, color models and bit depth, alpha handling, proofing, gamut warnings and supported HDR/surface-format options. These are document/display settings, not everyday brush controls.

Common quick actions: foreground/background swap, sample current color, recent colors, palette, opacity and color history.

## 9. Generators, patterns and fills

Source generator modules include:

- Solid Color.
- Gradient.
- Pattern.
- Simplex Noise.
- Screentone.
- Multigrid Pattern.
- SeExpr (when the dependency is available).

Map them to the Fill Layer / Generator workflow and the Fill tool's contextual settings. Pattern browsing, gradient editing and screentone parameters should open as focused sheets. Do not put these generators in the everyday Tool Picker as if each were a basic brush.

## 10. Filters and image adjustments

The source's filter CMake list contains the following functional families. Group them by task in a searchable **Effects** panel, and make supported filters available through Filter Layers/Masks or the Filter Brush where appropriate.

| Category | Source modules / examples |
|---|---|
| Blur and sharpen | Blur, Gaussian Blur, Motion Blur, Lens Blur, Convolution, Gaussian High Pass, Unsharp |
| Color and tone | Colors, HSV Adjustment, Color Balance, Desaturate, Levels, Normalize, Posterize, Threshold, Gradient Map, ASC CDL, Tone/Gamut Map |
| Color conversion and palette | Index Colors, Palettize, Fast Color Transfer |
| Artistic and texture | Oil Paint, Halftone, Pixelize, Emboss, Noise, Raindrops, Random Pick, Wave, Small Tiles, Round Corners |
| Edges and detail | Edge Detection, Height-to-Normal conversion, Phong Bump Map |
| Other image operations | Dodge/Burn, Propagate Colors, Reset Transparent |

Use friendly labels but preserve Krita filter names in details/search. Some effects are computationally expensive; on a phone they should show progress, allow cancellation where supported, and avoid running expensive full-image previews continuously while a slider is dragged.

## 11. Document, canvas and view features

These should live in a **Canvas / View** menu, not the Tool Picker:

- New, open, save, save as, import and export.
- Image size, canvas size, resize canvas and crop.
- Rotate and mirror image.
- Canvas-only / distraction-free view.
- Full-screen.
- Zoom, fit canvas and 100%.
- Krita Quick Palette: tagged presets, current colors, color history, rotation, zoom, fit/100%, Canvas Only and Mirror View.
- Canvas rotation and reset rotation.
- Mirror View (changes the view, not the document pixels).
- Wrap Around Mode for seamless texture work.
- Instant Preview Mode.
- Soft Proofing and Out-of-Gamut Warnings.
- Show/hide rulers, guides, grid, pixel grid, assistants, painting previews and reference images.
- Open/close the floating Reference Board.
- Switch Reference Board between imported-image Reference Mode and Canvas Overview mode.
- Add, remove, reorder and switch between reference images.
- Move/resize the board; adjust per-image opacity and saturation.
- Quick Eyedropper with a loupe: Reference Pixel in Reference Mode, Canvas Pixel in Canvas Overview, and optional displayed-overlay sampling as an IllustrationS extension.
- Place a reference as a separate canvas overlay; choose canvas-pinned or screen-pinned positioning and lock interaction while drawing.
- Snapping modes.
- Multiple document/tab handling.
- Undo History and Snapshots.
- Document metadata.
- Color-space conversion and separate channels.
- Image split / offset / shear / rotate utilities where built.

Do not confuse **Mirror View** with the actual horizontal/vertical Mirror Tools, which create mirrored strokes.

### Reference Board and canvas reference images

This feature maps to [REFERENCE_BOARD_DESIGN.md](REFERENCE_BOARD_DESIGN.md). It combines ibisPaint's documented floating reference-window workflow with Krita's existing reference-image support.

The source already provides:
- Add a reference image from file or clipboard.
- Create a reference image from the active layer or visible canvas.
- Manage multiple reference images and save/load reference-image collections.
- Move, scale, rotate, crop, mirror and reset reference-image transforms.
- Set reference-image opacity and saturation from the current options widget.
- Choose whether reference images are embedded in the .KRA document or linked to an external file.
- Sample an individual reference-image pixel through `KisReferenceImage::getPixel()`.

Relevant source files:
- `plugins/tools/defaulttool/referenceimagestool/ToolReferenceImages.cpp`
- `plugins/tools/defaulttool/referenceimagestool/ToolReferenceImagesWidget.cpp`
- `plugins/tools/defaulttool/referenceimagestool/WdgToolOptions.ui`
- `libs/ui/KisReferenceImage.cpp`
- `libs/ui/KisReferenceImage.h`
- `libs/ui/flake/KisReferenceImagesLayer.cpp`

The proposed phone UI adds the floating screen-pinned Reference Board, Canvas Overview mode, long-press Quick Eyedropper loupe, and explicit Canvas Overlay interaction lock. These UI features are planned; they are not implemented merely because the underlying reference-image model exists.

Keep two concepts separate:
- **Floating Reference Board:** a screen-pinned movable/resizable window for inspecting source images and the whole-canvas overview.
- **Canvas Overlay Reference:** a document- or screen-pinned reference object positioned over the artwork for tracing/comparison, with per-image opacity and locked input pass-through.

Reference images must remain separate from paint layers. Do not silently rasterize or include them in exported artwork; require an explicit Insert as Paint Layer action for that.

## 12. Animation and time-based features

Krita includes raster frame-by-frame animation systems. They should be under a separate **Animation** workspace/tool group, not mixed into the everyday painting strip.

Preserve access to:
- Animation Timeline.
- Frame creation, deletion, duplication and navigation.
- Playback controls, frame rate, playback range and preview settings.
- Onion Skin controls.
- Animation Curves Docker.
- Audio track reference and volume controls where compiled/supported.
- Storyboard Docker.
- Render/export animation options.

For the first phone UI, animation can be a secondary workspace or a collapsible timeline sheet. The ordinary drawing workspace should not permanently lose canvas height to an animation timeline when the user is not animating.

## 13. Panels / dockers and their phone destinations

Krita's docker list should not become a list of 30 visible panels. Use a **Studio** or **More Panels** drawer with named sections and favorites.

| Krita panel/docker | IllustrationS destination |
|---|---|
| Layers | Main Layers sheet/drawer |
| Presets | Brush Preset Browser |
| Brush Preset History | Recent brushes in Preset Browser |
| On-Canvas Brush Editor / Brush HUD | Quick Brush Controls |
| Advanced / Artistic / Specific / Small / Wide Gamut Color Selectors | Color panel modes |
| Color Sliders | Color panel > Numeric |
| Digital Color Mixer | Color panel > Mixer |
| Palette | Color panel > Palettes |
| Gamut Masks | Color panel > Gamut |
| Channels | Layers / Channels tab |
| Histogram | Image Info / Analysis |
| Grids and Guides | Canvas Aids |
| Overview | Navigation popover |
| Reference Images tool/options | Reference Board and Canvas Overlay |
| Patterns | Fill / Pattern browser |
| Arrange | Arrange / Align Objects | Vector / Layout tools |
| Composition | Document / Compositions |
| Snapshot | Document / Snapshots |
| Undo History | Undo panel |
| Animation Timeline | Animation workspace |
| Animation Curves | Animation workspace |
| Onion Skin | Animation workspace settings |
| Storyboard | Animation workspace |
| Text Properties | Text tool settings |
| SVG Collection / Symbol Libraries | Insert / Assets |
| Recorder | Advanced / Recorder, if compiled |
| Task Sets | Custom shortcuts / Workspaces |
| Touch Docker | Touch interaction settings |
| Log Viewer | Diagnostics / Developer menu |
| LUT Management | Color Management / Advanced |

Also preserve other built-in panels in the source where applicable. The source conditionally omits the Small Color Selector and LUT Docker from Android builds in its top-level docker CMake list (`NOT ANDROID` conditions). The mobile UI must not advertise a panel as available if it was not built.

## 14. Extensions and less-common image operations

The source extension list includes image split, clone array, color range, color-space conversion, metadata editor, modify selection, offset image, rotate image, separate channels, shear image, layer-group switcher, resource manager, layer split, wavelet decompose, Python scripting, QMic integration, bug information, screen-color sampling and database/resource tools.

Place these under **More > Image Operations**, **More > Resources**, **More > Automation** or **Developer / Diagnostics** as appropriate. Optional extensions must be hidden if not built. Do not clutter the main workspace with developer-only utilities.

## 15. Practical phone navigation map

### Portrait (upright) mode

- **Top document bar:** document name, unsaved-change state and document menu.
- **Upper utility strip:** View, Selection Area, Stabilizer, Shape, Ruler/Canvas Aids, Material/Resources.
- **Canvas:** dominant drawing area; references and assistants appear as separate overlays.
- **Bottom Main Toolbar:** Brush/Eraser Toggle, Tool Selector, Properties, Color, Canvas Only, Undo, Redo, Layers, Back/Document.
- **Tool Picker:** tap a tool to activate it; press and hold a tool to open that tool's settings.
- **Properties:** quick controls for the active tool; Brush/Eraser expose quick Size and Opacity sliders.
- **Brush Preset Browser:** opened from Brush Properties, not from the Tool Picker.
- **Layers sheet:** layer stack, masks, blend mode, opacity and operations.
- **Reference Board:** movable/resizable floating image window and Canvas Overview; independent Canvas Overlay controls.
- **Studio / More:** filters, generators, channels, animation, document utilities, panels, resource management and advanced settings.
- **Global Search:** finds tools, options, panels, filters and commands.

### Landscape mode

Retain the side-rail composition already specified in [ANDROID_UI_DESIGN.md](ANDROID_UI_DESIGN.md): left vertical tool rail, wide canvas, right-side Layers panel and bottom quick-action bar. Keep the same Tool Picker / Properties / Color / Reference Board semantics, changing only where the controls appear.

### ibisPaint features without a direct Krita counterpart

Do not promise one-to-one behavior where the current source does not provide it:

- ibisPaint's Smart Shape recognition (hold a freehand stroke and convert it into a detected clean shape) is not confirmed as a current Krita tool. IllustrationS can offer native Shape tools and Bézier/path tools; automatic shape recognition would be a separate future feature.
- ibisPaint's online Material collection is not part of Krita's local resource system. IllustrationS can browse installed patterns, gradients, textures, presets and assets; an online marketplace would require a separate product/service decision.
- ibisPaint's ruler types such as radial, kaleidoscope and array rulers do not all map directly to Krita assistants. Use native assistants, grid, guides, symmetry/multibrush and filters where appropriate; mark any missing rulers as future IllustrationS features, not existing capabilities.
- ibisPaint's Brush/Eraser quick toggle, Quick Eyedropper and canvas/view utilities are interaction patterns to adapt, not evidence that the underlying Krita tools behave identically.

## 16. Source inventory and compatibility notes

This map was checked against the current IllustrationS source tree. For a deeper audit of Krita-specific features that are easy to miss in a phone redesign (Pop-up Palette, editable sensor curves, resource bundles/tags, saved workspaces, advanced transforms, canvas-only/view modes and Android platform restrictions), see [KRITA_FEATURE_COVERAGE_AUDIT.md](KRITA_FEATURE_COVERAGE_AUDIT.md).


- Tools: `plugins/tools/` and its tool subdirectories.
- Brush engines: `plugins/paintops/`.
- Filters: `plugins/filters/CMakeLists.txt`.
- Generators: `plugins/generators/CMakeLists.txt`.
- Dockers: `plugins/dockers/CMakeLists.txt`.
- Extensions: `plugins/extensions/CMakeLists.txt`.
- Layer and mask model: `libs/image/` and `libs/image/layerstyles/`.
- Canvas/rendering and tool-option infrastructure: `libs/ui/`, `libs/ui/opengl/`, `plugins/tools/`.

The current source CMake identifies itself as Krita **5.4.0-prealpha** (Qt 5 build configuration), while the official public manual pages used for names and workflows are Krita Manual 5.3. The fork's current source tree is authoritative for what is actually compiled; the manual is used to explain what each feature does. Runtime availability still depends on build options and optional dependencies.

### Reference documentation

ibisPaint documentation used to understand the interaction patterns:
- [Main Toolbar and Tool Selection](https://ibispaint.com/lecture/index.jsp?no=4)
- [Reference Window](https://ibispaint.com/lecture/index.jsp?lang=en&no=166)
- [View Menu and Grid](https://ibispaint.com/lecture/index.jsp?no=168)
- [Stabilizer](https://ibispaint.com/lecture/index.jsp?no=50)
- [Brush Parameters](https://ibispaint.com/lecture/index.jsp?no=118)
- [Layer Window Details](https://ibispaint.com/lecture/index.jsp?lang=en&no=156)
- [Shape Tool and Smart Shape](https://ibispaint.com/lecture/index.jsp?no=214)
- [Material Tool](https://ibispaint.com/lecture/index.jsp?no=42)

Krita documentation used to map its native equivalents:
- [Krita Tools](https://docs.krita.org/en/reference_manual/tools.html)
- [Freehand Brush Tool and smoothing](https://docs.krita.org/en/reference_manual/tools/freehand_brush.html)
- [Assistant Tool](https://docs.krita.org/en/reference_manual/tools/assistant.html)
- [Transform Tool](https://docs.krita.org/en/reference_manual/tools/transform.html)
- [Selections](https://docs.krita.org/en/user_manual/selections.html)
- [Layers Docker](https://docs.krita.org/en/reference_manual/dockers/layers.html)
- [Reference Images Tool](https://docs.krita.org/en/reference_manual/tools/reference_images_tool.html)

This is a feature-to-interface plan, not a claim that the phone UI or every optional plugin is already implemented. The objective is to preserve Krita's breadth while making common work fast and the advanced parts findable.
