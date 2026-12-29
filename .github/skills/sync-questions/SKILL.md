---
name: sync-questions
description: "Synchronise questions.txt with an answers file (<name>_answers.tex or the shared answers.tex): create it if missing, add placeholder sections for new questions, flag changed question text, and report answered/unanswered status. Use when questions.txt changes or to get a progress overview."
---
# Sync questions

1. **Parse `questions.txt`.**
   - Lines matching `^(K|ETI-S|ETI-P|FME-S|FME-P)\d+\.\s*` start a new question. Continuation lines belong to the previous question.
   - Lines like `^\d+\. Questions for …` are group headers.
   - Skip the `FME-*` groups (the student is in the ETI "Intelligent data processing" profile).
   - Text starting with `Scenario example:` or `Scenario examples:` is the scenario. Keep it separate from the question text.
2. **Create the answers file if it does not exist.** For a new contributor, copy the template `name_answers.tex` to `<name>_answers.tex` and fill in `\author{}`. When adding questions, also add them to `name_answers.tex`.
3. **Add missing questions.** For each question ID not found in the answers file (match on `\label{q:ID}`), insert a block in order using `\question`:
   - If the question has a scenario, use the two-part `\answerpart{ID.1}{General}` / `\answerpart{ID.2}{Scenario}` structure with `\scenario{}`.
   - Otherwise, use a single `\source{}{}` followed by `% TODO: answer`.
   - End every answer / answer part with an empty `\begin{discussion}` `\end{discussion}`. Start each new question group with `\questiongroup{}{}`.
   - Convert the text to be ASCII-safe for pdflatex: `“ ”` becomes ``` `` '' ```, `’` becomes `'`, `—` becomes `---`, and `∈` becomes `$\in$`.
4. **Flag changed questions.** If the text in `questions.txt` differs from the section title, update the title and report the change. Never remove existing answers.
5. **Report status.** Print a table of question number, status (empty, partial, or done), source count, and the number of `\disagree` entries. A question counts as partial when its `\source{}{}` is empty or most of its answer is red.
