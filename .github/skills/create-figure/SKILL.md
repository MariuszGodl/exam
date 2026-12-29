---
name: create-figure
description: "Create figures for the answers files (<name>_answers.tex, answers.tex): recreate diagrams/plots in TikZ or matplotlib (preferred), or render/crop a slide from a PDF/PPTX as fallback. Use when an answer needs a diagram, chart, schema, or slide image."
---
# Create figure

Preference order:
1. **TikZ.** Use it for diagrams, flowcharts, block schemes, trees, and graphs. Save as `figures/q<ID>-<name>.tex` and include with `\input{}`.
2. **matplotlib.** Use it for plots and function graphs. Save the script as `scripts/q<ID>-<name>.py`, which writes `figures/q<ID>-<name>.pdf`, and include with `\includegraphics`.
3. **Slide render.** Use this as a fallback for photos, complex images, or anything impractical to redraw:
   - PDF: `pdftoppm -f N -l N -r 200 -png file.pdf figures/q<ID>-<name>`
   - PPTX: convert to PDF with `libreoffice --headless --convert-to pdf --outdir .cache/pdf/`, then render it as a PDF.
   - Crop to the relevant region with Pillow or `convert -crop`.

## Rules
- The recreated figure must match the source content. Anything added that is not in the source goes in the caption as `\uncertain{}`, or is drawn in red.
- Every caption cites its source: course, presentation, and slide.
- Never include student data in figures.
- Run `build-latex` afterwards and view the rendered figure to check it.
