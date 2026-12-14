# NPC Pathing NG 3.1.0 — Nexus release notes

## Short summary

Quest, scene and ambient NPCs are left alone; merchants no longer climb their stalls and NPCs no longer climb barrels. FormIDs, settings and installer unchanged.

## What changed

- **Quest and scene NPCs are never touched** (Alternate Perspective cart intro / General Tullius fix): actors in an active scene (`GetCurrentScene`, `ExtraSceneData`, scene flags), filling an alias of a running quest, quest-commanded or running a quest-owned package, AI-disabled or animation-driven actors, and mount transitions are skipped. The mounted check also uses `IsOnMount()`.
- **Followers still work:** teammate flag exempts a follower only from the running-quest-alias rule (DialogueFollower alias); scenes/quest commands/ambient routines still leave them alone.
- **Market-stall merchants fixed:** vendors and scheduled ambient packages (sandbox, use-item, eat/sleep, dialogue/spectator, mount handling) are never unstuck while going about their routine.
- **Barrels fixed:** furniture, loose clutter and compact Static props (barrels, urns, stools, braziers, small rocks; plan-view OBND with no long axis) are never vault, climb, leap, EVG-hop or teleport targets. Walls, fences and ledges still qualify. The leap obstacle scan also ignores excluded forms and Clutter-layer hits.
- **Mid-traversal safety:** a parkour job or leap aborts and restores controller/graph state if the actor becomes scene/quest protected while moving.

## Upgrading

Install over 2.x / 3.0.x. FormIDs, ESP globals and saved MCM values are unchanged. No new settings: the safety gates are always on.

## Honest limits

- Compiled, unit-tested and package-verified; the 3.1.0 build has not been played through Alternate Perspective in this session. If it crashes on load, roll back to 2.5.0 and send `NPCPathingNG.log`.
- Own leap is humanoid-only.
- Fluid Motion 1.2 has no documented API, so its ownership is read from its INI.
