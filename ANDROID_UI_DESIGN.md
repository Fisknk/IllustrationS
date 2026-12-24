# IllustrationS Android Phone Interface Plan

**Status: design proposal — not yet implemented.**

This document defines two responsive phone workspace modes inspired by the supplied ibisPaint screenshots. The existing left tool rail + central canvas + right layer panel composition is retained as **Landscape mode**. A separate **Portrait (upright) mode** is designed for a phone held vertically.

The screenshots are references for useful layout patterns, not assets to copy. IllustrationS keeps Krita's painting engine, document model, brush system and editing capabilities. The goal is to reorganize their presentation for touch-first use, not reproduce the desktop interface or replace the drawing engine.

The initial phone target reports 720 × 1650 pixels, 6.71 inches and 268 dpi. That suggests roughly 430 × 985 dp only if Android uses 268 dpi as its effective density. The app must measure the real window dimensions, density and system insets at runtime.

## 1. Design principles

- **Canvas first:** the drawing area should receive the largest uninterrupted region possible.
- **Portrait is a first-class workspace:** upright use must not be a squeezed version of landscape.
- **Keep frequent tools reachable:** prioritize one-thumb access for common actions.
- **Panels are contextual:** do not permanently occupy scarce canvas space with desktop-style dockers.
- **Same tools, different presentation:** changing orientation must not change document semantics, brush behavior or available features.
- **Progressive disclosure:** common controls stay visible; advanced settings appear in sheets, drawers or expandable sections.
- **Respect Android windowing:** adapt to actual available width and height, including split-screen, foldables, system bars and display scaling.

Use a clean neutral visual language, clear active states, readable icons and labels, and consistent touch targets. Avoid controls that float over the canvas without a clear relationship to the active tool.

For the full source-backed mapping of Krita tools, brush engines, stabilizers, Bézier/path tools, assistants, rulers, layer types, color systems, filters, generators, dockers and extensions, see [ANDROID_FEATURE_UI_MAP.md](ANDROID_FEATURE_UI_MAP.md). The feature map is the coverage checklist; this document defines where those features appear in the phone workspace.
The source integration points, constraints and staged pre-code plan are recorded in [IMPLEMENTATION_READINESS.md](IMPLEMENTATION_READINESS.md).
The Krita-specific preservation audit—including Quick Palette, sensor curves, resource management and platform limits—is in [KRITA_FEATURE_COVERAGE_AUDIT.md](KRITA_FEATURE_COVERAGE_AUDIT.md).

### Upper utility strip — inspired by ibisPaint's upper-right controls

The compact icon row shown at the top of the supplied ibisPaint reference is a **utility/action strip**, not a second tool picker. Keep it just below the document bar. Its initial categories are:

1. **View** — Reference Board visibility, canvas overview, grid/guides, pixel grid, canvas-only view and zoom interpolation.
2. **Selection Area** — actions on the current selection (replace/add/subtract/intersect, invert, feather, grow/shrink, deselect); this is not the same as the Selection tools in the Tool Selector.
3. **Stabilizer** — quick access to the active brush's smoothing mode and its details.
4. **Shape** — shape-drawing choices and shape-specific controls.
5. **Ruler / Canvas Aids** — assistants, guides, grid, snapping and symmetry aids.
6. **Material / Resources** — patterns, gradients, textures and other installed resources. Do not imply that ibisPaint's online material service exists in IllustrationS.

The strip may scroll horizontally on narrow windows. Each item opens a compact contextual popover or panel; it does not become a permanent full-width settings dock.

Some controls are context-sensitive. For example, the Stabilizer button is relevant to brush-like tools; Bézier Curve can expose curve/node options; Selection Area exposes selection operations; Shape exposes the selected shape's settings. Keep unrelated options hidden.

The strip is only a shortcut surface. Every available Krita feature remains discoverable through the Tool Selector, Properties, Color, Layers, View/Canvas Aids, Effects, Animation, Document or global search.

## 2. Portrait mode — upright phone

**This is the default phone layout for a narrow, vertically held device.** It is intentionally different from the landscape layout: no permanent left and right sidebars.

