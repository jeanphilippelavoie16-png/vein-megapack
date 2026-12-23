# DrBanjara's UI Overhaul

A new Tab inventory and loot window: items grouped by type, filters, search, weights, nearby containers in one list, and a Modify screen for guns.

- Version: **1.0.1** - status: **ready**
- Game: VEIN 0.026, needs UE4SS for VEIN (https://www.nexusmods.com/vein/mods/236)
- Release tag: `UIOverhaul-v1.0.1`

## Install

Download `UIOverhaul-1.0.1.zip` by hand from the release, extract it into the VEIN game folder (the one with the `Vein` folder).
It installs `Vein\Binaries\Win64\ue4ss\Mods\UIOverhaul\`. Remove that folder to uninstall. The small file `Vein\Binaries\Win64\ue4ss\Mods\shared\drbanjara\treatment.lua` does nothing by itself: you can leave it or delete it.

Updating from 1.0.0: extract 1.0.1 over it.

## Known issues

- The Medical tab of the inventory works. Only the older, separate Medical screen (console `med`) stays off.
- After eating or drinking too much, the Medical tab can show hunger or thirst. Only the display is wrong. This will be fixed in the next update.

## Changelog

- **1.0.1** (2026-12-22): Fixed: the Medical tab and the health card did not work because a file was missing from the 1.0.0 download. Please update.
- **1.0.0** (2026-12-22): First full release; Same features as 0.1.0: nothing else changed
- **0.1.0** (2026-12-22): First public version: Tab inventory (Equipment, Medical, Crafting tabs), loot window with the Nearby list, Modify screen for guns, HUD health card, favourites
