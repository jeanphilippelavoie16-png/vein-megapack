# Release plan (GitHub)

Nothing here is pushed or uploaded by the tools. Order for each **ready** mod:

1. GitHub > Releases > Draft a new release. Tag = the tag below (create it on `main`). Title = mod name + version.
2. Attach **both** files from `release_assets/<tag>/` without renaming them. Paste the changelog. Publish.
3. Only then commit and push `manifest.json` (+ the rest of this tree). The in-game updater reads `manifest.json`
   from `main`; pushing it before the release exists gives players a 404 for a few minutes.

| Status | Tag | Assets | SHA-256 (updater zip) |
|---|---|---|---|
| ready | `HordeNights-v1.0.5` | `HordeNights-1.0.5.zip` (20527 B), `HordeNights-1.0.5.mm.zip` (20487 B) | `8fe0cf9054552e00...` |
| ready | `MP_SurvivalSettings-v0.2.3` | `MP_SurvivalSettings-0.2.3.zip` (24136 B), `MP_SurvivalSettings-0.2.3.mm.zip` (24086 B) | `0afe3ec332af0e7c...` |
| ready | `MP_StashNearby-v0.3.0` | `MP_StashNearby-0.3.0.zip` (28708 B), `MP_StashNearby-0.3.0.mm.zip` (28648 B) | `fcfc33cbbb303195...` |
| ready | `MegaManager-v1.3.0` | `MegaManager-1.3.0.zip` (7401912 B), `MegaManager-1.3.0.mm.zip` (7401792 B) | `a60f8f1b7fbefe7a...` |
| ready | `BetterInteractions-v1.1.1` | `BetterInteractions-1.1.1.zip` (266139 B), `BetterInteractions-1.1.1.mm.zip` (266049 B) | `b4d1e9d57cf55465...` |
| ready | `PackAndHaul-v0.1.0` | `PackAndHaul-0.1.0.zip` (39548789 B), `PackAndHaul-0.1.0.mm.zip` (39548639 B) | `a88b52c97d682dea...` |
| ready | `FrontlineKit-v0.1.0` | `FrontlineKit-0.1.0.zip` (72713797 B), `FrontlineKit-0.1.0.mm.zip` (72713647 B) | `643f07e05bed6ced...` |
| ready | `UIOverhaul-v0.1.0` | `UIOverhaul-0.1.0.zip` (904070 B), `UIOverhaul-0.1.0.mm.zip` (903930 B) | `335bffd8ce4edf5f...` |
| ready | `QuickWheel-v0.2.1` | `QuickWheel-0.2.1.zip` (390927 B), `QuickWheel-0.2.1.mm.zip` (390827 B) | `fd7605eae46634b5...` |

Release URLs used by `manifest.json`: `https://github.com/jeanphilippelavoie16-png/vein-megapack/releases/download/<tag>/<file>`.
