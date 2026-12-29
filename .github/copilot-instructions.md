# Exam Q&A repository – agent rules

## Context
- Data Engineering diploma exam. The student is in the **"Intelligent data processing" profile (Faculty of ETI)**.
- Relevant question groups: general academic profile `K1–K20`, "Creating big data solutions" stream `ETI-S1–S9`, and "Intelligent data processing" profile `ETI-P1–P8`. Ignore the Faculty of ME questions (`FME-S*`, `FME-P*`).
- Studies span semesters I–VII. **VII is the last semester.**

## Repository map
- `I_semestr/`, `II_semestr/`, …, `VII_semestr/` – one folder per semester. Layout: `<sem>/<course>/<subfolders>/<files>` (PDF, PPTX, DOCX mostly). Course folders hold lectures, notes, labs, projects and past exams, and the material can be in Polish.
- `resources/` – extra source material (books, notes – **valid sources**) and helper assets (LaTeX templates/styles – not sources).
- `questions.pdf` – the original official question list.
- `questions.txt` – the same questions as plain text. Use this as the working source for question text and IDs (`K1.`, `ETI-S1.`, `ETI-P1.`, …). If the text looks garbled, check `questions.pdf`.
- `<name>_answers.tex` – each contributor's personal LaTeX document (e.g. `mariusz_answers.tex`): every question followed by its sources and answer. Answers may be empty and get filled over time.
- `name_answers.tex` – empty template for new personal files (`cp name_answers.tex <name>_answers.tex`). Never write answers into it. Keep its preamble and question list in sync with `answers.tex`.
- `answers.tex` – the shared, merged document. Same structure and preamble as the personal files.
- `<doc>.pdf` – compiled PDFs live in the root (committed).
- `build/` – shared directory for all other build artefacts (aux, log, toc, …; not in git). Never write them to the root (except the git-ignored `<doc>.synctex.gz` next to the PDF).
- `figures/` – all figures used in the answer documents (generated or extracted), named `q<ID>-<short-name>.<ext>`.

**Target document:** write answers into the contributor's own `<name>_answers.tex` ("the answers file" in the skills). If you don't know which contributor you are working for, ask. Edit the shared `answers.tex` only when explicitly asked to merge answers into it. See `README.md` for the contributor workflow.
- `scripts/` – figure-generating scripts (matplotlib), named `q<ID>-<short-name>.py`.

Some paths may not exist yet; create them only when needed.

## Hard rules
1. **Source grounding.** Facts written in normal (black) text must come from the semester materials or `resources/`. Anything else uses `\uncertain{…}` (red).
   - Black: content stated in the materials, faithful paraphrase, direct combination of statements from the materials.
   - Red: the agent's own knowledge, additions beyond the slides, inferred details, filled-in gaps, examples not in the materials, anything you are unsure was meant by the source.
   - If no source covers the question, the entire answer is red, and you must write that no material was found.
2. **Always cite.** Each answer gives the course and the presentation(s) it is based on. Add slide or page numbers when you can determine them.
3. **Student data is off-limits.** Skip files with student personal data: lists of students, grades, submissions, names or IDs, emails, attendance, and folders such as `students/`, `submissions/`, `grades/`, `oceny/`, `studenci/`. Do not read, quote, or cite them. If unsure, skip the file and mention it to the user.
4. **Sources are read-only.** Never modify, move, or delete anything in semester folders or the source files in `resources/`.
5. **Language:** answers are written in English, even when the materials are in another language. Translate faithfully, and a faithful translation stays black.
6. **Figures:** add a figure wherever it helps. Prefer recreating it in TikZ or matplotlib, and fall back to a cropped slide render. Every figure gets a caption that cites its source.
7. Do not invent references, slide numbers, or presentation names.
8. **Scenario questions get two answers.** A question with a "Scenario example" (currently K1–K10) is split into `<ID>.1` and `<ID>.2`, e.g. `K7.1` and `K7.2`.
   - `.1` is the general answer: theory, definitions, classification.
   - `.2` is the scenario answer: apply the theory to the given scenario, make the choice it asks for, and justify it.
   Each part has its own `\source{}{}`. Questions without a scenario have a single answer.
9. **Discussion sections.** Every answer and every answer part ends with a `discussion` environment, where contributors sign `\agree`, `\disagree` or `\remark` entries. Never delete or reword other people's entries. Add entries only when asked, signed with the contributor's name.

## Skills
- `answer-question` – answer one or more questions end-to-end.
- `extract-sources` – convert PDF/PPTX/DOCX to searchable text and find relevant slides.
- `create-figure` – recreate or extract figures and include them.
- `sync-questions` – sync `questions.txt` → answers file placeholders, report status.
- `verify-answer` – audit an answer against the sources and fix colouring and citations.
- `build-latex` – compile and fix an answers file (`<name>_answers.tex` or `answers.tex`).