### Top document bar

A compact top bar contains:

- Document name, with a clear unsaved-change indicator.
- A document menu for save, export, import, settings and less-used actions.

Back/Document, Undo and Redo remain on the bottom Main Toolbar, close to the user's drawing hand. Keep the top row compact; it can collapse in distraction-reduced mode while remaining easy to restore.

### Central canvas

The canvas fills nearly all space between the top document bar, upper utility strip and bottom main toolbar.

- Do not reserve a permanent vertical tool rail or layer panel in this mode.
- Keep the canvas centered and preserve its zoom and pan when controls open or close.
- Pinch to zoom; two-finger drag to pan; optional two-finger twist to rotate.
- Provide visible fit-canvas and 100% zoom actions in a small canvas menu.
- Preserve stylus pressure, tilt, rotation and supported hardware-button behavior.
- When a stylus is active, fingers may default to canvas navigation; make finger drawing an explicit setting.
- Do not reduce the actual document resolution to match the phone display.

A small optional floating shortcut may expose the active foreground color or navigation tool, but it must be movable or dismissible and must not become a second permanent toolbar.

### Floating Reference Board

Provide a movable reference window over the canvas, inspired by the official ibisPaint Reference Window workflow. It is separate from the bottom Tool Selector and from the Layers sheet.

- Open it from View / Canvas Aids and a quick-access button.
- Drag its title bar to move it; drag a corner to resize it.
- Collapse it to a small handle, hide/show it without unloading images, or close it without deleting references.
- Support multiple reference images with thumbnails and previous/next navigation.
- Provide Reference mode (shows selected reference) and Canvas Overview mode (shows a reduced whole-canvas preview).
- Include a per-image **Image Opacity** slider, saturation control, fit/reset transform, rotate and flip.
- In Reference Mode, long-press a point in the reference image to sample its source pixel with a loupe. In Canvas Overview, long-press the mini-canvas to sample the corresponding composited canvas pixel.
- Add **Place on Canvas** to show a reference as a separate canvas overlay, with adjustable opacity for tracing and comparison.
- Canvas overlays can be canvas-pinned (move/scale with document coordinates) or screen-pinned (stay in the viewport).
- Add an Interaction Lock so painting gestures pass through an overlay while locked; unlock to move/scale/rotate the image.
- Keep reference images separate from paint layers and do not include them in normal artwork export unless the user explicitly inserts one as a paint layer.

The reference board may be moved over any part of the canvas, but it must not block ordinary drawing when interaction is locked. See [REFERENCE_BOARD_DESIGN.md](REFERENCE_BOARD_DESIGN.md) for storage, color sampling and acceptance criteria.

### Bottom main toolbar — primary portrait control surface

Use a compact main toolbar attached to the bottom edge, above Android's navigation inset. This adapts the structure documented in ibisPaint's Main Toolbar. It is not a row of every available tool.

The toolbar has distinct actions:

| Button | Behavior |
|---|---|
| **Brush / Eraser Toggle** | Quickly switches between the current Brush and Eraser configurations without replacing the user's selected brush preset. |
| **Tool Selector** | Shows the current tool's icon (often a brush icon). Tapping it opens the Tool Picker; it does not open the brush-preset list directly. |
| **Properties** | Opens the current tool's quick properties. For Brush/Eraser this includes quick Size and Opacity sliders and a route to full settings; for other tools it shows their relevant properties. |
| **Quick Palette** | Opens Krita's on-canvas Pop-up Palette: tagged brush presets, foreground/background colors, color history, canvas rotation, zoom, Fit/100%, Canvas Only and Mirror View. |
| **Color** | Opens the full color selector, recent colors and palettes. |
| **Canvas Only / Fullscreen** | Toggles a distraction-reduced canvas view while preserving a way to restore the toolbar. |
| **Undo / Redo** | Direct actions with clear disabled states when unavailable. |
| **Layers** | Opens the Portrait Layers sheet. |
| **Back / Document** | Returns to document navigation or closes the current document through a deliberate save/discard flow. |

