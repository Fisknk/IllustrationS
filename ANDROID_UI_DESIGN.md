# IllustrationS Android Phone Interface Plan

**Status: design proposal — not yet implemented.**

This document translates the supplied ibisPaint screenshots into an IllustrationS interface plan. The screenshots are references for layout and interaction patterns, not assets to copy. IllustrationS keeps Krita's painting engine, document model, brush system and editing capabilities; this plan changes how the tools are presented on a phone.

The target is a portrait phone with an estimated logical width of about 430 dp. The runtime must measure the actual Android window size and density rather than hard-code that estimate.

## 1. Design direction

The phone workspace should borrow the useful structure visible in the references:

- A narrow, icon-first vertical tool rail on the left.
- A large central canvas with minimal permanent obstruction.
- A layer panel that can appear along the right side.
- A compact bottom quick-action bar.
- Floating or popover controls for brush size, opacity and color.
- A color editor with a wheel, square/value area, sliders and saved swatches.

The goal is **canvas first, controls one tap away**. Do not shrink Krita's desktop dockers until they fit. Reorganize them into a small set of phone-friendly surfaces.

Visual character: clean neutral panels, compact icons with clear active states, readable labels when a panel is expanded, and enough contrast to distinguish controls from the artwork. Avoid permanently floating windows that obscure the drawing.

## 2. Portrait workspace layout

### Top app bar

A compact top bar holds document-level actions:

- Back/document navigation.
- Current document name and unsaved-change indicator.
- Undo and redo.
- Overflow menu for save, export, settings and less-used commands.

The bar should remain compact. The canvas can enter an optional distraction-reduced mode that hides nonessential chrome, while leaving a clear way to restore it.

### Left vertical tool rail

Use a narrow vertical rail with icons and touch-friendly hit areas. It should be scrollable or grouped rather than trying to show every Krita tool at once.

Initial primary tools:

1. Brush.
2. Eraser.
3. Color sampler.
4. Fill.
5. Selection.
6. Transform.
7. Text.
8. Shape tools.
9. Assistant/reference tools.
10. Hand/canvas navigation.

Related tools should live in long-press or expandable groups. The active tool must be visually obvious. A short label or tooltip should appear when a tool is selected, without permanently taking width from the canvas.

The rail must not force the user to scroll through a huge desktop-style toolbox. The most common tools are always visible; secondary tools are grouped.

### Central canvas

The canvas receives the remaining width and height. It is the dominant surface.

- Keep the drawing centered and preserve accurate zoom/pan behavior.
- Pinch to zoom; two-finger drag to pan; optional two-finger twist to rotate.
- Do not let opening a panel unexpectedly resize or move the document unless the user chooses a docked layout.
- Preserve stylus pressure, tilt, rotation and supported hardware-button behavior.
- Finger input should default to navigation when a stylus is being used; provide a clear setting for finger drawing.
- Provide fit-canvas and 100% zoom actions.
- Do not lower the actual artwork resolution to match the phone display.

### Bottom quick-action bar

A compact bottom bar provides frequent context-sensitive actions:

- Active brush/preset shortcut.
- Brush size and opacity shortcut.
- Foreground color swatch, opening the color editor.
- Color history or palette shortcut.
- Layer-panel toggle.
- Optional undo/redo shortcuts when the top bar is hidden.

The bar should adapt to the active tool. For example, the Fill tool can expose tolerance and reference-layer options instead of brush size. Avoid showing controls that do not apply to the current tool.

### Right-side layer panel

The supplied reference keeps layers on the right. On a 430 dp phone, a permanently docked layer panel would consume too much canvas width, so the default phone behavior should be a **right-side overlay drawer**.

The drawer should contain:

- Layer thumbnail and name.
- Visibility toggle.
- Lock state.
- Opacity and blend mode.
- Selected-layer highlight.
- Add layer, group, duplicate and delete actions.
- A compact layer-type or properties tab when relevant.

Keep the layer list itself simple. Show advanced layer properties in a secondary panel or expandable section. The drawer should be resizable where practical and dismissible with a swipe or a clear close action.

In landscape or on larger windows, the layer drawer may become a persistent docked panel if enough canvas width remains.

## 3. Floating controls and popovers

The first reference shows compact floating controls and a prominent color editor. IllustrationS should use those as contextual surfaces, not as permanent windows.

### Brush quick controls

Tapping the brush controls opens a small anchored popover or bottom sheet with:

- Size.
- Opacity.
- Flow.
- Stabilizer/smoothing.
- Pressure toggle or pressure curve entry when supported.

The most frequently adjusted one or two values can remain on the bottom bar. Advanced dynamics belong in the full brush editor.

### Color editor

Tapping the foreground swatch opens a color panel with:

- Hue wheel.
- Saturation/value or equivalent square.
- Foreground/background color swap.
- Recent colors.
- Palette swatches.
- Numeric color controls and sliders in an expandable area.

