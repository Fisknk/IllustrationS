# IllustrationS Android Feature-to-UI Map

**Status: design and source inventory — not yet implemented.**

This document maps the tools and major feature systems present in the IllustrationS/Krita source tree into the planned phone interface. It complements [ANDROID_UI_DESIGN.md](ANDROID_UI_DESIGN.md), which defines Portrait and Landscape layouts.

The reference screenshots suggest two separate ideas:

1. A **Tool Menu** for choosing which tool is active.
2. A small **contextual quick-options strip** for settings that belong to the active tool, such as stabilization, rulers/assistants, snapping and curve behavior.

These must not be confused. Tapping the brush-shaped Tool Menu opens the general tool picker. Tapping a tool activates it. Pressing and holding a tool opens that tool's settings. The small quick-options strip exposes only a few commonly used settings without opening the full settings panel.

## 1. Design rule: show the tool, then its relevant controls

Do not copy Krita's desktop toolbox or docker layout literally. Preserve the capabilities, but change how people reach them.

- **Primary:** common tools and actions that should be one tap away.
- **Quick options:** a short, horizontally scrollable row that changes with the active tool.
- **Full tool settings:** opened by pressing and holding the tool, or by an explicit settings button.
- **Advanced features:** organized into named sections inside a full settings sheet, a Layers/Color/Canvas/Animation panel, or the More menu.
- **Search:** a global “Search tools and actions” entry should find every exposed command, panel, filter and setting by both its familiar Krita name and its plain-language IllustrationS name.

Do not remove a Krita feature merely because it does not fit on the phone's main screen. Hide complexity behind a clear category, not behind an obscure desktop menu.

## 2. The small contextual options strip from the reference

Add a compact row immediately below the top document bar, at the top edge of the canvas workspace. It should look like a small icon-and-value toolbar, not another permanent docker.

- Content changes when the active tool changes.
- Show roughly four to six high-frequency controls, with horizontal scrolling if needed.
- Simple actions can be toggles; settings with multiple values open a small anchored popover.
- A final **More options** button opens the full settings for the active tool.
- Each icon needs a tooltip/accessibility name and an active/disabled state.
- Users can pin a small number of favorite options, but the default set should be sensible.
- The strip can collapse to a small handle to maximize canvas space.

Examples:

| Active tool | Quick options to expose | Full settings still available |
|---|---|---|
| Freehand Brush | Smoothing mode, assistant snap, symmetry/mirror, brush size or opacity shortcut | All stabilizer parameters, sensors, brush tip, texture, blending, dynamics and pressure curves |
| Eraser | Eraser mode, size, opacity, smoothing | Eraser-specific preset and dynamics |
| Line / Shape | Stroke, fill, aspect/angle constraint, snapping | Per-shape geometry and rendering options |
| Bézier Curve | Auto-smooth nodes, angle snap, fill/stroke | Node behavior, angle delta and path options |
| Freehand Path | Stroke/fill, simplify or close path where supported | Path-specific options |
| Selection | Replace/add/subtract/intersect, feather shortcut, invert/deselect | Grow/shrink, border, feather, smooth, selection mask settings |
| Transform | Move/scale/rotate shortcut, interpolation | Free Transform, Perspective, Warp, Cage and Liquify |
| Fill / Enclose & Fill | Reference source, threshold, contiguous/expanded fill | Gap closing, grow/shrink, feather, anti-aliasing and other fill parameters |
| Gradient | Gradient preset, foreground/background, shape/type | Gradient geometry, repeat, reverse, opacity and color stops |
| Assistant Tool | Assistant type, show/hide, snapping state | Assistant-specific points, guides, line density and snapping strength |
| Color Sampler | Sample current layer / all visible, foreground/background target | Radius/averaging and color-space sampling settings |
| Text / Vector | Font or active shape summary, fill/stroke | Text properties, SVG/vector shape options and path editing |
| Crop | Apply/cancel, constrain ratio | Crop dimensions, aspect ratio and crop behavior |

The exact controls shown must come from the active tool's available settings. Never show unrelated brush controls while the Fill, Selection, Text or Transform tool is active.

## 3. Tool Menu: complete tool inventory and grouping

The current official Krita tools reference lists the following tools. The source tree contains the corresponding plugin groups under `plugins/tools/`, including `basictools`, `selectiontools`, `tool_crop`, `tool_polygon`, `tool_polyline`, `tool_transform2`, `tool_dyna`, `tool_lazybrush`, `tool_smart_patch`, `svgtexttool`, `tool_enclose_and_fill`, `tool_knife` and `karbonplugins`.

The phone Tool Menu should group them by task:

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
| Comic Panel Editing | Comic Panels | Comic / Layout group |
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

Keep the full inherited settings available. Use progressive disclosure, not a reduced brush engine.

## 5. Stabilization and stroke behavior

