# Code Smell Audit: `main` (Initial Repository State)

This audit evaluates `snake_gamebox.cpp` at commit `main` prior to refactoring, following the 23-smell catalog and confidence scoring model (C1 to C4).

## Findings Summary

| # | Code Smell | Location | Severity | Confidence | Description & Proposed Fix |
|---|---|---|---|---|---|
| 1 | **Long Method** | `snake_gamebox.cpp:394` | HIGH | C4 | `main()` spans 212 lines and mixes terminal initialization, game loop orchestration, non-blocking input handling, collision logic, rendering, and game-over UI. Fix with *Extract Method* and *Replace Method with Method Object*. |
| 2 | **Primitive Obsession** | `snake_gamebox.cpp:423` | HIGH | C4 | The snake entity is modeled as loose primitive variables (`vector<Point> snake`, `int score`, `int len`, `char dir`) without an encapsulating type. Fix with *Replace Data Value with Object* (`struct Snake`). |
| 3 | **Data Clumps** | `snake_gamebox.cpp:423` | MEDIUM | C4 | State variables (`snake`, `score`, `dir`, `len`) repeatedly appear together across initialization (`snake_gamebox.cpp:423`), scoring (`snake_gamebox.cpp:523`), and rendering (`snake_gamebox.cpp:555`). Fix with *Extract Class* (`struct Snake`). |
| 4 | **Divergent Change** | `snake_gamebox.cpp:394` | HIGH | C4 | `main()` changes whenever input bindings change, whenever rendering styles change, whenever scoring changes, or whenever player count changes. Fix with *Extract Class* separating game loop from entity state. |
| 5 | **Shotgun Surgery** | `snake_gamebox.cpp:193` | HIGH | C3 | Adding a second snake requires edits scattered across `main()` at `snake_gamebox.cpp:423`, `generateFood()` at `snake_gamebox.cpp:193`, and `showScoreboard()` at `snake_gamebox.cpp:342`. Fix with *Move Method* and entity encapsulation. |
| 6 | **Inappropriate Intimacy** | `snake_gamebox.cpp:193` | MEDIUM | C3 | `generateFood()` directly inspects the raw `Point` vector coordinates of `snake` rather than asking an entity whether a coordinate is occupied. Fix with *Hide Delegate* / encapsulation. |
| 7 | **Long Parameter List** | `snake_gamebox.cpp:145` | MEDIUM | C3 | `generateBlocks()` takes 6 parameters (`w`, `h`, `clusterCount`, `blockMin`, `blockMax`, `spacingMin`). Fix with *Introduce Parameter Object*. |
| 8 | **Duplicate Code** | `snake_gamebox.cpp:439` | MEDIUM | C3 | Keyboard input handling duplicates directional mapping between Windows virtual keys (`snake_gamebox.cpp:439`) and Unix escape sequences (`snake_gamebox.cpp:448`). Fix with *Extract Method*. |
| 9 | **Temporary Field** | `snake_gamebox.cpp:424` | LOW | C3 | Variable `len` is declared at `snake_gamebox.cpp:424` and incremented at `snake_gamebox.cpp:525`, but never read because snake size is determined by `snake.size()`. Fix with *Delete Dead Variable*. |
| 10 | **Feature Envy** | `snake_gamebox.cpp:509` | MEDIUM | C3 | `main()` manipulates raw coordinate fields of `Point` to advance movement (`snake_gamebox.cpp:509`) instead of asking a snake entity to advance its position. Fix with *Move Method*. |
| 11 | **Data Class** | `snake_gamebox.cpp:22` | LOW | C2 | `struct Point` contains only coordinate fields `x` and `y` without methods. Fix with *Move Method* (low impact). |
| 12 | **Large Class** | `snake_gamebox.cpp:24` | LOW | C1 | `class Terminal` groups 10 static methods for terminal manipulation. (Flagged for calibration review at `snake_gamebox.cpp:24`). |
| 13 | **Speculative Generality** | `snake_gamebox.cpp:136` | LOW | C1 | `themes` array defines 5 preset visual themes at `snake_gamebox.cpp:136`. (Flagged for calibration review). |
