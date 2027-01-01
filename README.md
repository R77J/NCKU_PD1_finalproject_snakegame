# Slippery Snake Game

A snake which can strafe eats apple on a grass field and dodge the incresing barrier

## Team

| Student ID | Contribution (parts worked on) |
| --- | --- |
| F74151518 | Everything |

## Links

- **Playable game (itch.io):** <https://your-game.itch.io/...>
- **5-minute code walkthrough video:** <https://... (unlisted YouTube or Google Drive)>
- **1-minute showcase video:** <https://...>

## About the Game

In this game, players need to control the snake to eat apple on the map while trying not to hit on the wall, barriers ,and themselves. Except for moving forward and turning, this snake is slippery enough to strafe itself left or right by 1 block. But as the score is getting higher, more barriers are joining in to stop players from winning.

## How to Build and Run

- **Language:** C / C++
- **Compiler / tools:** <g++, raylib>
- **Platform tested on:** <Windows 10>

**Build**


- Use the makefile


**Run**

```
<snake.exe on Windows> or <play on itch.io>
```

## Controls

- **Move:** W / A / S / D  (up / left / down / right)
- **Special move:** Q / E (strafe left / strafe right)
- **Press M during play to go back to menu**

## Features

### Basic Part

- **Map system:** Map side length can be chosen among 5~40. Apple and barriers will be placed with `GetRandomValue()` in raylib. If the map is small, players need to obtain scores that is 50% of block to win. If the map is big enough, players need to obtain 20 scores
- **Booster system:** There is 40% of chance players can obtain one of boosters by eating apple.
1. Speed booster
2. Size reducer
3. Extra life

### Extra Part

- <Feature 1 — The snake can strafe to left or right by pressing Q/E>
- <Feature 2 — Barrier would increase by 1 if player eat an apple>
## Tools and Libraries Used

- C++ standard library
- raylib

## Use of Generative AI  (required)

This project heavily use AI (Gemini) to generate the code.

If a function in `main.cpp` is completely copy and paste from AI, the comment would have "By Gemini".

To be exact:

|Source vategory|Amount of effective lines|Ratio|Main content|
|---|---|---|---|
|Gemini|398 lines|50.1%|`UpdateLayout`, `LimitValue`, `GetWinLength`, `ElementInVector`, `GetMaxBarriers`, `Shrink`, `QueueDirection`, `TryShift`, `DrawTexturePro`, `Barrier::Reset/AddBarrier`, Booster and the logic of invincible/through walls, `StartMenu`, `VictoryMenu`, the HUD count down in `main()` and `VICTORY` breach.
|GameConfig structure (mix)|22 lines|2.8%| Using struct to wrap all the global variable is suggested by Gemini. The variables of color, grid, window are mostly by me
|Me|374 lines|47.1%|`ElementInDeque`, `EventTrigger`, Main structure ,drawing ,and movement logic of `Snake`/`Food`/`Barrier`/`Game`, audio loading, `PlayerControl`, main loop and `MENU`, `PLAYING`
## Notes

For the code of first commit, I watch the toturial : https://youtu.be/LGqsnM_WEK4?si=quJ4qw7ubKKw2fKG by Programming With Nick

All the setup for vscode, food.png, eat.mp3, wall.mp3 is provided at https://github.com/educ8s/Raylib-CPP-Starter-Template-for-VSCODE-V2.git by educ8s (Programming With Nick)