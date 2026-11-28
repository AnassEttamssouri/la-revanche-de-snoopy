<div align="center">

# 🐶 La Revanche de Snoopy

**Console puzzle game in C — ING3 Semester 1 project**

*Inspired by Snoopy's Magic Show (Game Boy, 1990)*

![Language](https://img.shields.io/badge/language-C-blue)
![Mode](https://img.shields.io/badge/mode-console-lightgrey)
![Levels](https://img.shields.io/badge/levels-3-green)
![Team](https://img.shields.io/badge/team-3%20members-orange)

<img src="screenshots/level2.png" alt="Level 2 gameplay" width="700">

</div>

---

## 📑 Table of contents

1. [Project at a glance](#-project-at-a-glance)
2. [Gallery](#-gallery)
3. [Gameplay](#-gameplay)
4. [Game elements](#-game-elements)
5. [Levels](#-levels)
6. [Game flow](#-game-flow)
7. [Architecture](#-architecture)
8. [Project structure](#-project-structure)
9. [Build & run](#-build--run)
10. [Team & responsibilities](#-team--responsibilities)
11. [Requirements checklist](#-requirements-checklist)

---

## 🔎 Project at a glance

| | |
|---|---|
| **Goal** | Collect the 4 birds of each level before the 120 s timer ends |
| **Language** | C, modular (`.h` / `.c`), fully commented |
| **Interface** | Console only, coloured, real-time keyboard input (no ENTER needed) |
| **Levels** | 3 levels of increasing difficulty, one per team member |
| **Lives** | 3 at the start |
| **Score** | `remaining_time × 100` per level, cumulated |
| **Extras** | Pause, save / load, level passwords, scores screen |
| **Versioning** | Git / GitHub Classroom |

---

## 🖼️ Gallery

<table>
  <tr>
    <td align="center" width="50%">
      <img src="screenshots/menu.png" alt="Main menu"><br>
      <b>1. Main menu</b><br>
      <sub>6 options: rules, new game, load, password, scores, quit</sub>
    </td>
    <td align="center" width="50%">
      <img src="screenshots/rules.png" alt="Rules screen"><br>
      <b>2. Rules screen</b><br>
      <sub>Objective, controls, legend of the decor and score formula</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <img src="screenshots/level1.png" alt="Level 1"><br>
      <b>3. Level 1 — <code>SNOOPY1</code></b><br>
      <sub>Breakable and pushable blocks, bouncing ball</sub>
    </td>
    <td align="center" width="50%">
      <img src="screenshots/level2.png" alt="Level 2"><br>
      <b>4. Level 2 — <code>WOODSTOCK</code></b><br>
      <sub>Traps, invincible walls, auto-sliding blocks</sub>
    </td>
  </tr>
</table>

### Reading the game screen

Top bar: level and password · lives (❤) · remaining time · birds collected (x/4) · current score.
Bottom bar: Snoopy's orientation, block legend and available commands.

---

## 🎮 Gameplay

- Collect the **4 birds** (♫) in the corners of each level.
- The **ball** moves diagonally, bounces on the borders and kills Snoopy on contact.
- **Trapped blocks** kill instantly.
- Timer reaches 0 or Snoopy dies → **lose 1 life** and restart the level.
- No lives left → **Game Over**, back to the main menu.
- Finishing a level loads the next one and displays its **password**.

### Controls

| Key | Action |
|---|---|
| Arrow keys **or** `I` `J` `K` `L` | Move Snoopy (one tile, no diagonals) |
| `SPACE` | Break the breakable block in front of Snoopy |
| `P` | Pause / resume (ball and timer freeze) |
| `S` | Save the game (asks for a file name), return to menu |
| `Q` / `ESC` | Quit to main menu |

---

## 🧱 Game elements

Levels are **10 × 20 matrices** stored in text files; each element is a digit in the file and a character on screen.

| ID | Element | Behaviour |
|:-:|---|---|
| 0 | Empty tile | Walkable |
| 1 | Breakable block | Solid — break it with `SPACE` |
| 2 | Auto-sliding block (→) | Pushed once, slides until it hits an obstacle |
| 3 | Trapped block | Kills instantly |
| 4 | Invincible block | Solid wall |
| 5 | Blinking block | Appears / disappears at regular intervals |
| 6 | Pushable block | Pushed one tile, only once, cannot leave the level |
| 7 | Snoopy | The player |
| 8 | Ball | Diagonal moves, bounces on borders, crosses obstacles, kills Snoopy |
| 9 | Bird | 4 per level — collect them all to win |

---

## 🗺️ Levels

| Level | Password | Difficulty | New mechanic | Screenshot |
|:-:|:-:|:-:|---|:-:|
| 1 | `SNOOPY1` | ⭐ | Breakable blocks, pushable blocks, bouncing ball | [view](screenshots/level1.png) |
| 2 | `WOODSTOCK` | ⭐⭐ | Traps, invincible walls, auto-sliding blocks | [view](screenshots/level2.png) |
| 3 | `TO_BE_DEFINED` | ⭐⭐⭐ | *To be confirmed by the team* | — |

Any level can be started directly from the menu with its password (option 4).

### 🏆 Score

```
S_level = remaining_time × 100          S_total = S_1 + S_2 + S_3
```
Example: 30 s, 5 s and 1 s remaining → 30×100 + 5×100 + 1×100 = **3600 points**.

### 💾 Save & load

`S` during a game saves: Snoopy's position · ball position(s) · remaining decor elements · remaining time · lives · current score.
Reload from **menu → 3. Load a game**.

---

## 🔄 Game flow

```mermaid
flowchart TD
    A[Main menu] -->|1| R[Rules screen]
    A -->|2| N[New game - level 1]
    A -->|3| L[Load saved game]
    A -->|4| P[Enter level password]
    A -->|5| S[Scores]
    A -->|6| Q[Quit]
    N --> G[Game loop]
    L --> G
    P --> G
    G -->|4 birds collected| W[Score + next level + password]
    W --> G
    G -->|ball / trap / timer 0| D{Lives left?}
    D -->|yes| G
    D -->|no| O[Game Over]
    O --> A
    G -->|S| V[Save] --> A
    G -->|Q / ESC| A
    R --> A
    S --> A
```

---

## 🏗️ Architecture

```mermaid
flowchart LR
    main[main.c] --> menu[menu]
    menu --> game[game]
    game --> level[level]
    game --> player[player]
    game --> ball[ball]
    game --> display[display]
    game --> save[save]
    game --> score[score]
    level -.reads.-> files[(levels/*.txt)]
    save -.reads / writes.-> saves[(saves/*)]
    score -.reads / writes.-> scores[(scores file)]
```

| Module | Role |
|---|---|
| `menu` | Main menu, rules, password entry, scores screen |
| `game` | Game loop, timer, pause, victory / defeat conditions |
| `level` | Load a level from a text file, check if solved |
| `player` | Snoopy's movement, collisions, pushing / breaking blocks |
| `ball` | Diagonal movement and bounces |
| `display` | Console rendering, characters, colours, cursor handling |
| `save` | Save / load a game |
| `score` | Score computation, best scores, passwords |

---

## 📁 Project structure

> Suggested layout — adapt it to the real file names of the repository.

```
snoopy/
├── README.md
├── screenshots/            # images used in this README
├── levels/                 # level1.txt, level2.txt, level3.txt (10x20 digits)
├── saves/                  # saved games
├── include/                # game.h level.h player.h ball.h display.h menu.h save.h score.h
└── src/                    # main.c game.c level.c player.c ball.c display.c menu.c save.c score.c
```

---

## ⚙️ Build & run

```bash
gcc src/*.c -Iinclude -o snoopy.exe
./snoopy.exe
```

Requires a Windows console supporting the display characters (CP850 / UTF-8) and ANSI colours.

---

## 👥 Team & responsibilities

| Member | Level | Main responsibilities |
|---|:-:|---|
| Member 1 (project lead) | 1 | _to be filled_ |
| Member 2 | 2 | _to be filled_ |
| Member 3 | 3 | _to be filled_ |

---

## ✅ Requirements checklist

- [x] Console mode, no graphics
- [x] Main menu with 6 options
- [x] Levels stored in text files (10 × 20)
- [x] Movement without ENTER, collisions handled
- [x] Bouncing ball
- [x] 120 s timer, 3 lives
- [x] Pause mode
- [x] Score = remaining time × 100
- [ ] Save / load
- [ ] Passwords for every level (incl. level 3)
- [ ] Scores screen
- [ ] Code fully commented and modular
- [ ] PowerPoint + code uploaded to BoostCamp
- [ ] Git history showing who did what

---

<div align="center"><sub>ING3 — C Language Project · F. Ravaut, J.-P. Segado</sub></div>
