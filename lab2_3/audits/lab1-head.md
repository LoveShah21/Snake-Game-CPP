# Code Smell Audit: `lab1-head` (Post Lab-1 PR State)

This audit evaluates `snake_gamebox.cpp` at commit `feat/multiplayer` (after the Lab-1 multiplayer change was implemented without prior refactoring), following the 23-smell catalog and confidence scoring model (C1 to C4).

## Findings Summary

| # | Code Smell | Location | Severity | Confidence | Description & Proposed Fix |
|---|---|---|---|---|---|
| 1 | **Duplicate Code** | `snake_gamebox.cpp:513` | HIGH | C4 | Lab-1 introduced copy-pasted parallel logic for Player 1 and Player 2 across movement (`snake_gamebox.cpp:513` vs `snake_gamebox.cpp:520`), collision checking (`snake_gamebox.cpp:528` vs `snake_gamebox.cpp:533`), tail popping (`snake_gamebox.cpp:564` vs `snake_gamebox.cpp:572`), and rendering loops (`snake_gamebox.cpp:597` vs `snake_gamebox.cpp:613`). Fix with *Extract Class* and *Form Template Method*. |
| 2 | **Primitive Obsession** | `snake_gamebox.cpp:420` | HIGH | C4 | Rather than encapsulating a `Snake` entity, Lab-1 doubled the number of primitive variables in `main()` (`snake1`, `snake2`, `score1`, `score2`, `dir1`, `dir2`, `head1`, `head2`, `p1Lost`, `p2Lost`). Fix with *Replace Data Value with Object*. |
| 3 | **Data Clumps** | `snake_gamebox.cpp:420` | MEDIUM | C4 | Two identical clumps of state variables (`snake1, score1, dir1` and `snake2, score2, dir2`) are passed and manipulated side-by-side. Fix with *Extract Class* (`struct Snake`). |
| 4 | **Long Method** | `snake_gamebox.cpp:394` | HIGH | C4 | `main()` ballooned from 212 lines to over 270 lines due to inlined two-player logic. Left untouched and exacerbated by Lab-1. Fix with *Extract Method*. |
| 5 | **Divergent Change** | `snake_gamebox.cpp:394` | HIGH | C4 | `main()` remains vulnerable to divergent change across input mappings, rendering schemes, and entity rules. Left untouched by Lab-1. Fix with *Extract Class*. |
| 6 | **Shotgun Surgery** | `snake_gamebox.cpp:190` | HIGH | C3 | Adding player 2 required changes across `generateFood()` at `snake_gamebox.cpp:190`, `showScoreboard()` at `snake_gamebox.cpp:340`, and `main()` at `snake_gamebox.cpp:420`. Fix with *Move Method* and entity polymorphism. |
| 7 | **Inappropriate Intimacy** | `snake_gamebox.cpp:190` | MEDIUM | C3 | `generateFood()` was changed to inspect points across both `snake1` and `snake2` vectors directly. Fix with *Hide Delegate*. |
| 8 | **Long Parameter List** | `snake_gamebox.cpp:145` | MEDIUM | C3 | `generateBlocks()` takes 6 parameters (`w`, `h`, `clusterCount`, `blockMin`, `blockMax`, `spacingMin`). Left untouched. Fix with *Introduce Parameter Object*. |
| 9 | **Feature Envy** | `snake_gamebox.cpp:513` | MEDIUM | C3 | `main()` calculates next head positions for both heads directly. Fix with *Move Method*. |
| 10 | **Data Class** | `snake_gamebox.cpp:22` | LOW | C2 | `struct Point` remains a pure data holder with public coordinates. (Candidate for rejection). |
| 11 | **Large Class** | `snake_gamebox.cpp:24` | LOW | C1 | `class Terminal` groups 10 static console utilities. (False positive / Candidate for rejection). |
| 12 | **Speculative Generality** | `snake_gamebox.cpp:136` | LOW | C1 | `themes` array provides 5 predefined visual themes. (False positive / Candidate for rejection). |
