---
name: answer-question
description: "Answer exam questions from questions.txt using only the semester materials and resources/, writing into the contributor's <name>_answers.tex with course and presentation citations, red text for uncertain content, and figures. Use when asked to answer, fill, or write question N or a range of questions."
---
# Answer question workflow

1. **Read the question.** Get the exact text and ID (e.g. `K7`, `ETI-P3`) from `questions.txt`. If the question is missing from the contributor's `<name>_answers.tex`, run the `sync-questions` skill first.
2. **Find sources.** Use the `extract-sources` skill to search the semester folders and `resources/` for keywords, including synonyms and the original language of the materials. Skip student data.
3. **Pick sources.** Choose the relevant course(s) and presentation(s), and note slide or page numbers wherever you can.
4. **Split scenario questions.** If the question has a scenario (`\answerpart` `.1` and `.2`):
   - Write `.1` as the general theory answer.
   - Write `.2` by applying that theory to the scenario. Make the choice the question asks for (a language, a database type, an algorithm, a diagram) and justify it using the criteria from `.1`.
   - Cite sources separately for each part. A scenario solution not shown in the materials is usually red, but the theory it uses can stay black.
5. **Draft the answer in English:**
   - Black text: only what the materials say, or a faithful paraphrase or translation of it.
   - `\uncertain{…}` (red): your own knowledge, gap filling, inferred steps, outside examples, and anything you are unsure of.
   - Keep the structure exam-friendly: a definition, then key points (itemize), then a formula or example if one exists in the material.
6. **Add figures.** If a diagram, plot, or table in the material helps, use the `create-figure` skill.
7. **Write to `<name>_answers.tex`.** (Not the shared `answers.tex`, unless asked.) Fill in the `\source{}{}` line and replace the `% TODO: answer` placeholder, following the per-question structure in the LaTeX instructions. Keep the `discussion` environment after the answer and leave its entries untouched. If there are `\disagree` entries, address them in the answer and add a `\remark` describing the change.
8. **Check.** Run the `verify-answer` and `build-latex` skills.
9. **Report back.** Give the sources used, the parts left red and why, and any skipped files.

If no material covers the question, write the answer entirely in `uncertainblock` and state "No matching material found".
