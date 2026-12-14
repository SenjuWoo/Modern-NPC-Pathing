# Quality assessment

How good the current version really is, scored from evidence. "Done" means the
tasks are finished; this file says whether the result is good. Re-assess after
every release or any change that touches what is scored here.

Version: 3.1.0
Commit: 3ecde01b682a
Date: 2026-12-14
Assessor: deepseek-v4.1-flash, direct source review plus real local build and test runs (no in-game run available)
Verdict: usable-with-gaps
Bar: Skyrim SE SKSE traversal/AI fix plugins (NpcTraversalNG, Fluid Motion, SkyParkour V3) that are played and tuned in-engine

| Dimension | Score | Evidence |
|---|---|---|
| Works as asked (every requested feature, end to end) | 3 | file:src/guards.cpp, src/filters.h, src/npc_parkour.cpp implement solved filters for quest/scene/alias/vendor/ambient actors and compact STAT props; cmd:tools/run_unit_tests.bat exit=0; cmd:python -m unittest discover -s tests -v 17 tests OK; run:not verified in game (no scene/vendor/prop actor exercised in Skyrim) |
| Output quality (look, feel, sound, craft against the bar) | 3 | file:README.md, CHANGELOG.md, NEXUS_* and MCM/INI help text updated; seen:no in-game feel check of vaults, animation or behavior; compare:behavior still depends on untested engine calls (GetCurrentScene, GetVendorFaction, package fields) |
| Robustness (errors, edge cases, bad input, other mods/apps) | 3 | file:guards.cpp null-checks actors, quests, packages, extra arrays; workaround for CommonLib stale-return GetVendorFaction; bounds-zero STAT treated as prop; leap/parkour abort on mid-traversal scene; run:not tested against a live save or other traversal mods |
| Code and data health (structure, no dead or copied leftovers) | 4 | run:git diff is focused (no ESP/FormID/setting changes); file:new src/guards.*, src/filters.h separated from pathing/leap/npc_parkour; static_assert pins every numeric package code to the CommonLib enum; pure policy helpers unit-tested; file:no dead branches introduced |
| Install, docs and packaging (a stranger can use it) | 4 | cmd:python tools/package_fomod.py exit=0 (branch simulations: 5 files core, 6 with patch); cmd:skyrim-forge fomod-validate dist/fomod_staging result=PASS; run:all version strings 3.1.0 (CMake, vcpkg, VERSION, READMEs, FOMOD, tests); seen:FOMOD layout unchanged from 3.0.2; not installed by a mod manager in this session |
| Evidence (what was really run or seen, not assumed) | 4 | cmd:build_release.ps1 full pass: MSVC build exit=0 (0 warnings), arc tests passed, 17 unit/release tests OK, local zip 1,000,983 bytes sha256 a26399f8...; run:CI run 49353161908 build + CodeQL x3 success on SHA b64d0f5; run:release v3.1.0 re-downloaded sha256sum -c OK and cmp-identical to CI artifact; run:in-game not done |

Scores: 1 broken, 2 works in part, 3 works with clear gaps, 4 good with small
gaps, 5 matches the bar. A 4 or 5 needs evidence from running, seeing or
comparing the result, not from reading the code. The verdict can be no better
than the lowest score allows.

## Weakest points
- No in-game verification: the Alternate Perspective intro, market-stall merchants and barrels have not been watched with the 3.1.0 DLL loaded.
- Engine runtime assumptions (GetCurrentScene returning the playing scene, alias extras, vendor faction calculation, package type/procedure values at runtime) are compile-validated only.
- Followers in running quest aliases stay eligible by design; this is intentional but not exercised in a scene-heavy test.

## Not checked
- Skyrim SE 1.5.97 / AE 1.6.x / VR runtime behavior; only the build target is compiled for all three.
- Vortex/MO2 install of the new FOMOD; only the package validator and branch simulation ran.
- Interaction with Fluid Motion, NpcTraversalNG, SkyParkour and Alternate Perspective during actual play.

## Next to raise the score
- Load 3.1.0 in a save at the Alternate Perspective start with SkyParkour/NpcTraversalNG active, replay the cart intro and a market visit, and record the NPCPathingNG.log plus visible results.
