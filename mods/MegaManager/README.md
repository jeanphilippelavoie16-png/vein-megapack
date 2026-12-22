# DrBanjara's Mod Manager

A Mods page on the main menu: every installed mod, on/off, settings, health check, and safe updates from GitHub.

- Version: **1.3.0** - status: **ready**
- Game: VEIN 0.026, needs UE4SS for VEIN (https://www.nexusmods.com/vein/mods/236)
- Release tag: `MegaManager-v1.3.0`

## Install

Download `MegaManager-1.3.0.zip` from the release, extract it into the VEIN game folder (the one with the `Vein` folder).
It installs `Vein\Binaries\Win64\ue4ss\Mods\MegaManager\`. Remove that folder to uninstall.

`MegaManager-1.3.0.mm.zip` is the same mod laid out for the in-game Mod Manager updater (you do not need it by hand).

## Changelog

- **1.3.0** (2026-12-22): Mods that need other mods: each mod shows what it requires and what is optional (with what it adds), and whether each one is on, off or not installed; Turning on a mod whose required mods are off asks first and turns them on too; a missing one is named with a link to its page; Turning off a mod lists the mods that need it (Needed by) or use it (Used by) before anything changes; Console: mm deps
- **1.2.1** (2026-12-21): English text throughout; Fix: mm selftest checks the widgets the Mods page really uses (no false NOT LOADED line)
- **1.2.0** (2026-12-21): DrBanjara's mods: our published mods on the Mods page with Install, Update and Open page (GitHub build); Key settings: click and press a key, warning when the key is taken; Fix: live settings reach the mods that watch them; Preset choices fill the settings linked to them; Its own small pak MegaManager_P
- **1.1.1** (2026-12-21): Fix: the Mod Checker card is visible again on the main menu; Console: mm badge
- **1.1.0** (2026-12-20): Category filter, cover pictures; Dependencies: turning one mod off warns about mods that need it
- **1.0.0** (2026-12-20): Updates from GitHub (SHA-256 checked, installed on exit, roll back); Health badge on the main menu
