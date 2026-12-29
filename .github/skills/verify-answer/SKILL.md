---
name: verify-answer
description: "Audit answers in <name>_answers.tex or answers.tex against the cited course materials: check each claim is supported, mark unsupported content red with \\uncertain, validate course/presentation/slide citations and figure captions. Use when reviewing, checking, or fact-checking answers."
---
# Verify answer

For each answer you check:
1. **Check citations.** Every file cited in `\source{}{}` must exist and must not be student data. Check slide or page numbers against the `.cache/text/` extracts.
2. **Check claims.** Split the black text into claims and check each one against the cited sources.
   - Supported: keep it black.
   - Not supported by any source: wrap it in `\uncertain{}`. If you find support in another presentation, add that presentation to `\source` instead.
   - Contradicts the source: fix it to match the source, and mention the fix in the report.
3. **Check red text.** Look for red text that is actually supported. Make it black only if the support is explicit.
4. **Check figures.** Each figure's caption must cite its source, and the figure content must match that source.
5. **Check the discussion.** Read the `discussion` entries. Treat each `\disagree` as a claim to check against the sources, and report whether the source supports the answer or the objection. Don't delete entries.
6. **Report.** List the changes, the claims that remain red, the citations that were missing or wrong, and the outcome of each disagreement.

Never remove content just because it is unsupported. Mark it red instead.
