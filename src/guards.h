#pragma once

#include "RE/A/Actor.h"

// Runtime "hands off" gates for actors that must never be unstuck, moved or made to
// parkour: quest and scene actors, scripted packages, ambient routines and vendors.
// A stuck detector that cannot tell a scripted hold from a navmesh wedge will trigger
// cutscene animations, teleports and ragdolls on the wrong NPCs (cart intro stand-ins,
// mounted quest characters, market-stall merchants).
namespace Guards
{
    /// True for player teammates, including framework followers (NFF etc.).
    bool IsTeammate(RE::Actor* a_actor);

    /// Active scene: current scene pointer/extra, scene package or random conversation scene.
    bool InScene(RE::Actor* a_actor);

    /// Actor currently fills an alias of a running quest.
    bool InRunningQuestAlias(RE::Actor* a_actor);

    /// Movement is being commanded or packaged by an ongoing quest.
    bool QuestDriven(RE::Actor* a_actor);

    /// Scheduled ambient routine (sandbox, use-item, eat/sleep, dialogue, mount handling).
    bool AmbientRoutine(RE::Actor* a_actor);

    /// Merchant / vendor (has a vendor faction).
    bool IsVendor(RE::Actor* a_actor);

    /// AI disabled or movement controlled by the animation graph rather than locomotion.
    bool AnimationOrAIDriven(RE::Actor* a_actor);

    /// Combined gate used by the dynamic filter and mid-traversal aborts.
    /// Teammates are exempt only from the running-quest-alias rule (followers live in
    /// the DialogueFollower quest's alias), so follower replay keeps working.
    bool ProtectedFromUnstick(RE::Actor* a_actor, bool a_teammate);
}
