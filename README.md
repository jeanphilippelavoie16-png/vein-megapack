# DrBanjara's mods for VEIN

Mods for VEIN (UE4SS Lua). Each mod is one folder in `Vein\Binaries\Win64\ue4ss\Mods` and works on its own.
Downloads are on the [Releases](https://github.com/jeanphilippelavoie16-png/vein-megapack/releases) page and on Nexus Mods.

| Mod | Version | Status |
|---|---|---|
| [DrBanjara's Horde Nights](mods/HordeNights/README.md) | 1.0.2 | ready |
| [DrBanjara's Survival Settings](mods/MP_SurvivalSettings/README.md) | 0.2.0 | hold |
| [DrBanjara's Stash Nearby](mods/MP_StashNearby/README.md) | 0.2.0 | hold |
| [DrBanjara's Mod Manager](mods/MegaManager/README.md) | 1.1.1 | blocked |
| [DrBanjara's Better Interactions](mods/QuickActionsWheel/README.md) | 1.1.0 | blocked |

`ready` = released. `hold` / `blocked` = coming, not downloadable yet.

## Files in this repository

| Path | What |
|---|---|
| `manifest.json` | Update feed read by DrBanjara's Mod Manager in game (only released mods). Do not rename. |
| `catalog.json` | Full catalog (all mods, with status, file hashes and the file list of each zip). |
| `mods/<id>/` | README and catalog entry for each mod. |
| `docs/` | The catalog web page (turn on GitHub Pages: Settings > Pages > branch main, folder /docs). |
| `media/` | Pictures used by the Nexus pages. |
| `src/native/` | Source of the small native helper used by the Mod Manager (C, WinHTTP). |

## Requirements

UE4SS for VEIN: https://www.nexusmods.com/vein/mods/236 (tested with UE4SS 4.0.0, VEIN 0.026).

VEIN is a game by Ramjet Studios. These mods are not made or endorsed by them.
