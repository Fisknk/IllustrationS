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

### Contextual quick-options strip

Add a narrow row just below the top document bar and above the canvas. This corresponds to the small row of compact controls in the latest reference screenshot.

- The strip belongs to the **currently active tool**; its controls change when the active tool changes.
- Show around four to six high-frequency controls, with horizontal scrolling and a More button for the rest.
- Simple settings can be toggled or cycled directly. Multi-value settings open a small anchored popover.
- For the Brush tool, common entries include smoothing/stabilization mode, Snap to Assistants, assistant/ruler visibility, and symmetry/mirror.
- For Bézier Curve, show curve auto-smoothing and angle snapping.
- For Selection, show selection operation mode and quick feather/invert actions.
- For Transform, show the relevant transform mode and interpolation shortcut.
- Do not show brush-only options while another tool is active.
- More opens the complete settings for the active tool. The same settings are also available by pressing and holding that tool in the Tool Menu.
- Keep the strip collapsible so it can give the canvas more room.

The strip is a quick-access surface, not a replacement for full settings. Every available Krita feature should remain findable through tool settings, Canvas Aids, Color, Layers, Animation, Effects, Document or global search. Do not put all of Krita's options on this row.

## 2. Portrait mode — upright phone

**This is the default phone layout for a narrow, vertically held device.** It is intentionally different from the landscape layout: no permanent left and right sidebars.

### Top document bar

A compact top bar contains:

- Back/document navigation.
- Document name, with a clear unsaved-change indicator.
- Undo and redo.
- A menu for save, export, settings and less-used document actions.

Keep it to one compact row. Avoid placing numerous brush controls here; those belong near the bottom where they are easier to reach. In distraction-reduced mode, the bar can collapse while remaining easy to restore.

### Central canvas

The canvas fills nearly all space between the top bar and bottom tool dock.

- Do not reserve a permanent vertical tool rail or layer panel in this mode.
- Keep the canvas centered and preserve its zoom and pan when controls open or close.
- Pinch to zoom; two-finger drag to pan; optional two-finger twist to rotate.
- Provide visible fit-canvas and 100% zoom actions in a small canvas menu.
- Preserve stylus pressure, tilt, rotation and supported hardware-button behavior.
- When a stylus is active, fingers may default to canvas navigation; make finger drawing an explicit setting.
- Do not reduce the actual document resolution to match the phone display.

A small optional floating shortcut may expose the active foreground color or navigation tool, but it must be movable or dismissible and must not become a second permanent toolbar.

### Floating Reference Board

Provide a movable reference window over the canvas, inspired by the official ibisPaint Reference Window workflow. It is separate from the bottom Tool Menu and from the Layers sheet.

- Open it from View / Canvas Aids and a quick-access button.
- Drag its title bar to move it; drag a corner to resize it.
- Collapse it to a small handle, hide/show it without unloading images, or close it without deleting references.
- Support multiple reference images with thumbnails and previous/next navigation.
- Provide Reference mode (shows selected reference) and Canvas Overview mode (shows a reduced whole-canvas preview).
- Include a per-image **Image Opacity** slider, saturation control, fit/reset transform, rotate and flip.
- Long-press a point in the reference image to activate a loupe and Quick Eyedropper.
- Add **Place on Canvas** to show a reference as a separate canvas overlay, with adjustable opacity for tracing and comparison.
- Canvas overlays can be canvas-pinned (move/scale with document coordinates) or screen-pinned (stay in the viewport).
- Add an Interaction Lock so painting gestures pass through an overlay while locked; unlock to move/scale/rotate the image.
- Keep reference images separate from paint layers and do not include them in normal artwork export unless the user explicitly inserts one as a paint layer.

The reference board may be moved over any part of the canvas, but it must not block ordinary drawing when interaction is locked. See [REFERENCE_BOARD_DESIGN.md](REFERENCE_BOARD_DESIGN.md) for storage, color sampling and acceptance criteria.

### Bottom tool dock — primary portrait control surface

Use a compact dock attached to the bottom edge, above Android's navigation inset. This replaces the landscape side rail. The **brush-shaped button is the Tool Menu button**: it opens the tool picker; it is not a shortcut directly to brush presets.

**Tool Menu behavior**