Krita's Freehand Brush Tool has more than a simple on/off stabilizer. The quick-options strip should expose the smoothing mode; holding the tool or tapping More opens the detailed controls.

| Mode / setting | Plain-language UI |
|---|---|
| No Smoothing | Off — direct input, lowest added latency |
| Basic Smoothing | Basic — light correction |
| Weighted Smoothing | Weighted — smooths input with configurable behavior |
| Stabilizer | Stabilizer — follows behind the cursor and averages input |
| Sample Count at Max Speed | Smooth at fast strokes |
| Sample Count at Min Speed | Smooth at slow strokes |
| Delay | Corner control / dead-zone amount |
| Finish Line | Finish the stroke at its intended endpoint |
| Stabilize Sensors | Smooth pressure, speed, tilt and other supported sensor input |
| Pixel | Pixel-perfect smoothing for single-pixel strokes |
| Assistants | Snap brush strokes to active assistants |
| Snap Strength | Assistant snapping amount |
| Snap Single | Prefer one assistant at a time to avoid conflicting snaps |

Recommended interaction:
- Tap the quick smoothing icon to cycle Off → Basic → Weighted → Stabilizer.
- Tap-and-hold the icon or open its small arrow to choose a mode directly.
- Open detailed settings for speed sample counts, delay, finish line and sensor stabilization.
- Keep a clear low-latency option. Never force a heavy stabilizer on every brush.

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

Surface the most common toggles in the contextual options strip when relevant. Put units, subdivisions and detailed grid configuration in Canvas Aids.

### B. Painting Assistants

The Assistant Tool creates and edits geometry on the canvas; Freehand Brush can snap to those assistants. Include the full assistant type selector:

- Ellipse.
- Concentric Ellipse.
- Perspective Ellipse.
- Perspective Grid.
- Ruler.
- Infinite Ruler.
- Parallel Ruler.
- Spline.
- Vanishing Point.
- Fish Eye Point.
- Two Point Perspective.
- Curvilinear Perspective.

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

Map them to the Fill Layer / Generator workflow and the Fill tool's contextual settings. Pattern browsing, gradient editing and screentone parameters should open as focused sheets. Do not put these generators in the everyday Tool Menu as if each were a basic brush.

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

These should live in a **Canvas / View** menu, not the Tool Menu:

- New, open, save, save as, import and export.
- Image size, canvas size, resize canvas and crop.
- Rotate and mirror image.
- Canvas-only / distraction-free view.
- Full-screen.
- Zoom, fit canvas and 100%.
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
- Quick Eyedropper from a reference with a loupe; choose source-pixel or displayed-pixel sampling.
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

Keep the main Portrait workspace intentionally small:

- **Top bar:** document name, undo, redo, document menu.
- **Contextual options strip:** four to six settings for the active tool, plus More.
- **Canvas:** drawing and overlay guides.
- **Bottom Tool Menu button:** tap opens tool picker; tap a tool selects it; press and hold a tool opens its settings.
- **Bottom quick actions:** color, layers, presets or view actions as configured. Tool Menu is not the color picker or brush preset browser.
- **Tool settings sheet:** sections for the held tool; Brush settings include presets and full brush editor.
- **Canvas Aids sheet:** rulers, guides, grid, assistants, snapping, symmetry and mirror axes.
- **Studio / More sheet:** filters, generators, channels, animation, document utilities, panels and advanced settings.
- **Global search:** finds tools, options, panels, filters and commands by name or plain-language description.

The Landscape mode keeps the left tool rail + wide canvas + right layer panel + bottom quick-action layout already specified in ANDROID_UI_DESIGN.md. The same tool inventory and contextual options apply in both orientations; only the placement changes.

## 16. Source inventory and compatibility notes

This map was checked against the current IllustrationS source tree:

- Tools: `plugins/tools/` and its tool subdirectories.
- Brush engines: `plugins/paintops/`.
- Filters: `plugins/filters/CMakeLists.txt`.
- Generators: `plugins/generators/CMakeLists.txt`.
- Dockers: `plugins/dockers/CMakeLists.txt`.
- Extensions: `plugins/extensions/CMakeLists.txt`.
- Layer and mask model: `libs/image/` and `libs/image/layerstyles/`.
- Canvas/rendering and tool-option infrastructure: `libs/ui/`, `libs/ui/opengl/`, `plugins/tools/`.

The current source CMake identifies itself as Krita **5.4.0-prealpha** (Qt 5 build configuration), while the official public manual pages used for names and workflows are Krita Manual 5.3. The fork's current source tree is authoritative for what is actually compiled; the manual is used to explain what each feature does. Runtime availability still depends on build options and optional dependencies.

This is a feature-to-interface plan, not a claim that the phone UI or every optional plugin is already implemented. The objective is to preserve Krita's breadth while making common work fast and the advanced parts findable.