The color editor should not permanently occupy the left side of the canvas. Make it a floating panel or bottom sheet that can be dismissed quickly.

### Brush preset browser

The preset browser should be a bottom sheet or full-height panel, depending on window size.

- Show stroke previews and preset thumbnails.
- Display IllustrationS purpose tags: Flat Color & Linework, Soft Shading, Highlights & Details, Hatching & Screentones, and Texture & Accents.
- Show friendly display aliases first while retaining original Krita preset identity in details.
- Provide search, favorites and recently used presets.
- Expose brush settings without making the user navigate through many desktop tabs.

## 4. Interaction model

| Interaction | Default behavior |
|---|---|
| Stylus tip | Draw with the active tool |
| One finger on canvas while stylus is active | Navigate canvas |
| Two fingers | Pan and zoom |
| Two-finger twist | Rotate canvas, if enabled |
| Tap left tool | Select tool |
| Long-press grouped tool | Open related tools |
| Tap foreground color | Open color editor |
| Tap brush shortcut | Open preset browser |
| Tap layer toggle | Open right-side layer drawer |
| Swipe drawer toward edge | Dismiss drawer |

Gestures must be discoverable and configurable. Do not make a critical operation available only through an undocumented gesture. Provide a visible hand/navigation tool and reset-view action as alternatives.

## 5. Layout adaptation

Use Android's actual window size in dp and available window insets, not the phone's marketing diagonal or a fixed pixel resolution.

### Compact portrait window

- Left icon rail remains visible.
- Canvas occupies the center.
- Right layer panel overlays the canvas when opened.
- Bottom bar provides the most important context actions.
- Color, brush settings and preset selection use floating sheets.

### Landscape phone window

- Keep the left tool rail.
- Use the extra horizontal space for a docked or wider layer panel when the remaining canvas is still usable.
- Keep brush and color controls contextual.
- Avoid simply stretching the portrait layout.

### Tablet, desktop and resizable windows

- Retain Krita's established docking behavior where appropriate.
- Allow layer and tool panels to dock persistently.
- Reuse the same tools and document systems; only the presentation changes.

Do not force phone-specific layout rules onto tablet or desktop users.

## 6. Component priorities

| Component | Priority | First implementation |
|---|---|---|
| Phone workspace shell | P0 | Top bar, left tool rail, canvas and bottom bar |
| Tool grouping and active states | P0 | Primary tools always visible, secondary tools grouped |
| Layer drawer | P0 | Right overlay with visibility, selection and basic actions |
| Color editor | P1 | Wheel, value area, recent colors and swatches |
| Brush quick controls | P1 | Size, opacity, flow and stabilizer |
| Preset browser | P1 | Thumbnails, stroke preview, tags, search and favorites |
| Contextual tool options | P1 | Bottom sheet changes with active tool |
| Customizable layout | P2 | Reorder/hide tools and choose docked/overlay behavior |
| Tablet/desktop adaptation | P2 | Keep existing docking flexibility |

## 7. Accessibility and usability requirements

- Touch targets must be comfortably tappable.
- Icons need clear active, inactive and disabled states.
- Frequently used actions should have labels or accessible descriptions.
- Do not depend on color alone to communicate state.
- Support system display scaling and font scaling without clipping controls.
- Keep the canvas usable when a software keyboard appears.
- Ensure panels can be dismissed and reopened without losing the current tool or document state.
- Make destructive layer operations deliberate and provide undo.

## 8. Implementation sequence

1. Measure actual Android window size, density and insets; fix screen compatibility declarations.
2. Build the phone workspace shell around the existing canvas widget.
3. Add the left tool rail and group secondary tools.
4. Implement the right overlay layer drawer.
5. Add the bottom context bar and tool-specific option sheets.
6. Add the color editor and brush quick controls.
7. Adapt the preset chooser with friendly aliases and purpose categories.
8. Test portrait, landscape, stylus, finger navigation, keyboard appearance and panel transitions on the target phone.
9. Preserve and validate the existing tablet/desktop workspace.

## 9. Non-goals

- Do not copy ibisPaint branding, icons, proprietary assets or exact screen artwork.
- Do not replace Krita's canvas or painting engine to achieve this layout.
- Do not permanently reserve both left and right sidebars on a narrow phone screen.
- Do not remove advanced Krita tools; group them and make them discoverable.
- Do not claim the interface is implemented until it has been built and tested on a phone.

## Reference interpretation

- The first supplied screenshot informs the compact floating brush controls and color-wheel panel.
- The second supplied screenshot informs the left vertical tool rail, central canvas, right-side layers and bottom quick-action bar.

The result should feel familiar to someone who has used ibisPaint while remaining recognizably IllustrationS and retaining Krita's capabilities.