- Tap the brush-shaped Tool Menu button to open a compact tool picker containing the available tool families (Brush, Eraser, Smudge/Blender, Color Sampler, Fill, Selection, Transform, Shape, Text and secondary tools).
- Tap a tool in the picker to activate that tool and close the picker.
- Press and hold a tool item to open that tool's settings. This should work consistently for Brush, Eraser, Fill, Selection, Transform, Shape, Text and other configurable tools.
- For Brush, its settings include the brush preset browser plus size, opacity, flow, stabilizer and pressure controls. For Fill, show fill-specific settings; for Selection, selection-specific settings; and so on.
- A long-press should open settings for the tool being held, not merely settings for whichever tool happened to be active previously.
- Keep a visible settings affordance in the picker as an accessible alternative to long-press. Do not make tool settings discoverable only through a hidden gesture.
- The active tool remains visibly indicated after the picker closes.

**Context row**

Show only controls relevant to the active tool. For Brush, provide a quick route to the current preset, size, opacity and foreground color; put flow, stabilizer and pressure controls in the expanded Brush settings. When Fill, Selection, Transform, Text or a shape tool is active, replace brush-only controls with that tool's relevant options.

**Other bottom actions**

Keep Layers, Color and other frequent actions as separate buttons. The Layers action opens the layer sheet; the Color action opens the color editor. Neither should be conflated with the Tool Menu.

The bottom dock may collapse to a slim handle or a smaller action row to provide more canvas space. It must be possible to restore it without relying on an undocumented gesture.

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

### Tool picker and per-tool settings

Keep tool selection separate from brush preset selection:

- Tapping the brush-shaped Tool Menu button opens the menu of tool families.
- Tapping a tool selects it.
- Pressing and holding a tool opens that tool's settings.
- The Brush tool's settings include brush presets and brush-specific parameters; they are not the general tool picker.
- Each other tool opens its own relevant options, using the same underlying Krita settings and behavior.
- Provide an explicit settings button as an alternative to long-press, and ensure long-press does not interfere with normal tap selection.

### Brush controls

Expose size, opacity and the active preset quickly. Put flow, stabilizer/smoothing, pressure curve and advanced dynamics in an expandable panel. These controls must update the same underlying Krita brush settings rather than introduce duplicate IllustrationS-only brush behavior.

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
- Quick Eyedropper samples a reference pixel with a loupe. Offer source-pixel and displayed-pixel sampling.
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
| Tap brush-shaped Tool Menu button | Open the tool picker | Open tool picker if using compact tool access |
| Tap a tool in picker/rail | Activate that tool | Activate that tool |
| Press and hold a tool | Open that tool's settings | Open that tool's settings |
| Open Brush presets | Brush settings/preset browser, not the general tool picker | Brush settings/preset browser |
| Open layers | Full-width layer sheet | Right dock or overlay drawer |
| Open color | Bottom color sheet | Floating color panel/popover |
| Browse presets | Tall/full-screen sheet | Wide floating or docked browser |

Gestures must be discoverable and configurable. Do not make a critical operation available only through an undocumented gesture. Always provide visible controls as alternatives.

## 7. Component priorities

| Component | Priority | First implementation |
|---|---|---|
| Responsive workspace shell | P0 | Auto mode selection and preserve canvas state |
| Portrait bottom tool dock | P0 | Context row plus scrollable primary-tool row |
| Portrait layer sheet | P0 | Full-width layer list and selected-layer properties |
| Landscape reference layout | P0 | Left tool rail, central canvas, right layers and bottom bar |
| Top document bar | P0 | Navigation, document state, undo/redo and menu |
| Color editor | P1 | Portrait sheet and landscape floating panel |
| Brush quick controls | P1 | Context-specific size, opacity, flow and stabilizer |
| Preset browser | P1 | Thumbnails, stroke preview, tags, search and favorites |\n| Floating Reference Board | P1 | Movable/resizable multi-image window, opacity, Canvas Overview and Quick Eyedropper |\n| Canvas Overlay references | P1 | Canvas-pinned/screen-pinned placement, opacity and interaction lock |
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
3. Build the upright Portrait workspace first: top bar, canvas, bottom Tool Menu button, tap-to-select tool picker, long-press per-tool settings and full-width layer sheet.
4. Add the shared color editor, Brush settings/preset browser and context-specific settings for other tools.
5. Retain and adapt the existing side-rail/right-layer composition as Landscape mode.
6. Add friendly preset aliases and purpose categories to the browser.
7. Validate rotation and window resizing without losing canvas position, selected layer or brush state.
8. Test stylus, finger navigation, one-handed access, keyboard appearance and panel transitions on the target phone.
9. Preserve and validate the existing tablet/desktop workspace.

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
- The upright Portrait mode is a separate adaptation for a narrow, tall phone: central canvas, compact top document bar, two-row bottom tool dock, and full-width contextual sheets for layers, color and presets.

The result should feel familiar to someone who has used ibisPaint while remaining recognizably IllustrationS and retaining Krita's capabilities.