At approximately 430 dp width, use compact icon buttons with comfortable touch targets and let the main toolbar scroll horizontally or move less-frequent actions into a clearly labelled More menu when needed. Do not shrink hit targets to fit every desktop command.

**Tool Selector behavior**

- Tap the current-tool button to open the Tool Picker with the source-backed Krita tools grouped by task.
- Tap a tool entry to activate it and close the picker.
- Press and hold a tool entry to open that tool's settings. This applies to Brush, Eraser, Fill, Selection, Transform, Shape/Path, Text and other configurable tools.
- Show a visible settings affordance on each tool entry as an alternative to long-press.
- Tool settings must apply to the exact tool being held, not the previously active tool.
- The active tool remains visually indicated after the picker closes.

**Quick Palette behavior**

- Preserve Krita's existing circular Pop-up Palette and adapt its sizing/targets for touch; do not rebuild a second radial palette from scratch.
- Open it from the dedicated Main Toolbar button. Optional stylus-secondary-button or user-configured canvas-input mappings can also open it.
- Preserve tagged preset selection, foreground/background colors, color history, color selector, canvas rotation, zoom, fit/100%, Canvas Only and Mirror View.
- Never require right-click on a touchscreen.
- Do not assign a default one-finger long-press on the canvas; that can conflict with drawing and the Reference Board Quick Eyedropper.

**Properties behavior**

- Properties is distinct from the Tool Picker and the Color panel.
- For Brush/Eraser, expose Quick Size and Quick Opacity sliders immediately, plus a Brush window/preset browser and a route to the complete brush settings.
- For Fill, Selection, Transform, Shape/Path, Text and other tools, show the active tool's relevant high-frequency properties.
- Full settings remain available by long-pressing the tool entry or choosing Settings from the Properties surface.
- Do not show brush-only settings for unrelated tools.

The toolbar may collapse to a small handle or compact row to give the canvas more space. It must be possible to restore it with a visible control; do not rely only on an undocumented gesture.

### Layers in portrait mode

Do **not** use a permanently docked right-side layer panel on a narrow upright phone. It would leave too little horizontal room for the canvas.

Tapping the Layers action opens a focused **full-width layer sheet** from the bottom, expanding to most of the available height. It should be easy to dismiss and should not discard the current canvas position.

The sheet contains:

- Layer list with thumbnail, name and selected-state highlight.
- Visibility and lock toggles.
- Add paint layer, group, duplicate and delete actions.
- Drag/reorder support with a clear drag handle.
- Layer type and clipping/alpha-inheritance indicators where relevant.
- A compact selected-layer properties area for opacity and blend mode.
- Advanced properties in a collapsible section rather than permanently displayed for every layer.

The sheet should keep the selected layer visible while its properties are edited. Destructive operations require deliberate confirmation where appropriate and remain undoable. When enough vertical space is available, the sheet can expand nearly full-screen; it should not attempt to squeeze the entire layer manager into a tiny floating card.

### Color editor in portrait mode

Tapping the color swatch opens a large bottom sheet, generally around half to two-thirds of the available height, with an expand-to-full-screen option.

- Hue wheel.
- Saturation/value square or equivalent picker.
- Foreground/background color swap.
- Recent colors and palette swatches.
- Expandable RGB/HSV/hex numeric controls.
- Clear dismiss and reset behavior.

Keep the currently selected color visible on the invoking button. Do not leave a permanent color wheel covering the canvas.

### Brush preset browser in portrait mode

Open the preset browser as a tall, scrollable sheet or full-screen panel. A short popover is too cramped for meaningful preset discovery.

- Search field at the top.
- Source tabs: **Installed** (bundled/current resources), **My Presets** (user-created), and **Imported** (user-added resource files).
- Do not include an Online tab unless IllustrationS later implements its own online resource service; ibisPaint's online catalog is not part of Krita's existing resource system.
- Horizontal category chips for Flat Color & Linework, Soft Shading, Highlights & Details, Hatching & Screentones, and Texture & Accents.
- Favorites and recently used access.
- Preset thumbnails and stroke previews.
- Friendly IllustrationS display names, with original Krita resource identity available in details.
- Brush settings in a separate expandable section.

