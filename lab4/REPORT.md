# Lab 4 — Group A01

| | |
|---|---|
| Repository | https://github.com/LoveShah21/Snake-Game-CPP |
| Base tag | `lab4-base` at commit `205fd2aea17acea256a39ee3edfbd822bf0b6440` |
| Pull request | https://github.com/LoveShah21/Snake-Game-CPP/pull/NEW_PR_NUMBER |

---

## 1. Five rules — [5]

Written before opening the source. Behaviour, with an observable outcome.

| # | Rule |
|---|---|
| 1 | Obstacle collision: When the snake's head moves into a cell occupied by an obstacle block, the snake dies and triggers game over. |
| 2 | Boundary wall collision: When the snake's head moves into or crosses the outer boundary wall (`x <= 0`, `x >= W - 1`, `y <= 0`, or `y >= H - 1`), the snake dies and triggers game over. |
| 3 | Body self-collision: When the snake's head moves into any coordinate already occupied by its own body segments, the snake dies and triggers game over. |
| 4 | Food consumption and scoring: When the snake's head moves onto the food cell, the player's score increases by exactly one and the snake grows by one segment. |
| 5 | Direction steering and reverse rejection: Pressing a direction key (WASD or arrows) changes the snake's heading, but pressing the direction directly opposite to current movement (e.g. Left while heading Right) is rejected to prevent instant 180-degree self-collision. |

If you could not state one of your own game's rules without going to look, say which and why. It costs no marks.

All five rules represent classic Snake arcade behaviour and could be stated prior to source inspection without ambiguity.

---

## 2. What you could test, and what stopped you — [10]

No source changes in this part. Every `file:line` below is a line in `lab4-base`.

| # | Rule | Test written? | Blocking dependency (`file:line` + what it is) |
|---|---|---|---|
| 1 | Obstacle collision (`hitBlock`) | Yes | None (`snake_gamebox.cpp:187-190` is an isolated pure function taking coordinates and blocks vector) |
| 2 | Boundary wall collision | No | `snake_gamebox.cpp:508` — inlined inside `main()`, blocked by interactive menu `selectTheme()` (`snake_gamebox.cpp:287` calling `Terminal::kbhit()`) and title screen (`snake_gamebox.cpp:337` calling `Terminal::sleep_ms()` and `Terminal::getChar()`) |
| 3 | Body self-collision | No | `snake_gamebox.cpp:510` — inlined inside `main()` game loop, execution blocked by `snake_gamebox.cpp:337` waiting for interactive user keyboard input |
| 4 | Food consumption and scoring | No | `snake_gamebox.cpp:514-519` — inlined inside `main()`, tightly coupled with `rand()` in `generateFood()` at `snake_gamebox.cpp:219` and console screen rendering |
| 5 | Direction steering and reverse rejection | No | `snake_gamebox.cpp:430-462` — inlined inside `main()`, blocked by `Terminal::kbhit()` and `Terminal::getChar()` calling `_getch()` at `snake_gamebox.cpp:97`, with no way to supply simulated keys |

> **Rules testable without modifying the source: 1 / 5**

Because `snake_gamebox.cpp` in `lab4-base` placed the game loop, timing delays, and console I/O monolithically inside `int main()`, only pure standalone utility functions like `hitBlock` at lines 187-190 could be exercised in a test harness without modifying the production source file. All other rules require running `main()`, which blocks on hardware console inputs (`_getch()`, `_kbhit()`) and animated sleep intervals.

---

## 3. Coverage, and what it missed — [6]

| | |
|---|---|
| Line coverage | 15.02 % (35 / 233 lines) |
| Branch coverage | 45.14 % (172 / 381 branches) |
| Command used | `g++ --coverage -O0 -g tests.cpp -o tests.exe && .\tests.exe && gcov -b tests.cpp` |

**One rule that is executed by the suite but not verified by it:**

| | |
|---|---|
| Rule | Obstacle non-collision: When snake head coordinates do not match any block, the snake survives safely and the game continues. |
| Line that runs | `snake_gamebox.cpp:189` (`return false;` in `hitBlock`) |
| The assertion that is missing | `assert(hitBlock(blocks, safePoint) == false)` (testing non-collision execution without verifying the negative result). |

In a test that calls `hitBlock(blocks, safePoint)` to traverse obstacles, line 189 executes and is marked covered by gcov, but without an explicit boolean assertion verifying that no collision occurred, the negative branch runs unverified.

---

## 4. The seam — [10]

| | |
|---|---|
| Rule made testable | Direction steering and reverse rejection (Rule 5) |
| Commit 1 (seam) | `ef0c992` |
| Commit 2 (test) | (Commit 2 on branch `lab4`) |
| Seam kind | object |
| Enabling point | The `InputSource &input` parameter in `processInput(InputSource &input, char &dir, int &speed, bool &rainbowMode, bool &paused, bool &playAgain, bool &gameOver)` at `snake_gamebox.cpp:413` |
| What production code gave up | Direct hardcoded static binding to `Terminal::kbhit()` and `Terminal::getChar()` |

Production code previously called static methods `Terminal::kbhit()` and `Terminal::getChar()` directly inside `main()`. By introducing an `InputSource` abstraction and passing it by reference into `processInput()`, production code gave up direct static binding in exchange for a virtual method dispatch, allowing test doubles to supply simulated input streams without changing runtime gameplay behaviour.

---

## 5. The double — [4]

| | |
|---|---|
| What you passed through the seam | stub (`StubInput`) |
| The method under test | `processInput(InputSource &input, char &dir, int &speed, bool &rainbowMode, bool &paused, bool &playAgain, bool &gameOver)` |

The collaborator (`InputSource`) was asked a question: the input handler queried it via `hasInput()` and `readChar()` to inspect available keystrokes. Because the collaborator returned values in response to state queries rather than executing side-effect commands, the test double is a **stub** providing pre-canned answers.

---

## 6. Two smells in your own tests — [5]

| | Smell | `file:line` | One-line fix |
|---|---|---|---|
| 1 | Eager test | `tests.cpp:68` | Split `test_direction_changes()` into separate tests: `test_valid_turns()` and `test_reverse_rejections()`. |
| 2 | Assertion roulette | `tests.cpp:82` | Replace bare assertions with contextual assertions: `#define ASSERT_DIR(exp, act, msg) assert((act) == (exp) && (msg))`. |

Fixing them is optional. Finding them is not.
