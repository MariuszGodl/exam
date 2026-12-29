---
description: "Structure and conventions for the LaTeX answers documents. Use when editing <name>_answers.tex, answers.tex or any .tex file."
applyTo: "**/*.tex"
---
# LaTeX answers conventions

## Macros (defined in the preamble of `answers.tex` and every `<name>_answers.tex` – reuse them, don't redefine; keep the preambles identical so answers can be copied between files; new personal files start from the template `name_answers.tex`)
- `\question{ID}{text}` – starts a new page and a section, adds a TOC entry, and sets the label `q:ID`.
- `\answerpart{ID.n}{General|Scenario}` – starts a sub-answer for scenario questions.
- `\scenario{text}` – a boxed copy of the scenario text from `questions.txt`.
- `\source{<Sem>/<Course>}{<presentation(s)>}` – the citation line; it also prints the `Answer:` label, so the answer text follows it directly.
- `\uncertain{…}` and `uncertainblock` – red text.
- `\questiongroup{heading}{TOC entry}` – starts a question group (`1. Questions for …`) on a new page; the group's first question stays on that page.
- `discussion` environment – closes every answer and every answer part. Entries:
  - `\agree{<name>}{<optional comment>}` – green `[AGREE]`.
  - `\disagree{<name>}{<reason>}` – orange `[DISAGREE]`, also listed in the table of contents.
  - `\remark{<name>}{<text>}` – neutral comment or question.

## Question without a scenario
```latex
\question{ETI-P3}{<exact question text>}
\source{VI\_semestr/<Course>}{<presentation file> (slides 4--7); <second presentation> (p.~3)}
<answer; \uncertain{red parts}>
\begin{discussion}
\end{discussion}
```

## Question with a scenario (split into .1 General / .2 Scenario)
```latex
\question{K7}{<exact question text, without the scenario>}
\answerpart{K7.1}{General}
\source{...}{...}
<theory answer>
\begin{discussion}
\end{discussion}
\answerpart{K7.2}{Scenario}
\scenario{<scenario text from questions.txt>}
\source{...}{...}
<application of the theory to the scenario, including the requested choice and its justification>
\begin{discussion}
\end{discussion}
```

## Figures
```latex
\begin{figure}[h]
  \centering
  \input{figures/qK7-pipeline.tex} % or \includegraphics[width=.7\linewidth]{qK7-pipeline.pdf}
  \caption{<description>. Based on: <Course>, <presentation>, slide 5.}
  \label{fig:qK7-pipeline}
\end{figure}
```

## Rules
- Use the `% TODO: answer` placeholder when the answer is not written yet. Never delete questions.
- Keep the question order and grouping (`\questiongroup` per question group) from `questions.txt`. Leave out FME questions.
- Every answer / answer part ends with a `discussion` environment, even when empty. Never delete or rewrite other people's discussion entries. Agents add entries only when asked, signed with the contributor's name. When an answer is changed because of a `\disagree`, add a `\remark` saying what was changed instead of deleting the disagreement.
- Name figures `q<ID>-<name>`, for example `qK7-churn-pipeline.tex` or `qETI-P6-dropout.pdf`.
- When the answer draws on several courses, write `\source{...}` once for each course.
- If no source was found, use `\source{\uncertain{none found}}{\uncertain{none found}}` and put the whole answer in `uncertainblock`.
- Use `\uncertain{}` for inline spans and `uncertainblock` for whole paragraphs or lists. Don't overuse red: faithful paraphrase stays black.
- Escape special characters (`% & _ # $`) in file names and text.
- Keep each question self-contained.
- Keep the source ASCII-safe for pdflatex: use ``` ``…'' ``` for quotes, `---` for dashes, and `$\in$` for math symbols.
