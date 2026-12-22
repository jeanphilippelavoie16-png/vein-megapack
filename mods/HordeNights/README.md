# DrBanjara's Horde Nights

Every 7th night a growing horde attacks your base: warning, waves, zombies that go for your walls and doors, clean-up at dawn.

- Version: **1.0.5** - status: **ready**
- Game: VEIN 0.026, needs UE4SS for VEIN (https://www.nexusmods.com/vein/mods/236)
- Release tag: `HordeNights-v1.0.5`

## Install

Download `HordeNights-1.0.5.zip` from the release, extract it into the VEIN game folder (the one with the `Vein` folder).
It installs `Vein\Binaries\Win64\ue4ss\Mods\HordeNights\`. Remove that folder to uninstall.

`HordeNights-1.0.5.mm.zip` is the same mod laid out for the in-game Mod Manager updater (you do not need it by hand).

## Changelog

- **1.0.5** (2026-12-22): Performance: no more hitch every 6 seconds during horde nights (zombies are found with a fast engine query instead of scanning every game object); New setting Most zombies alive (default 30): caps the zombies alive at once during a horde night
- **1.0.4** (2026-12-22): Performance: removed the periodic stutter during horde nights (at most one object scan per second, work split into small slices, bases and walls read at the start and after building); Performance: no more object scan every 5 seconds on the main menu (the world is looked up only after loading); Zombies are steered every 6 s (was 3 s)
- **1.0.3** (2026-12-21): Performance: no more small hitch every 5 seconds (players are read from the game state, no object walk)
- **1.0.2** (2026-12-21): Public release: test keys and test console commands removed
- **1.0.1** (2026-12-21): Test keys moved to Ctrl+F8 / Ctrl+F9 (F8 is the game's Quickload)
- **1.0.0** (2026-12-20): First release; Settings re-read when a world loads
