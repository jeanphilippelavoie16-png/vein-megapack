# DrBanjara's Survival Settings

Bag, container, fridge and vehicle capacity, stack sizes, spoil speed, generator fuel, XP and lockpicking: one preset or your own values.

- Version: **1.0.0** - status: **ready**
- Game: VEIN 0.026, needs UE4SS for VEIN (https://www.nexusmods.com/vein/mods/236)
- Release tag: `MP_SurvivalSettings-v1.0.0`

## Install

Download `MP_SurvivalSettings-1.0.0.zip` from the release, extract it into the VEIN game folder (the one with the `Vein` folder).
It installs `Vein\Binaries\Win64\ue4ss\Mods\MP_SurvivalSettings\`. Remove that folder to uninstall.

`MP_SurvivalSettings-1.0.0.mm.zip` is the same mod laid out for the in-game Mod Manager updater (you do not need it by hand).

## Changelog

- **1.0.0** (2026-12-22): First full release; Same features as 0.2.3: nothing else changed
- **0.2.3** (2026-12-22): Performance: no more object scan every 2 seconds on the main menu while waiting for a world; Applying settings no longer freezes the game for a moment (world objects are looked up once per world)
- **0.2.2** (2026-12-21): Performance: no more hitch every minute (the safety check is off by default, new Safety check setting); No more freeze after loading a world (boxes and generators are done in small slices)
- **0.2.1** (2026-12-21): Fix: choosing a preset now fills every slider below it; moving a slider switches to Custom; Settings changed on the Mods page apply without a restart
- **0.2.0** (2026-12-20): Values applied the moment you aim at a box, vehicle or generator; Lockpick and generator defaults patched
- **0.1.0** (2026-12-20): First version
