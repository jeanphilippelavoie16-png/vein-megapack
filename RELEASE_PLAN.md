# Release plan (GitHub)

Nothing here is pushed or uploaded by the tools. Order for each **ready** mod:

1. GitHub > Releases > Draft a new release. Tag = the tag below (create it on `main`). Title = mod name + version.
2. Attach **both** files from `release_assets/<tag>/` without renaming them. Paste the changelog. Publish.
3. Only then commit and push `manifest.json` (+ the rest of this tree). The in-game updater reads `manifest.json`
   from `main`; pushing it before the release exists gives players a 404 for a few minutes.

| Status | Tag | Assets | SHA-256 (updater zip) |
|---|---|---|---|
| ready | `HordeNights-v1.0.2` | `HordeNights-1.0.2.zip` (15694 B), `HordeNights-1.0.2.mm.zip` (15654 B) | `eb179162dc80f793...` |
| ready | `MP_SurvivalSettings-v0.2.1` | `MP_SurvivalSettings-0.2.1.zip` (21896 B), `MP_SurvivalSettings-0.2.1.mm.zip` (21846 B) | `7c640cb3fa72b808...` |
| hold | `MP_StashNearby-v0.2.1` | `MP_StashNearby-0.2.1.zip` (17943 B), `MP_StashNearby-0.2.1.mm.zip` (17883 B) | `8b5dd53fdb4502cf...` |
| ready | `MegaManager-v1.2.0` | `MegaManager-1.2.0.zip` (7290099 B), `MegaManager-1.2.0.mm.zip` (7396958 B) | `9454866852ca17ae...` |
| ready | `BetterInteractions-v1.1.0` | `BetterInteractions-1.1.0.zip` (264757 B), `BetterInteractions-1.1.0.mm.zip` (264667 B) | `b80ff81fba77e679...` |

Release URLs used by `manifest.json`: `https://github.com/jeanphilippelavoie16-png/vein-megapack/releases/download/<tag>/<file>`.

When a held/blocked mod becomes ready: rerun `python -I D:\VeinModding\release\nexus\make_packages.py`
(then make_pages.py and make_repo.py), and repeat steps 1-3 for its tag.
