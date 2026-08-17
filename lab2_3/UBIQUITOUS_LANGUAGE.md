# Ubiquitous Language

## Core Game Entities

| Term | Definition | Aliases to avoid | In code |
| --- | --- | --- | --- |
| **Snake** | The player-controlled entity comprising an ordered sequence of segments that moves across the board, grows upon eating fruit, and dies on collision. | Player, worm, character, avatar | `snake` — `snake_gamebox.cpp:423` ⚠ *(modeled only as a loose `vector<Point>` without encapsulation)* |
| **Fruit** | A collectible consumable item spawned on the board that increases a snake's length and score when eaten. | Food, apple, item, emoji, pickup | `food` — `snake_gamebox.cpp:193`, `snake_gamebox.cpp:425` ⚠ |
| **Board** | The bounded 2D playing field inside the game window within which entities move and interact. | Grid, arena, map, box, playground | `W`, `H`, `drawBox` — `snake_gamebox.cpp:240`, `snake_gamebox.cpp:405` |
| **Obstacle** | A static interior hazard placed on the board that terminates the game if struck by a snake's head. | Block, barrier, cluster, wall-tile | `blocks` — `snake_gamebox.cpp:145`, `snake_gamebox.cpp:421` ⚠ |
| **Wall** | The outer perimeter boundary enclosing the board. | Border, edge, frame, box | `drawBox` — `snake_gamebox.cpp:240` |
| **Theme** | A cohesive visual configuration specifying color palettes and fruit symbols for rendering. | Skin, style, aesthetic, color-scheme | `Theme`, `themes` — `snake_gamebox.cpp:127`, `snake_gamebox.cpp:136` |

## Gameplay & Mechanics

| Term | Definition | Aliases to avoid | In code |
| --- | --- | --- | --- |
| **Score** | The accumulated count of fruit consumed by a player during a single match. | Points, tally, count, highscore | `score`, `highScore` — `snake_gamebox.cpp:342`, `snake_gamebox.cpp:424` |
| **Direction** | The current cardinal orientation (`Up`, `Down`, `Left`, `Right`) in which a snake moves. | Heading, orientation, vector | `dir` — `snake_gamebox.cpp:426` |
| **Tick** | A single discrete simulation step during which snake movement, input parsing, and collision resolution occur. | Frame, cycle, step, interval | `delay`, `lastMove` — `snake_gamebox.cpp:429`, `snake_gamebox.cpp:502` |
| **Collision** | An illegal intersection of a snake's head with a wall, obstacle, snake body, or opposing snake that terminates the game. | Hit, crash, death, game over | `hitBlock`, `gameOver` — `snake_gamebox.cpp:187`, `snake_gamebox.cpp:515` |
| **Speed** | The gameplay difficulty level determining the duration of each tick interval. | Velocity, tempo, fastness | `speed` — `snake_gamebox.cpp:429` |

## Relationships

- A **Board** contains one or more **Snakes**, exactly one active **Fruit**, and zero or more **Obstacles**.
- A **Snake** has a head **Point**, a body (sequence of **Points**), a current **Direction**, and a **Score**.
- A **Snake** grows by one segment and increments its **Score** when its head reaches the **Fruit**.
- When a **Fruit** is consumed, a new **Fruit** is spawned in an unoccupied cell of the **Board**.
- A **Collision** occurs when a **Snake** head occupies the same cell as a **Wall**, an **Obstacle**, its own body, or another **Snake**.

## Example dialogue

> **Dev:** "When a **Snake** consumes the **Fruit**, does it grow immediately on the current **Tick**?"  
> **Domain expert:** "Yes, its head advances onto the **Fruit** cell and its tail segment is preserved rather than removed, increasing its length by one."  
> **Dev:** "Can a new **Fruit** spawn on an **Obstacle** or inside a **Snake**?"  
> **Domain expert:** "No. The spawner must select an unoccupied cell within the **Board** boundaries with at least two accessible neighboring cells."  
> **Dev:** "If two **Snakes** collide head-to-head on the same **Tick**, what happens?"  
> **Domain expert:** "Both **Snakes** suffer a **Collision** and both players lose simultaneously."  

## Flagged ambiguities

- **"Food" vs. "Fruit"**: The codebase and variable names repeatedly use `food` (`generateFood`, `foodEmojis`, `foodColor`), while the game domain rules and assignment specifications refer to `fruit`. **Canonical choice: Fruit** (referring to the collectible entity), while recognizing that code currently drifts with `food`.
- **"Block" vs. "Wall"**: In code, interior obstacle clusters are called `blocks` (`generateBlocks`, `hitBlock`), while the boundary is drawn by `drawBox`. Both act as lethal collision boundaries, but their generation and roles differ. **Canonical choice: Wall** for outer boundary, **Obstacle** for interior clusters.
- **"Speed" vs. "Delay"**: In code, `speed` is a scale (1–10) while `delay` is milliseconds between moves (`120 - speed * 10`). In domain language, speed represents pacing and tick rate. **Canonical choice: Speed** (player-facing setting) and **Tick** (the discrete time step).

## Code drift

| Canonical term | Called in code | Location | Note |
| --- | --- | --- | --- |
| **Fruit** | `food`, `foodEmojis` | `snake_gamebox.cpp:130`, `snake_gamebox.cpp:193` | Code calls the consumable entity "food" rather than the canonical domain term "fruit". |
| **Obstacle** | `blocks`, `hitBlock` | `snake_gamebox.cpp:145`, `snake_gamebox.cpp:187` | Code names internal obstacles "blocks". |
| **Snake** | *(absent)* | `snake_gamebox.cpp:423` | There is no `Snake` struct or class in the original code; snake state is scattered across loose primitives (`snake`, `len`, `score`, `dir`). |
