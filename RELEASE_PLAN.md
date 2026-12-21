# Release plan (GitHub)

Nothing here is pushed or uploaded by the tools. Order for each **ready** mod:

1. GitHub > Releases > Draft a new release. Tag = the tag below (create it on `main`). Title = mod name + version.
2. Attach **both** files from `release_assets/<tag>/` without renaming them. Paste the changelog. Publish.
3. Only then commit and push `manifest.json` (+ the rest of this tree). The in-game updater reads `manifest.json`
   from `main`; pushing it before the release exists gives players a 404 for a few minutes.

| Status | Tag | Assets | SHA-256 (updater zip) |
|---|---|---|---|
| ready | `HordeNights-v1.0.1` | `HordeNights-1.0.1.zip` (16005 B), `HordeNights-1.0.1.mm.zip` (15965 B) | `de23522f6f2de0e4...` |
| hold | `MP_SurvivalSettings-v0.2.0` | `MP_SurvivalSettings-0.2.0.zip` (20799 B), `MP_SurvivalSettings-0.2.0.mm.zip` (20749 B) | `4b9f9f5b82011065...` |
| hold | `MP_StashNearby-v0.2.0` | `MP_StashNearby-0.2.0.zip` (17008 B), `MP_StashNearby-0.2.0.mm.zip` (16948 B) | `a3a3a9b7be660294...` |
| blocked | `MegaManager-v1.1.1` | `MegaManager-1.1.1.zip` (341748 B), `MegaManager-1.1.1.mm.zip` (341558 B) | `84a29be564adc4f1...` |
| blocked | `BetterInteractions-v1.1.0` | `BetterInteractions-1.1.0.zip` (206269 B), `BetterInteractions-1.1.0.mm.zip` (206209 B) | `f0760065bd406c7b...` |

Release URLs used by `manifest.json`: `https://github.com/jeanphilippelavoie16-png/vein-megapack/releases/download/<tag>/<file>`.

When a held/blocked mod becomes ready: rerun `python -I D:\VeinModding\release\nexus\make_packages.py`
(then make_pages.py and make_repo.py), and repeat steps 1-3 for its tag.
