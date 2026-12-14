#pragma once

#include <cmath>

// Game-independent policy helpers (unit-tested in tests/test_arc.cpp).
// Numeric package codes are locked to the CommonLib enums by static_asserts in
// guards.cpp; the bounds threshold is shared by npc_parkour.cpp.
namespace npng::filters
{
    // PACKAGE_TYPE codes from Skyrim's package records. Scheduled ambient routines keep an
    // actor working around its stall, counter, seat or conversation partner: being held
    // still there is not a navmesh wedge, and moving them climbs stalls and tables.
    constexpr bool IsAmbientPackageType(int a_packType) noexcept
    {
        switch (a_packType) {
        case 3:   // kEat
        case 4:   // kSleep
        case 8:   // kUseItemAt
        case 12:  // kSandbox
        case 15:  // kDialogue
        case 20:  // kActivate
        case 24:  // kSpectator
        case 26:  // kGetUpFromChairBed
        case 27:  // kDoNothing
        case 28:  // kInGameDialogue
        case 41:  // kMountActor
        case 42:  // kDismountActor
        case 43:  // kClearMountPosition
            return true;
        default:
            return false;
        }
    }

    // PACKAGE_PROCEDURE_TYPE codes. Template packages (kPackage / kPackageTemplate) hide
    // the real behaviour in the procedure, so the routine check looks at both.
    constexpr bool IsAmbientProcedureType(int a_procType) noexcept
    {
        switch (a_procType) {
        case 4:   // kSleep
        case 5:   // kEat
        case 10:  // kDialogue
        case 12:  // kActivate
        case 13:  // kGreet
        case 15:  // kObserveDialogue
        case 19:  // kGetUpFromChairBed
        case 21:  // kMountActor
        case 22:  // kDismountActor
        case 23:  // kDoNothing
        case 26:  // kUseItemAt
        case 32:  // kClearMountPosition
        case 33:  // kWaitForDialogue
        case 35:  // kSandbox
            return true;
        default:
            return false;
        }
    }

    // A Static whose plan-view OBND is compact in both horizontal axes is a prop
    // (barrel, urn, stool, brazier, small rock), never a wall, fence or ledge. Walls,
    // fences and stall counters have at least one long horizontal axis and still pass.
    // Zero/unset bounds count as a prop: never climb a surface that cannot be measured.
    constexpr float kMinStaticLongAxis = 110.0f;

    constexpr bool IsCompactStaticBounds(float a_spanX, float a_spanY, float a_scale) noexcept
    {
        const float s = a_scale > 0.0f ? a_scale : 1.0f;
        return std::abs(a_spanX) * s < kMinStaticLongAxis &&
               std::abs(a_spanY) * s < kMinStaticLongAxis;
    }
}
