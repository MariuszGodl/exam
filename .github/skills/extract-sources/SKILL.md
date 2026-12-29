---
name: extract-sources
description: "Convert course materials (PDF, PPTX, DOCX) to searchable per-slide/per-page text and locate the presentations relevant to a topic. Use when searching semester folders or resources/ for content, slide numbers, or citations."
---
# Extract and search sources

## Text cache
Extract text into `.cache/text/<same relative path>.txt`, with one `=== slide N ===` or `=== page N ===` header for each slide or page so you can cite precise locations. Re-extract only when the source file is newer than its cache file.

| Format | Command |
|--------|---------|
| PDF  | `pdftotext -layout file.pdf -` (per page: `-f N -l N`) or Python `pypdf` / `pymupdf` |
| PPTX | Python `python-pptx`: iterate `prs.slides`, collect `shape.text_frame` text + notes |
| DOCX | Python `python-docx` (paragraphs + tables); page numbers are usually unavailable, so cite the section heading |
| PPT/DOC (legacy) | `libreoffice --headless --convert-to pdf` into `.cache/pdf/`, then treat as PDF |

Use the workspace `.venv`, and install missing packages there.

## Search
- Run `grep -ril` over `.cache/text/` with several keywords, including Polish or other original-language terms.
- Rank candidates by how many hits they have, then read the matching slides in full.
- Skip any path that looks like student data (see the sources instructions).

## Output to caller
List each source as `<Semester>/<Course>`, then the presentation file name, then slide or page numbers, then a short note on what it covers.
