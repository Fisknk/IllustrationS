# IllustrationS Style Tool Guide

This guide maps inherited Krita resources and tools to the clean, warm, cel-shaded anime rendering direction being explored for IllustrationS. The reference look combines hard-edged color shapes, selective soft shading, shaped highlights, colored linework, and small hatching or texture accents.

This is a source-based inventory, not a claim that a dedicated IllustrationS style workspace already exists.

## A practical rendering workflow

1. **Flat colors and clean edges** — block in base colors with an opaque round brush or shape-fill tool. Keep silhouettes and large color areas readable.
2. **Linework** — use a fine liner, precision ink, or G-pen preset. Try a dark hue sampled from nearby colors instead of using pure black for every contour.
3. **Hard cel shadows** — paint clear shadow shapes on a separate layer. Multiply is a useful starting point; a normal opaque shadow layer gives more direct color control.
4. **Soft shading** — add a restrained airbrush pass for blush and gentle light transitions. Blend only selected edges; do not soften every cel-shadow boundary.
5. **Highlights** — paint hair and skin highlights as deliberate opaque shapes. Add smaller detail marks for shine and eye accents.
6. **Texture accents** — add sparse hatching, screentone, freckles, or hair texture where they support form.
7. **Color finishing** — use Color Balance, HSV Adjustment, or Gradient Map to unify the palette. Apply blur selectively rather than blurring the whole image.

## Purpose-oriented preset groups

IllustrationS adds these preset tags so related brushes are easier to find:

| Resource tag | Best use |
|---|---|
| IllustrationS - Flat Color & Linework | Opaque base shapes, clean contours, fine details |
| IllustrationS - Soft Shading | Blush, soft transitions, controlled blending |
| IllustrationS - Highlights & Details | Sharp accents, glazes, shine and small marks |
| IllustrationS - Hatching & Screentones | Crosshatching, manga tone and graphic texture |
| IllustrationS - Texture & Accents | Hair texture, grain, particles and decorative marks |

These groups intentionally overlap. A detail brush can be useful for both linework and highlights.

## Suggested user-facing preset names

The names below are display-name proposals. Existing preset filenames and internal resource identities should remain stable. A future preset-chooser update should show the friendly name prominently and keep the original resource name available in details or a tooltip.

| Existing preset resource | Proposed display name | Purpose |
|---|---|---|
| b)_Basic-1.kpp | **Hard Round - Flat Color** | Solid base colors and clean-edged shadow shapes |
| b)_Basic-5_Size_default.kpp | **Hard Round - Pressure Size** | General opaque drawing and controlled shape work |
| b)_Basic-6_Details.kpp | **Hard Round - Fine Details** | Small accents and crisp edges |
| b)_Airbrush_Soft.kpp | **Soft Airbrush - Blush & Light** | Soft skin shading and gentle color transitions |
| d)_Ink-1_Precision.kpp | **Precision Ink - Clean Contours** | Controlled, crisp outlines |
| d)_Ink-2_Fineliner.kpp | **Fine Liner - Thin Details** | Small facial features and narrow linework |
| d)_Ink-3_Gpen.kpp | **G-Pen - Tapered Linework** | Expressive line weight and tapered strokes |
| d)_Ink-4_Pen_Rough.kpp | **Rough Ink - Textured Contours** | Less uniform, hand-drawn edges |
| d)_Ink-7_Brush_Rough.kpp | **Rough Ink Brush** | Broad textured inking |
| e)_Marker_Chisel_Smooth.kpp | **Chisel Marker - Opaque Shapes** | Broad, graphic color and highlight shapes |
| e)_Marker_Details.kpp | **Marker - Detail Accents** | Small opaque marks and highlights |
| k)_Blender_Basic.kpp | **Color Blender - Basic** | Blend adjacent painted colors |
| k)_Blender_Blur.kpp | **Color Blender - Soft Blur** | Soften selected transitions |
| k)_Blender_Textured_Soft.kpp | **Color Blender - Textured Soft** | Blend while retaining some surface texture |
| c)_Pencil-6_Quick_Shade.kpp | **Pencil - Quick Shading** | Sketch-like shade and hatch accents |
| y)_Screentones_Regular.kpp | **Screentone - Regular Dots** | Graphic dot tone |
| y)_Screentone_Pressure.kpp | **Screentone - Pressure Controlled** | Vary tone with stylus pressure |
| y)_Screentone_Moire.kpp | **Screentone - Moire Pattern** | Deliberate patterned tone effects |
| y)_Texture_Hair.kpp | **Texture - Hair Strokes** | Directional hair-like texture accents |
| y)_Texture_Crackles.kpp | **Texture - Fine Crackle** | Small irregular surface texture |
| z)_Stamp_Sparkles.kpp | **Stamp - Sparkles** | Decorative shine accents |
| z)_Stamp_Bokeh.kpp | **Stamp - Bokeh Lights** | Soft decorative light shapes |
| z)_Stamp_Shoujo_Bubbles.kpp | **Stamp - Decorative Bubbles** | Manga-style decorative accents |
| l)_Adjust_Dodge.kpp | **Filter Brush - Dodge Highlights** | Brush-applied lightening effect |
| l)_Adjust_Lighten.kpp | **Filter Brush - Lighten** | Local lightening effect |