The browser should remember the last category and search state during the current editing session.

## 3. Landscape mode — retain the supplied reference layout

**The layout previously described in this plan is retained as Landscape mode.** It follows the second supplied ibisPaint screenshot: a left-side vertical tool rail, wide central canvas, right-side layer area and a bottom quick-action bar.

### Top document bar

- Document navigation and name.
- Unsaved-change state.
- Undo and redo.
- Overflow menu for save, export and settings.

### Left vertical tool rail

Keep an icon-first vertical rail on the left. Show the most-used tools and group secondary variants in expandable or long-press groups. The active tool should have a clear state and a brief label when selected.

### Central canvas

The canvas occupies the broad center region. Preserve stylus and touch behavior, zoom/pan/rotation, fit-canvas and 100% zoom. Opening a layer panel should not unexpectedly recenter or zoom the artwork.

### Right-side layer panel

When the available window width is sufficient, keep the layer panel docked on the right as shown in the reference. On narrower landscape windows, it may become an overlay drawer.

Include layer thumbnails, names, visibility, lock, selection, opacity, blend mode, add/group/duplicate/delete and expandable advanced properties.

### Bottom quick-action bar

Keep frequently used context actions along the bottom:

- Active brush/preset.
- Size and opacity.
- Foreground color and palette shortcut.
- Layer visibility/panel toggle.
- Context-specific settings for non-brush tools.

Color and brush editors may appear as compact floating panels or popovers in landscape, provided they do not obstruct the focal canvas area.

The same Floating Reference Board is available in Landscape mode. It can float over the canvas or snap to a side edge when space permits. It must remain independently movable/resizable and must not be confused with the right-side Layers panel.

## 4. Shared contextual panels

The two layouts share the same features and state. Only the way panels are presented changes.

### Tool Selector, Brush/Eraser Toggle and Properties

These are three different controls and must remain distinct:

- **Brush/Eraser Toggle:** swaps quickly between the current brush and eraser configurations.
- **Tool Selector:** opens the general Krita Tool Picker. The button shows the active tool icon; when Brush is active it may look like a brush icon.
- **Properties:** opens quick controls for the active tool. For brush-like tools, this includes size and opacity quick sliders; other tools expose their own high-frequency properties.
- **Long-press a tool entry:** opens the full settings for that specific tool. Also provide a visible Settings action so long-press is never the only discovery path.
- **Brush Preset Browser:** lives inside Brush Properties/Brush Settings, not inside the general Tool Picker.

Do not create a second drawing tool engine or duplicate settings model. These controls should route to the existing Krita tool manager, paint-op preset/resource system and per-tool option widgets.

### Brush controls

Keep quick Size and Opacity controls close at hand. The full Brush Settings surface should organize the inherited features into readable sections: Presets, Basic, Tip/Shape, Fade, Dynamics/Sensors, Texture, Color/Blending, Stabilization and Advanced/Engine (only show relevant sections for the active engine). Include brush favorites, recently used presets, custom aliases and stroke previews. Preserve all supported engine controls; do not reduce Krita's brush system to a small fixed subset.

#### Sensor response Curve Editor

Krita's brush settings include an editable curve that maps an input sensor to a brush property. This is separate from the Bézier Curve Tool and the Spline Assistant.

- Place it under Brush Settings > Dynamics / Sensor Response.
- Provide a large touch-friendly graph with draggable control points.
- Include sensor selection, add/remove point, reset, enable/disable, and corner/smooth point controls.
- Preserve Krita's native preset shapes: Linear, Reverse Linear, J, L, S, Reverse S, U and Arch.
- Expose only sensors supported by the active brush option and available input device.
- Preserve the existing serialized curve data in brush presets; do not implement a second curve model.


### Preset browser

Use the same tags, aliases, favorites, search and stroke previews in both modes. Portrait uses a tall sheet; landscape can use a wider floating or docked panel.

### Color editor

