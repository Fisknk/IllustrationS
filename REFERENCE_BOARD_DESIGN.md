# IllustrationS Reference Board & Canvas Reference Images

**Status: design proposal — not yet implemented.** This specification combines the useful reference-window workflow documented by ibisPaint with the existing reference-image infrastructure inherited from Krita. IllustrationS should extend that workflow with per-image opacity and direct canvas-overlay behavior, while keeping reference material separate from paint pixels.

## 1. What the documentation and source already provide

### ibisPaint workflow research

The official ibisPaint documentation describes a Reference Window with two modes:

- **Reference Mode:** display imported reference images inside the app.
- **Canvas Mode:** display the entire canvas at a reduced size.

The official guide also documents a draggable move bar, resizing from a window corner, a Quick Eyedropper activated by holding on the reference window, adding/removing multiple images, switching between them, resetting their transforms, and temporarily hiding the window from the main toolbar.

Relevant official documentation:

- [ibisPaint tutorial 37 - Display images to use as reference](https://ibispaint.com/lecture/index.jsp?lang=en&no=166)
- [ibisPaint View Menu details](https://ibispaint.com/lecture/index.jsp?lang=en&no=168)
- [ibisPaint Toolbar and Tool Selection](https://ibispaint.com/lecture/index.jsp?lang=en&no=4)
- [ibisPaint Select a color from the canvas or layer](https://ibispaint.com/lecture/index.jsp?no=15)
- [ibisPaint Stabilizer](https://ibispaint.com/lecture/index.jsp?no=50)
- [ibisPaint Bézier Curve drawing tool](https://ibispaint.com/lecture/index.jsp?no=108)
- [ibisPaint Settings window details](https://ibispaint.com/lecture/index.jsp?no=81)

The official Reference Window tutorial documents moving, resizing, switching reference images, Reference/Canvas modes and holding on the window to invoke Quick Eyedropper. The tutorial describes that eyedropper as acquiring a color from the canvas; it does not clearly specify every coordinate/sampling detail for both window modes. IllustrationS should make the sampling target explicit rather than silently guessing.

The official ibisPaint reference-window help does not describe a per-image opacity slider in that specific window workflow. IllustrationS should provide Image Opacity as an explicit extension, reusing Krita's existing per-reference opacity.

The wider ibisPaint interface research also informs IllustrationS: a distinct Brush/Eraser toggle, Tool Selector, Properties, Color, Fullscreen, Undo, Redo, Layer and Back buttons on the Main Toolbar; View, Selection Area, Stabilizer, Shape, Ruler and Material shortcuts in the upper utility row; and separate brush settings with quick size/opacity sliders. Its Stabilizer has shared or current-brush settings and Real Time/After modes. Those labels do not match Krita's native smoothing modes and must not be presented as native Krita options. The Bézier Curve tool is a drawing-tool mode, not a brush engine.

### Existing Krita reference-image infrastructure in this repository

The current IllustrationS source already contains a Reference Images tool and model:

- [ToolReferenceImages.cpp](https://github.com/Fisknk/IllustrationS/blob/main/plugins/tools/defaulttool/referenceimagestool/ToolReferenceImages.cpp) supports adding from file, pasting, creating from the current layer or visible canvas, managing multiple references, saving/loading reference-image collections, and transform actions.
- [ToolReferenceImagesWidget.cpp](https://github.com/Fisknk/IllustrationS/blob/main/plugins/tools/defaulttool/referenceimagestool/ToolReferenceImagesWidget.cpp) already exposes opacity and saturation sliders, keep-aspect-ratio, and embedded-versus-linked storage choices.
- [WdgToolOptions.ui](https://github.com/Fisknk/IllustrationS/blob/main/plugins/tools/defaulttool/referenceimagestool/WdgToolOptions.ui) defines the current reference-image options UI.
- [KisReferenceImage.cpp](https://github.com/Fisknk/IllustrationS/blob/main/libs/ui/KisReferenceImage.cpp) handles transforms, saturation, opacity persistence, image sampling and reference-image storage.
- [KisReferenceImage.h](https://github.com/Fisknk/IllustrationS/blob/main/libs/ui/KisReferenceImage.h) exposes `getPixel()`, image creation from files/clipboard/QImage, saturation and embed controls.
- [KisReferenceImagesLayer.h](https://github.com/Fisknk/IllustrationS/blob/main/libs/ui/flake/KisReferenceImagesLayer.h) and [KisReferenceImagesLayer.cpp](https://github.com/Fisknk/IllustrationS/blob/main/libs/ui/flake/KisReferenceImagesLayer.cpp) provide the document-side reference-image container.

This is important: IllustrationS should reuse and adapt these existing systems. It should not create a second unrelated reference-image object format or duplicate image storage code.

## 2. Two complementary reference workflows

Keep these as separate modes because they solve different tasks.

### A. Floating Reference Board — screen-pinned window

This is the ibisPaint-style floating window.

- Open/close it from View > Reference Board and a quick-access button.
- Display one selected reference image at a time, with thumbnails or previous/next navigation for multiple images.
- Drag its title/move bar to reposition it anywhere over the workspace.
- Resize it from a corner or edge.
- Collapse it to a small floating handle when not in use.
- Keep it above the canvas and workspace panels while open.
- Allow temporary hide/show without unloading the references.
- Store window position and size separately for Portrait and Landscape layouts.
- Provide a reset-window-position action.

The board itself is screen-pinned: it remains in the same screen location when the document canvas is panned or zoomed. The image inside it can be panned/zoomed independently for inspection.

### B. Canvas Overlay Reference — document-aligned image

This is for tracing, comparing proportions, matching poses, color blocking and checking details directly over the artwork.

- Show a reference image on top of the canvas with adjustable per-image opacity.
- Move, scale, rotate, crop and reset the image using the existing reference-image transform system.
- Use **Canvas-pinned** positioning so it remains aligned to document coordinates while the user zooms or pans the canvas.
- Allow a **Screen-pinned** option for an image that should stay at a fixed viewport position instead.
- Keep reference images on the separate reference-image layer/model, not as paint pixels.
- Do not include reference images in normal artwork export or flattening unless the user explicitly chooses an action such as "Insert as Paint Layer".
- Provide a clear toggle to show/hide all canvas reference overlays.

The user can move an image from the board into Canvas Overlay mode using an explicit action such as **Place on Canvas**. This avoids accidentally placing a reference in the artwork just by dragging the floating window.

## 3. Reference Board controls

The floating board should have a small title bar and contextual controls.

### Window controls

- Move bar / drag handle.
- Resize handle.
- Minimize/collapse.
- Pin/unpin window position.
- Hide/show.
- Close board without deleting imported references.
- Reset window position and size.

### Reference image controls

- Add/import image.
- Paste image from clipboard.
- Select from the document's existing reference images.
- Previous/next image.
- Thumbnail strip or image list.
- Remove current reference from the board (does not delete the source file).
- Reset image transform.
- Fit image to window.
- Actual-size / 100% view.
- Rotate and mirror for inspection.
- Crop for display (non-destructive).
- Place on Canvas / switch to Canvas Overlay mode.

### Image appearance

- **Image Opacity:** 0-100% per reference image. This is the main slider the user can lower when comparing or tracing over artwork.
- **Saturation:** 0-100% per image, using the existing Krita capability.
- **Window chrome opacity:** optional separate control for the board panel background. This must not be confused with image opacity.
- Optional grayscale preview toggle for value comparison.
- Keep-aspect-ratio enabled by default when resizing.

The UI should label the two opacity concepts clearly: "Image Opacity" affects the displayed reference pixels; "Window Opacity" affects only the board panel background.

## 4. Quick Eyedropper and reference sampling

ibisPaint documents a long-press on the Reference Window that activates Quick Eyedropper with a magnifier and acquires a color from the canvas. Its separate Eyedropper documentation also explains sampling the composited Canvas versus Current Layer. The help does not fully spell out the coordinate mapping when the floating window is in Reference Mode, so IllustrationS should define and test explicit sampling targets rather than assume the same behavior in every mode.

### IllustrationS sampling modes

1. **Reference Pixel (Reference Mode):** long-press the displayed reference image to sample the original image pixel at that position. This is the direct image-color-picking feature requested for IllustrationS. It uses the current reference image's pixel mapping and the existing KisReferenceImage::getPixel() API.
2. **Canvas Pixel (Canvas Overview):** map the touched point inside the miniature canvas to the corresponding document coordinate, then sample the composited canvas color at that position. This follows the documented purpose of ibisPaint's Canvas Mode Quick Eyedropper.
3. **Displayed Overlay Pixel (optional advanced mode):** sample the visible result after the reference opacity and overlay presentation are applied. This is useful when matching the blended appearance, but it is an IllustrationS extension and should not replace source-pixel sampling.

### Interaction

1. Press and hold on the image/overview inside the Reference Board.
2. Show a loupe around the sampled point and a foreground-color preview.
3. Label the target clearly: Reference Pixel or Canvas Pixel.
4. Release to assign the color to the foreground color and add it to recent colors.
5. Cancel with a second-finger tap or a clear on-screen cancel affordance; do not require the user to change the active drawing tool.

Do not accidentally sample the document underneath a Reference Mode image or the source image when Canvas Overview is active. The current mode and sampled target must be apparent.

Krita's existing KisReferenceImage::getPixel() provides a source-level starting point for sampling image pixels. The mobile UI still needs to connect this to the foreground color system and add the touch loupe. Sampling the composited canvas in Canvas Overview should reuse Krita's existing canvas color-sampling action/path, not paint-device reads added directly to the UI.

## 5. Canvas Mode / artwork overview

Add a second Reference Board display mode inspired by ibisPaint Canvas Mode:

- Show a reduced preview of the entire current canvas.
- Mark the current viewport rectangle.
- Allow a tap on the overview to recenter the canvas viewport.
- Keep this as a navigation preview, not an editable image.
- Hide it when the board is in Reference Mode.

This is a view aid and must not create a duplicate paint layer or consume a second full-resolution copy of the document.

## 6. Portrait and Landscape placement

### Portrait (upright phone)

- Open the board as a movable floating card over the canvas.
- Default its initial position to a corner that does not cover the active drawing focus.
- Keep the move handle and resize handle easy to grab.
- Support collapse to a small edge tab.
- Keep the image-opacity slider and eyedropper action available from the board's compact toolbar.
- When a reference is used for tracing, Canvas Overlay mode can cover part of the canvas with low opacity.
- Do not permanently reserve screen width or height for the board.

### Landscape

- Allow the board to float over the canvas or snap to a side edge as a compact reference panel.
- Preserve the ability to resize and move it freely.
- The board can remain visible next to the landscape right-side layer panel when there is sufficient room.

The ibisPaint manual describes its Floating Layer Window as a tablet/PC feature, not a phone feature. IllustrationS should therefore use a full-width Layers sheet in Portrait mode and retain a docked/right-side panel in Landscape mode when the window is wide enough. The Reference Board is a separate feature and remains movable in both phone orientations.

### Tablet / desktop

- Keep the same feature model.
- Permit docking the board as a panel if desired, while retaining floating-window behavior.

## 7. Input and conflict handling

- A tap on the board's title bar selects/moves the board, not the active drawing tool.
- A long press inside the image starts reference color sampling.
- An explicit Move/Arrange toggle makes image transform gestures available without accidentally sampling.
- In Canvas Overlay mode, add an **Interaction Lock**:
  - Locked: pointer/stylus strokes pass through to the active drawing tool; reference cannot be moved.
  - Unlocked: touch gestures select/move/scale/rotate the reference image.
- Never allow a normal brush stroke to accidentally move the reference.
- The reference board must not steal stylus pressure or alter the selected paint tool.
- Provide an undoable reset/transform action where the underlying reference-image model supports it.

## 8. Storage and document behavior

Reuse the existing choices:

- **Embed in .KRA:** reference image data travels with the IllustrationS/Krita document.
- **Link to file:** store a reference to the external image when it is available.
- Support paste, create from current layer, and create from visible canvas.
- Keep a board-level recent reference list, but do not silently embed every image into every document.
- Make missing linked files visible and offer relink.
- Warn when very large images may consume substantial RAM; use a scaled preview for display and retain the original only as needed for accurate sampling/export.
- Do not create multiple redundant full-size copies just to show the same reference in both the floating board and the canvas overlay.

## 9. Implementation plan

1. Audit and test the inherited Reference Images tool on Android before building anything new.
2. Expose existing import, paste, opacity, saturation, transform and embed/link functionality in a phone-friendly sheet.
3. Build the floating Reference Board window with move/resize/collapse/show/hide and multiple-image navigation.
4. Connect Quick Eyedropper to `KisReferenceImage::getPixel()`, a loupe and the foreground color picker.
5. Add Canvas Mode with a reduced canvas preview and viewport rectangle.
6. Add Place on Canvas and Canvas Overlay mode using the existing reference-image layer/model.
7. Add screen-pinned versus canvas-pinned positioning and interaction lock.
8. Validate memory use with large reference images on the 4 GB target phone.
9. Test saving/reopening documents with embedded and linked references, and verify references remain separate from ordinary paint layers.

## 10. Acceptance criteria

- A user can open the Reference Board without leaving the canvas.
- They can move, resize, collapse, hide and restore it.
- They can import several references and switch between them.
- They can change each reference image's opacity and saturation.
- In Reference Mode, they can long-press a reference to sample its original source pixel with a loupe.
- In Canvas Overview, they can long-press the mini canvas to sample the corresponding composited canvas color.
- An optional displayed-overlay sampling mode is clearly identified as an IllustrationS extension.
- They can show the full-canvas overview and use it to navigate.
- They can place a reference over the document, lower its opacity, and trace/compare without painting into the reference.
- They can lock the overlay so drawing strokes pass through to the canvas.
- They can save/reopen with embedded references or relink external references.
- Normal artwork export does not unexpectedly include reference material.
- The same references and current selection survive switching Portrait/Landscape workspaces.
- The board's reference sampling target changes explicitly with Reference Mode versus Canvas Overview.

## 11. Reference links

- [ibisPaint: Reference Window tutorial](https://ibispaint.com/lecture/index.jsp?lang=en&no=166)
- [ibisPaint: View Menu](https://ibispaint.com/lecture/index.jsp?lang=en&no=168)
- [ibisPaint: Toolbar and Tool Selection](https://ibispaint.com/lecture/index.jsp?lang=en&no=4)
- [ibisPaint: Quick Eyedropper](https://ibispaint.com/lecture/index.jsp?no=15)
- [ibisPaint: Stabilizer](https://ibispaint.com/lecture/index.jsp?no=50)
- [IllustrationS: reference-image tool options source](https://github.com/Fisknk/IllustrationS/blob/main/plugins/tools/defaulttool/referenceimagestool/ToolReferenceImagesWidget.cpp)
- [IllustrationS: reference-image model source](https://github.com/Fisknk/IllustrationS/blob/main/libs/ui/KisReferenceImage.cpp)

This is a feature plan, not a claim that the floating board or Quick Eyedropper UI has already been implemented.