These labels describe intended roles. They should be checked against actual preset thumbnails and stroke previews before being finalized in the application.

## Existing source features

### Brush engines and preset families

| Source feature | Source location | Contribution |
|---|---|---|
| Basic paint brush | plugins/paintops/defaultpaintops/ | Opaque strokes, linework and graphic shapes |
| Color Smudge paint engine | plugins/paintops/colorsmudge/ | Smearing and paint-to-paint blending |
| Hatching paint engine | plugins/paintops/hatching/ | Angle-controlled hatching and crosshatching |
| Filter paint engine | plugins/paintops/filterop/ | Apply supported filters through a brush stroke |
| Round Marker | plugins/paintops/roundmarker/ | Marker-like opaque drawing |
| Sketch, Hairy, Spray and Particle engines | plugins/paintops/sketch/, hairy/, spray/, particle/ | Additional expressive and textured marks |

### Patterns and screentones

The source includes pattern resources relevant to graphic anime rendering:

- 09_drawed_crosshatched.png and 09b_drawed-CrossedLines.png — crosshatched and crossed-line textures.
- 10_drawed_dotted.png — dotted texture.
- 23-dynamic-screentone-A.png, 24-dynamic-screentone-B.png and 25-dynamic-screentone-C.png — dynamic screentone patterns.
- Abstract_lines.png and Maze_lines.png — additional line-based patterns.

Pattern directory: krita/data/patterns/.

The dedicated Screentone generator is in plugins/generators/screentone/. The Halftone filter is in plugins/filters/halftone/ and supports intensity, independent-channel and alpha modes. These are separate tools, not interchangeable brush presets.

### Color and finishing tools

- Color Balance: plugins/filters/colorsfilters/kis_color_balance_filter.cpp
- HSV Adjustment: plugins/filters/colorsfilters/kis_hsv_adjustment_filter.cpp
- Gradient Map: plugins/filters/gradientmap/
- Gaussian Blur: plugins/filters/blur/kis_gaussian_blur_filter.cpp
- Halftone: plugins/filters/halftone/
- Layer styles and filter masks: libs/image/layerstyles/ and libs/image/kis_filter_mask.cpp

The Gaussian Blur implementation advertises support for adjustment layers, so it can be used non-destructively in supported workflows. Use expensive effects selectively on a phone.

### Blend modes

Layer and paint blending are backed by Krita's composite-operation system in libs/pigment/, with the layer blend-mode model in libs/ui/kis_composite_ops_model.cc. A style-oriented interface should make commonly useful modes easier to find:

- **Multiply:** shadow and tint layers.
- **Screen / Add:** luminous accents.
- **Overlay / Soft Light:** color and contrast shaping.
- **Normal:** hard cel shadows and opaque highlights.

The final labels and available modes should be read from the active color-space/composite-op registry at runtime rather than hard-coded as if every color space supported every operation.

## What still needs to be built

The tag collections improve discovery, but they do not yet rename each brush tile in the preset chooser. The next UI step is a safe alias layer:

- Show the friendly name as the primary label.
- Keep the original resource name visible in details.
- Identify the brush's role with a short description such as "hard opaque edge", "soft blush", or "crosshatch".
- Show a stroke preview and a small example of its intended use.
- Allow users to favorite, hide and reorder presets without changing the original resource.
- Make all categories and controls usable on a narrow phone display.

Do not rename underlying preset files, resource checksums, brush-engine IDs, or saved-document references merely to improve presentation.