Use the same picker, palettes, recent colors and numeric controls in both modes. Portrait opens a bottom sheet; landscape opens a compact floating panel or dockable color area.

### Tool options

Tool options are contextual. Brush options should not remain visible when the user switches to Fill, Selection, Transform, Text or Shape. Preserve the active tool and its settings when switching between portrait and landscape.

### Reference Board

The reference board is a shared workspace feature in both orientations. It is not a Krita tool picker entry and it is not a normal paint layer.

- Its floating window is screen-pinned and independently movable/resizable.
- Reference Mode displays imported references; Canvas Overview displays the whole document and viewport.
- Per-image opacity and saturation are adjustable.
- Quick Eyedropper is mode-specific: Reference Pixel in Reference Mode, Canvas Pixel in Canvas Overview, and optional displayed-overlay sampling as an IllustrationS extension.
- Place on Canvas creates/uses a separate reference-image object for canvas-aligned tracing. It must never silently rasterize into a paint layer.
- A locked overlay passes drawing input through to the active tool. Unlock to manipulate the reference.
- Reuse Krita's reference-image model and storage paths where possible instead of implementing duplicate reference-image storage.

## 5. Orientation and responsive behavior

The app should not choose a layout from the physical device orientation alone. Use actual available window width/height in dp, system insets and windowing mode.

- **Auto:** choose Portrait mode when the usable window is narrow and tall; choose Landscape mode when it is wide enough to support the side rail and layer panel without crushing the canvas.
- **Portrait:** allow the user to explicitly keep the bottom-dock workspace.
- **Landscape:** allow the user to explicitly keep the side-rail workspace.
- **Tablet/desktop:** retain Krita's established docking behavior where appropriate.

The threshold must be determined by testing the real UI, not hard-coded from the phone's diagonal. A 430 dp-wide window should use Portrait mode. A landscape phone should use the landscape composition only when its actual usable width gives the canvas sufficient room.

On rotation or a window-size change:

- Preserve the document, selected layer, active tool, brush preset, color, zoom and canvas center.
- Move tools and panels into their corresponding mode without resetting their values.
- Do not duplicate a panel or leave it trapped off-screen.
- Animate layout transitions gently, but never delay drawing input.
- Keep system bars and gesture-navigation areas clear.

Store an optional user override for Auto/Portrait/Landscape. Default to Auto on phones, with upright Portrait mode selected automatically for the narrow target device.

## 6. Interaction model

| Interaction | Portrait mode | Landscape mode |
|---|---|---|
| Stylus tip | Draw with active tool | Draw with active tool |
| One finger while stylus is active | Navigate canvas | Navigate canvas |
| Two fingers | Pan and zoom | Pan and zoom |
| Two-finger twist | Rotate canvas, if enabled | Rotate canvas, if enabled |
| Tap current-tool icon / Tool Selector | Open the Tool Picker | Open tool picker or select from left rail |
| Tap a tool entry | Activate that tool | Activate that tool |
| Press and hold a tool entry | Open that tool's settings | Open that tool's settings |
| Tap Brush/Eraser Toggle | Swap Brush and Eraser | Swap Brush and Eraser |
| Tap Properties | Open active tool's quick properties | Open active tool's quick properties |
| Open Brush presets | Brush Properties/Brush Settings, not Tool Picker | Brush Properties/Brush Settings |
| Tap upper View shortcut | Open view actions / Reference Board | Open view actions / Reference Board |
| Tap Stabilizer shortcut | Open Brush Smoothing controls | Open Brush Smoothing controls |
| Tap Ruler shortcut | Open Canvas Aids / Assistants | Open Canvas Aids / Assistants |
| Open layers | Full-width layer sheet | Right dock or overlay drawer |
| Open color | Bottom color sheet | Floating color panel/popover |

Gestures must be discoverable and configurable. Do not make a critical operation available only through an undocumented gesture. Always provide visible controls as alternatives.

## 7. Component priorities

