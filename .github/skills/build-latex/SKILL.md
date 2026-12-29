---
name: build-latex
description: "Compile an answers file (<name>_answers.tex or the shared answers.tex) to PDF, fix LaTeX errors, and check for missing figures, undefined references, and overfull boxes. Use after editing an answers file or when the build fails."
---
# Build LaTeX

`<doc>` below is the document being built, e.g. `mariusz_answers` or `answers`.

1. Build with `latexmk -interaction=nonstopmode -halt-on-error <doc>.tex`. `.latexmkrc` writes the PDF (and its `.synctex.gz`) to the root and all other output (aux, log, …) to the shared `build/`; never leave other build files in the root. If `latexmk` is unavailable, run `pdflatex -output-directory=build <doc>.tex` twice and move `build/<doc>.pdf` to the root. If the build fails on Unicode characters, use `-pdflua` or `-pdfxe`.
2. Read the errors from `build/<doc>.log`. Look for lines starting with `!`, `LaTeX Warning: Reference`, `File ... not found`, and `Overfull \hbox` wider than 20pt.
3. Fix only the cause of each error. Common causes are unescaped `_ % & #`, a missing figure file (regenerate it with `create-figure`), and a missing package.
4. If any matplotlib scripts in `scripts/` are newer than their outputs, re-run them first.
5. Keep build artefacts out of git: `.gitignore` ignores `build/` and `*.synctex.gz`; the root PDFs (`<doc>.pdf`) are committed.
6. Report whether the build succeeded, the page count, and any remaining warnings.
