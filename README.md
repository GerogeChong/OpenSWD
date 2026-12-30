# OpenSWD

OpenSWD is an independently developed C++17 engine for handheld 2D RPGs. Its [portable core](engine/core/) separates game timing from rendering, reads resources through a small page cache, and maps input to two logical screens.

On Nintendo 3DS, the world and controls can occupy separate displays. On PlayStation Portable (PSP), the same tasks share a single 480 × 272 screen. A recurring design question is how to keep the world visible while players navigate a map, choose an action, or read a menu.

## Porting work

We developed private native builds to test the engine with four games. The table lists the platforms we targeted and the engineering work behind each build.

| Game | Native builds | Engineering work |
| --- | --- | --- |
| Sword and Fairy 2 | Nintendo 3DS, PSP | Adapted menus for one screen and buffered video frames so input stays responsive during playback. |
| Xuan-Yuan Sword: Mists Beyond the Mountains | Nintendo 3DS | Coordinated NPC movement, scripted events, and streaming audio across map changes and save restoration. |
| Xuan-Yuan Sword: The Scar of Sky | Nintendo 3DS, PSP | Mapped touch and button input to the same choices on 3DS and arranged longer lists in two columns on PSP. |
| Chinese Paladin: Sword and Fairy (XP edition) | Nintendo 3DS | Loaded maps in chunks, adapted battle commands for touch input, and separated save slots for two gameplay modes. |

The repository contains the portable core and documentation. Each playable build also needs a platform backend, a game-specific adapter, and local game data. We do not distribute those components here.

## Interface examples

These screenshots come from native macOS development builds. Each example pairs a 400 × 240 world view with a 320 × 240 control panel. We stacked the views, pixelated the scenes and minimap, and masked selected portraits, labels, and decorative elements. The remaining controls show how the interface uses the available space.

| Sword and Fairy 2 | Xuan-Yuan Sword: Mists Beyond the Mountains |
| :---: | :---: |
| ![Pixelated scene above a minimap with a visible position marker](docs/screenshots/sword-and-fairy-2.png) | ![Pixelated battle scene above a status panel and four command buttons](docs/screenshots/mists-beyond-the-mountains.png) |
| **Navigation** · The map and position marker stay below the world view, leaving the path visible. | **Combat** · Four commands fit in a two-by-two grid below the status readout. |

| Xuan-Yuan Sword: The Scar of Sky | Chinese Paladin: Sword and Fairy (XP edition) |
| :---: | :---: |
| ![Pixelated scene above ten numbered choices in two columns](docs/screenshots/the-scar-of-sky.png) | ![Pixelated scene above button hints for movement, items, and zoom](docs/screenshots/chinese-paladin-xp.png) |
| **Choices** · Two columns of five options let the player see all ten choices without paging. | **Controls** · The lower panel keeps movement and zoom hints available during exploration. |

## What we tested

Desktop replays exercise game logic with the private adapters. Emulator runs also exercise platform-specific code. These results describe individual test runs and do not establish full compatibility or performance on physical hardware.

- **Sword and Fairy 2** — A PSP test build running in PPSSPP reached the ending after 517,267 recorded inputs and 296 battles. A separate test exercised an eight-frame video queue under the PSP-1000 profile.
- **Mists Beyond the Mountains** — Two desktop replays returned to the title screen after the ending. We checked 429 restart points and verified that the final save matched the uninterrupted run.
- **The Scar of Sky** — Desktop tests covered four routes and 17 additional branches. Two ARM replays in Azahar matched the desktop results after 92 reloads per route. We also tested the PSP choice menu in PPSSPP.
- **Chinese Paladin: Sword and Fairy** — Four desktop replays covered the standard ending and two alternate endings. The alternate routes used an optional compatibility mode.

## Inside the portable core

- **Input and timing** — [FrameClock](engine/core/pacing.hpp) schedules 60 logic ticks per second. If one frame requires several ticks, the first consumes the [button press](engine/core/controls.hpp) and later ticks retain the direction.
- **Display** — [Viewport](engine/core/display.hpp) fits a logical screen into a rectangle and maps pointer coordinates back to panel pixels.
- **Resources** — [Pool](engine/core/resources.hpp) allocates from memory supplied by the host. [Reader](engine/core/pages.hpp) caches two 4 KiB pages and supports reads across page boundaries.
- **Events** — An [event](engine/core/event.hpp) can set flags, update a variable, play a sound, or request a battle. The [dispatcher](engine/core/event.cpp) can suspend execution and resume at the next instruction after victory.
- **Media and checkpoints** — The core includes a [looping stereo PCM reader](engine/core/pcm.hpp), an [RGB565 video block decoder](engine/core/cinema_block.hpp), and a [two-slot checkpoint prototype](engine/core/checkpoint.hpp).

## Integration

Add `engine/core` to the include path and compile `engine/core/event.cpp` with your application. The remaining modules are header-only. The core uses the C++17 standard library and requires no platform SDK. The host supplies rendering, audio output, input polling, and game-specific logic.

This example maps a touch at the center of an 800 × 480 window to the center of the control panel. Save it as `example.cpp`.

```cpp
#include "display.hpp"
#include <cstdio>

int main() {
    const auto panel = Viewport::fit(Surface::Panel, 800, 480);
    int x = 0, y = 0;
    if (!panel.panelPoint(400, 240, x, y)) return 1;
    std::printf("%d %d\n", x, y);
}
```

Run the following commands from the repository root.

```sh
c++ -std=c++17 -Iengine/core example.cpp engine/core/event.cpp -o example
./example
```

The output is `160 120`.

## Credits and rights

OpenSWD is an independent project. The game developers, publishers, and platform owners have no affiliation with OpenSWD and do not sponsor or endorse it. We use game and platform names to identify the software and hardware discussed here.

### Game credits

The links below identify the games and the developers credited on their store pages. The editions used in development may differ from those listings.

| Game shown | Credited developer |
| --- | --- |
| [Sword and Fairy 2](https://store.steampowered.com/app/1538460/?l=english) | SOFTSTAR ENTERTAINMENT |
| [Xuan-Yuan Sword: Mists Beyond the Mountains](https://store.steampowered.com/app/1638230/?l=english) | DOMO Studio and SOFTSTAR ENTERTAINMENT |
| [Xuan-Yuan Sword: The Scar of Sky](https://store.steampowered.com/app/1638220/) | DOMO Studio and SOFTSTAR ENTERTAINMENT |
| [Chinese Paladin: Sword and Fairy](https://store.steampowered.com/app/695630/?l=english) | SOFTSTAR TECHNOLOGY (BEIJING) |

### OpenSWD source code copyright

Copyright © 2026 OpenSWD contributors. All rights reserved.

The original OpenSWD engine source code is provided for inspection and technical reference. Except as permitted by applicable law or [GitHub's Terms of Service](https://docs.github.com/en/site-policy/github-terms/github-terms-of-service), the contributors grant no license to reproduce, modify, redistribute, or commercially exploit the source code.

The OpenSWD contributors retain their rights in the original documentation.

### Third-party rights and trademarks

All third-party artwork, text, and trademarks remain the property of their respective rights holders. The developer credits above do not establish current ownership.

The edited screenshots illustrate specific interface decisions. OpenSWD claims no ownership of the underlying game material and grants no permission to extract or redistribute it. This repository includes no original game source code, standalone game assets, resource conversion tools, or playable builds.
