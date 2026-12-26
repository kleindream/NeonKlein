# Release gate — Neon Klein 1.0

This is a candidate for testing, not a certified final release. Record PASS/FAIL on the actual Xbox 360 and Windows target before a corporate demonstration.

| Check | Evidence / expected result |
|---|---|
| Clean Release build | VS2010 SP1, Xbox 360 XDK; default.xex generated |
| Cold start | Menu, sound, controller detection; no crash |
| TV display | 1280x720, 16:9, readable text, overscan safe |
| Performance | Measure 60 FPS target in normal and busiest scenes |
| Controls | Move, four aim/fire combinations, LT/RT menu toggles, manual RT shot, manual aim override, bomb, dash, pause, return, audio, reduced FX |
| Campaign | First wave, boss at 5, levels 101–499, completion notices |
| Defeat | GAME OVER, retry and return |
| Completion | Level 500, 20 sequential bosses, PLAYER WIN, tribute, automatic restart at level 1 |
| Trip | 30 min continuous, invincible, HUD toggle, no unlock/record change |
| Boss Rush | All 20 boss variants; victory, no campaign progress |
| Music | 10 slots, missing/invalid WAV fallback, external track advancement |
| Saves | Restart console and confirm best score, 500 clear flags, unlocked levels and aim/fire settings persist |
| Stability | Run 60 minutes; check music switches, pause/resume and memory |
| Music rights | Actual recordings and attribution reviewed before publishing |

Demo suggestion: menu → Trip Mode (music and mascot) → Campaign (score and notices) → Boss Rush (patterns). Use reduced effects if desired. Do not claim unverified frame rates, multiplayer or cleared external music.

## 1.0 candidate
- Beat a saved record and keep scoring; listen for exactly one NEW RECORD per run. Restart and beat the new record again.
- Check manual shooting with both assist settings off and idle without commands.
- Load an old save and verify settings persist after closing and reopening. Keep a backup before migration.
- Test final gauntlet via unlocked level 500; verify sequential bosses, English tribute and replay after credits.
- Verify late-game balance and hardware performance; native builds have not been run here.

## 3.1.0 Preview
- Verify ship aura and background pulses align with original tracks; try track changes and mute.
- Verify X disables new aura, trails, and rings immediately; verify play stays responsive at level 49 and late stages.
- Test all six voice cues and silence in Trip mode; check volume and fallback if a voice file is missing.
- Verify original save loads; copy it before first test.
- Verify the three ending panels (results, credits, tribute).
- Measure frame time on real Xbox 360, especially dense waves and explosions. The new geometry is bounded, but FPS has not been measured here.

## 3.2.0 Cosmic Journey Preview
- Verify both new modes, no combat or record changes, Zen movement/wave, stationary Jukebox, track wrap in both directions.
- Test all four scene styles and five aura styles, HUD hide, reduced FX, and responsiveness in combined scene late campaign.
- Check music-reactive visuals with bundled tracks and muted audio; check fallback if missing WAV.
- Back up old save; verify old progress loads and new cosmetics persist after restart.
- Verify medals at 1, 5, 25, 50, 100 completed levels; no Xbox Live achievement claim.
- Native Windows/Xbox builds and hardware performance remain unverified.