| Component | Priority | First implementation |
|---|---|---|
| Responsive workspace shell | P0 | Auto mode selection and preserve canvas state |
| Portrait main toolbar | P0 | Tool Selector, Brush/Eraser Toggle, Properties, Color, Undo/Redo, Layers and View actions |
| Portrait upper utility strip | P0 | View, Selection Area, Stabilizer, Shape, Ruler and Material/Resources shortcuts |
| Portrait layer sheet | P0 | Full-width layer list and selected-layer properties |
| Landscape reference layout | P0 | Left tool rail, central canvas, right layers and bottom bar |
| Top document bar | P0 | Document title/unsaved state and document menu |
| Color editor | P1 | Portrait sheet and landscape floating panel |
| Brush quick controls | P1 | Context-specific size, opacity, flow and stabilizer |
| Krita Quick Palette | P1 | Touch-adapted tagged presets, color history, zoom and canvas controls |
| Brush sensor Curve Editor | P1 | Touch-adapted cubic response curves and input sensor selection |
| Preset browser | P1 | Thumbnails, stroke preview, tags, search and favorites |
| Floating Reference Board | P1 | Movable/resizable multi-image window, opacity, Canvas Overview and Quick Eyedropper |
| Canvas Overlay references | P1 | Canvas-pinned/screen-pinned placement, opacity and interaction lock |
| Customization | P2 | Tool order, visibility, dock behavior and layout override |
| Tablet/desktop adaptation | P2 | Preserve established docking flexibility |

## 8. Accessibility and usability requirements

- Touch targets must be comfortably tappable in both layouts.
- Icons need clear active, inactive and disabled states.
- Frequently used actions should have labels or accessible descriptions.
- Do not depend on color alone to communicate state.
- Support system display scaling and font scaling without clipping controls.
- Keep sheets usable when a software keyboard appears.
- Ensure panels can be dismissed and reopened without losing the current tool or document state.
- Make destructive layer operations deliberate and undoable.
- Avoid placing frequently used actions in the very top corners on a tall phone; prioritize reachable bottom controls.

## 9. Implementation sequence

1. Measure actual Android window size, density and insets; fix screen compatibility declarations.
2. Implement Auto/Portrait/Landscape mode selection and a shared workspace state model.
3. Build the upright Portrait workspace first: document bar, upper utility strip, canvas, main toolbar, Tool Picker, Properties surface and full-width Layers sheet.
4. Route tool selection and Properties through Krita's existing tool manager and per-tool option-widget infrastructure.
5. Add the Color panel, Brush preset/settings browser and context-specific settings sheets for other tools.
6. Adapt the Reference Board and Canvas Overlay using the existing reference-image model.
7. Retain the supplied side-rail/right-layer composition as Landscape mode.
8. Add friendly preset aliases and purpose categories to the brush browser.
9. Validate rotation and window resizing without losing canvas position, selected layer, active tool or brush state.
10. Test stylus, finger navigation, one-handed access, keyboard appearance and panel transitions on the target phone.
11. Preserve and validate the existing tablet/desktop workspace.

## 10. Non-goals

- Do not copy ibisPaint branding, icons, proprietary assets or exact screen artwork.
- Do not replace Krita's canvas or painting engine to achieve these layouts.
- Do not force the landscape sidebars into a narrow portrait window.
- Do not permanently show a right-side layer panel in upright phone mode.
- Do not remove advanced Krita tools; group them and make them discoverable.
- Do not claim either layout is implemented until it has been built and tested on a device.

## Reference interpretation

- The first supplied screenshot informs compact floating brush controls and a prominent color-wheel panel.
- The second supplied screenshot defines **Landscape mode**: left vertical tool rail, wide central canvas, right-side layers and bottom quick-action bar.
- The upright Portrait mode uses the ibisPaint Main Toolbar pattern at the bottom (Brush/Eraser Toggle, Tool Selector, Properties, Color, Canvas Only, Undo, Redo, Layers and Back) plus a compact upper utility strip (View, Selection Area, Stabilizer, Shape, Ruler and Material/Resources). The canvas stays central; layers, color, brush presets and full settings appear in contextual sheets.

The result should feel familiar to someone who has used ibisPaint while remaining recognizably IllustrationS and retaining Krita's capabilities.
