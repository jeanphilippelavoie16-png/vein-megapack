# Release plan (GitHub)

Nothing here is pushed or uploaded by the tools. Order for each **ready** mod:

1. GitHub > Releases > Draft a new release. Tag = the tag below (create it on `main`). Title = mod name + version.
2. Attach **both** files from `release_assets/<tag>/` without renaming them. Paste the changelog. Publish.
3. Only then commit and push `manifest.json` (+ the rest of this tree). The in-game updater reads `manifest.json`
   from `main`; pushing it before the release exists gives players a 404 for a few minutes.

| Status | Tag | Assets | SHA-256 (updater zip) |
|---|---|---|---|
| ready | `HordeNights-v1.0.5` | `HordeNights-1.0.5.zip` (20527 B), `HordeNights-1.0.5.mm.zip` (20487 B) | `8fe0cf9054552e00...` |
| ready | `MP_SurvivalSettings-v1.0.0` | `MP_SurvivalSettings-1.0.0.zip` (24180 B), `MP_SurvivalSettings-1.0.0.mm.zip` (24130 B) | `1bec3f5230e3daaf...` |
| ready | `MP_StashNearby-v1.0.0` | `MP_StashNearby-1.0.0.zip` (28750 B), `MP_StashNearby-1.0.0.mm.zip` (28690 B) | `94ec0856d15ad4c0...` |
| ready | `MegaManager-v1.3.0` | `MegaManager-1.3.0.zip` (7401912 B), `MegaManager-1.3.0.mm.zip` (7401792 B) | `a60f8f1b7fbefe7a...` |
| ready | `BetterInteractions-v1.1.1` | `BetterInteractions-1.1.1.zip` (266139 B), `BetterInteractions-1.1.1.mm.zip` (266049 B) | `b4d1e9d57cf55465...` |
| ready | `PackAndHaul-v1.0.0` | `PackAndHaul-1.0.0.zip` (39548841 B), `PackAndHaul-1.0.0.mm.zip` (39548691 B) | `ea7f2f2c0623c894...` |
| ready | `FrontlineKit-v1.0.0` | `FrontlineKit-1.0.0.zip` (72713830 B), `FrontlineKit-1.0.0.mm.zip` (72713680 B) | `949151e75089bf8d...` |
| ready | `UIOverhaul-v1.0.0` | `UIOverhaul-1.0.0.zip` (904117 B), `UIOverhaul-1.0.0.mm.zip` (903977 B) | `2e69008db4426b22...` |
| ready | `QuickWheel-v1.0.0` | `QuickWheel-1.0.0.zip` (390975 B), `QuickWheel-1.0.0.mm.zip` (390875 B) | `5d127baa1109e04c...` |

Release URLs used by `manifest.json`: `https://github.com/jeanphilippelavoie16-png/vein-megapack/releases/download/<tag>/<file>`.
