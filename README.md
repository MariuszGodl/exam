# Data Engineering diploma exam – Q&A

Shared repository with answers to the diploma exam questions ("Intelligent data processing" profile, Faculty of ETI), grounded in the course materials from semesters I–VII.

## Repository layout

| Path | What it is | Who edits it |
|------|-----------|--------------|
| `I_semestr/` … `VII_semestr/` | Course materials: `<semester>/<course>/<subfolders>/<files>` (PDF, PPTX, DOCX). | Add new materials only; never modify or delete existing files. |
| `resources/` | Extra sources (books, notes) and helper assets (LaTeX templates/styles). | Add only. |
| `questions.pdf` / `questions.txt` | Official question list / the same as plain text (the working copy). | Only when the official list changes. |
| `name_answers.tex` | **Template for personal documents**: empty skeleton with the current preamble. | Update when the preamble or question list changes. |
| `<name>_answers.tex` | **Your personal answers document**, e.g. `mariusz_answers.tex`. PDF: `<name>_answers.pdf`. | Only its owner. |
| `answers.tex` | **Shared, merged answers document.** PDF: `answers.pdf`. | Everyone, via merges (see below). |
| `figures/` | Figures used by all answer documents, named `q<ID>-<short-name>.<ext>`. | Everyone. |
| `scripts/` | Matplotlib scripts that generate figures, named `q<ID>-<short-name>.py`. | Everyone. |
| `build/` | Shared directory for build artefacts of all documents (`.aux`, `.log`, `.toc`, …). PDFs go to the root. | Generated; not in git. |
| `.github/` | Copilot agent instructions and skills. | Discuss changes first. |

## Where to put data

- **Course materials** go in the semester folder of the course: `<SEM>_semestr/<Course name>/<Lectures|Labs|Exams|Notes|...>/`. Keep the original file names.
- **Other sources** (books, articles, own notes) go in `resources/`.
- **No student personal data.** Do not commit lists of students, grades, submissions, emails, attendance, etc. (folders like `students/`, `grades/`, `oceny/`, `studenci/`).
- **Figures** go in `figures/`, their generating scripts in `scripts/`. Before adding a figure, check that the name isn't already taken; if it is and the figure differs, add your name as a suffix (`qK7-pipeline-mariusz.pdf`).

## Working with LaTeX

### Getting started

1. Copy the template to your own file and put your name in `\author{...}`:
   ```bash
   cp name_answers.tex <name>_answers.tex      # e.g. anna_answers.tex
   ```
2. Write your answers only in `<name>_answers.tex`.
3. Keep the preamble (packages and macros: `\question`, `\answerpart`, `\scenario`, `\source`, `\uncertain`, `uncertainblock`) identical to `answers.tex`, so answers can be copied between files without changes. If a new package or macro is needed, add it to `answers.tex`, `name_answers.tex` and every personal file in the same commit.

Conventions (question structure, citations, red text for unverified content, figures) are described in [.github/instructions/latex-answers.instructions.md](.github/instructions/latex-answers.instructions.md) and [.github/copilot-instructions.md](.github/copilot-instructions.md). In short:
- Answers are in English.
- Every answer has `\source{<course>}{<presentation(s), slides>}`.
- Anything not confirmed by the materials goes in `\uncertain{...}` (red).
- Scenario questions (K1–K10) have two parts: `<ID>.1` General and `<ID>.2` Scenario.
- Each question group (`\questiongroup{...}{...}`) starts on a new page, and every question starts on a new page.

### Discussion sections

Every answer, and every answer part for scenario questions, ends with a `discussion` block. Use it to review other people's answers:

```latex
\begin{discussion}
\agree{anna}{}                                   % green [AGREE]
\disagree{piotr}{Slide 12 says MLFQ has 3 queues, not 2.}  % orange [DISAGREE], also listed in the contents
\remark{mariusz}{Fixed per piotr: changed to 3 queues.}   % neutral remark
\end{discussion}
```

- Sign every entry with your name and don't edit or delete other people's entries.
- Disagreements show up in the table of contents, so open issues are easy to find.
- When you fix an answer because of a disagreement, add a `\remark` explaining the fix. Delete a `\disagree` only if the person who wrote it agrees.
- Discussion entries go in the shared `answers.tex` (and in personal files if you want feedback before merging). When merging, keep the existing discussion entries.

### Building

PDFs are written to the repository root (`answers.pdf`, `mariusz_answers.pdf`, …). All other compiled output (aux, log, toc, …) goes to the shared `build/` folder, named after the document so files don't clash. The only exception is `<doc>.synctex.gz`, which stays next to its PDF so editor SyncTeX works (it is git-ignored). This is configured in [.latexmkrc](.latexmkrc). The VS Code LaTeX Workshop extension uses the same setup through [.vscode/settings.json](.vscode/settings.json).

```bash
latexmk                      # builds answers.tex and every *_answers.tex (except the template)
latexmk <name>_answers.tex   # builds only your document
latexmk -c                   # removes aux files (keeps PDFs)
```

Without `latexmk`, run `pdflatex -output-directory=build <doc>.tex` twice, then move `build/<doc>.pdf` to the root.

Commit the `.tex` and the rebuilt `<doc>.pdf`. `build/` and `*.synctex.gz` are ignored by git.

### Merging into the shared `answers.tex`

1. Pull the latest changes.
2. Copy finished answers (the whole `\question{...}` / `\answerpart{...}` block) from your `<name>_answers.tex` into `answers.tex`, replacing the `% TODO: answer` placeholder.
3. If the question already has an answer in `answers.tex`, merge the content instead of overwriting it, and keep all `\source{}{}` lines.
4. Build `answers.tex`, check that it compiles, and commit `answers.tex` + `answers.pdf` in a separate commit (e.g. `merge: K3, ETI-P2 from mariusz`).

Do not reorder or delete questions in `answers.tex`. The order follows `questions.txt`.

## Using Copilot

The agent skills in `.github/skills/` (`answer-question`, `extract-sources`, `create-figure`, `sync-questions`, `verify-answer`, `build-latex`) write to your personal file. Tell the agent your name (e.g. "answer K5 in anna_answers.tex"). It edits `answers.tex` only when asked to merge.
