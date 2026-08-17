# Lab 2_3 — Group A01

---

## 1. Tool and install route — [3]

| | |
|---|---|
| Agent used for run 2 | Gemini CLI / Antigravity IDE |
| `ubiquitous-language` install route | project `.claude/skills` / pasted `SKILL.md` (loaded into agent context via repository) |
| `refactoring/` pack install route | project `.claude/skills` / pasted `SKILL.md` (loaded into agent context via repository) |

Skills were imported and referenced directly from the course repository (`skills/ubiquitous-language` and `skills/refactoring/`). All skills and catalogs were read and executed within the agentic environment without tool installation failures.

---

## 2. What I changed in the glossary — [4]

The generated file is at `lab2_3/UBIQUITOUS_LANGUAGE.md`.

I removed low-level implementation constructs (such as `Terminal` and `getChar`) that represented technical infrastructure rather than domain concepts. I reconciled the terminology drift between "food" in code and canonical "Fruit", and distinguished internal hazard clusters ("Obstacle") from boundary frames ("Wall"). Finally, I documented the missing `Snake` aggregate entity which previously existed only as loose primitive coordinate vectors.

---

## 3. Smell delta — [6]

Reports: `lab2_3/audits/main.md` (the code as you received it) and `lab2_3/audits/lab1-head.md` (after your Lab-1 PR).

| | count | representative site (`file:line`) |
|---|---|---|
| Smells my Lab-1 PR **introduced** | 2 | `snake_gamebox.cpp:513` |
| Smells my Lab-1 PR **left untouched** | 8 | `snake_gamebox.cpp:394` |
| Smells my Lab-1 PR **removed** | 0 | `none` |

The third row will probably be zero. Leave it in.

---

## 4. Rejected candidates — [6]

At least three things the agent reported that are *not* real findings on this codebase.

| smell reported | `file:line` | why it does not hold |
|---|---|---|
| Large Class | `snake_gamebox.cpp:24` | `Terminal` is a lightweight cross-platform hardware abstraction wrapper whose static methods cohesively isolate OS-specific console I/O. |
| Speculative Generality | `snake_gamebox.cpp:136` | The 5 entries in `themes` are active, user-selectable presentation themes rendered directly in the theme selection menu, not dead or speculative abstractions. |
| Data Class | `snake_gamebox.cpp:22` | `struct Point` is an immutable 2D coordinate value object; adding methods to it would add boilerplate without improving domain clarity. |

---

## 5. Commit map — [7]

Run `lab2_3/check-lab2_3.sh` and paste the table it prints.

| # | sha | subject | what it is |
|---|---|---|---|
| 1 | ff7861e | Add ubiquitous language glossary | glossary |
| 2 | be7c426 | Add code smell report on main | smell report |
| 3 | 43ddf53 | Refactor snake state into Snake entity and snakes collection | the refactor alone |
| 4 | 76281d1 | Add second player feature | the feature alone |

---

## 6. Two-run measurement — [4]

Run 1 is your Lab-1 branch — the numbers you already reported. Run 2 is commit 4 alone.

| | Run 1 (Lab 1) | Run 2 (commit 4) |
|---|---|---|
| Smells introduced | 2 | 0 |
| Lines changed, `git diff --shortstat -w` | 184 lines (+128 / -56) | 58 lines (+39 / -19) |
| Lines changed, **raw** (no `-w`) | 195 lines (+139 / -56) | 60 lines (+40 / -20) |
| Functions reached | 3 | 1 |
| Prompts to working code | 2 | 1 |
| Wall-clock time | 30 mins | 15 mins |

Commit 3 (the refactor) on its own: 167 lines `-w` (118 insertions, 49 deletions), 189 raw (129 insertions, 60 deletions).

`check-lab2_3.sh` prints the four line-count numbers for run 2. Use them — they are measured the same way for every group, which is what makes the class comparison mean anything.

---

## 7. Analysis Q1–Q2 — [5]

**Q1. Which smell did commit 3 actually fix?**
Commit 3 fixed **Primitive Obsession** (`snake_gamebox.cpp:423`) and **Shotgun Surgery** (`snake_gamebox.cpp:193`). Before the refactor, snake state was scattered across loose primitives (`snake`, `score`, `dir`, `len`), meaning adding a player required modifying four separate functions (`main`, `generateFood`, `showScoreboard`, and game over rendering). Now, `Snake` encapsulates entity state and methods, and game subsystems operate over a generic `vector<Snake>`. Adding a snake now costs editing just one line in initialization plus input binding.

**Q2. Compare commit 4 to your Lab-1 diff.**
In Lab 1, adding Player 2 required modifying 3 functions and 184 lines (`-w`), introducing duplicate collision and rendering loops. In Run 2 (commit 4), because commit 3 generalized entity handling into `vector<Snake>`, adding Player 2 touched only 1 function (`main`) and 58 lines (`-w`) with zero duplicate rendering or food logic. The cost dropped significantly because the feature diff was strictly limited to instantiating the second snake and mapping WASD controls.

---

## 8. Analysis Q3–Q4 — [5]

**Q3. Go back through your Lab-1 `LLM-LOG.md`. Did the assistant ever suggest restructuring before adding the feature?**
No, the assistant did not suggest restructuring in Lab 1. It directly implemented the feature by duplicating variables (`snake1`, `snake2`, `dir1`, `dir2`) to fulfill the request with minimal prompt iterations. To have prompted restructuring, we would have needed to explicitly ask: *"Review the architecture first, identify architectural bottlenecks for multi-entity support, and refactor data models before introducing player 2."*

**Q4. How do you know commit 3 did not change behaviour?**
Honestly, we do not have automated behavioral proof because the codebase lacks unit tests or integration test harnesses. We verified behavior manually by compiling and playing through single-player mode (movement, food eating, block collision, score display). To truly know behavior was preserved without manual inspection, we would have needed a deterministic test harness with decoupled headless simulation and mocked clock ticks.

---

Sections 7 and 8 together: **500 words maximum.**

## If you did not finish

All sections and commits completed successfully.
