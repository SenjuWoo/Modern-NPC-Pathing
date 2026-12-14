#include "guards.h"

#include "filters.h"

#include "RE/E/ExtraAliasInstanceArray.h"
#include "RE/E/ExtraDataList.h"
#include "RE/E/ExtraSceneData.h"
#include "RE/T/TESFaction.h"
#include "RE/T/TESPackage.h"
#include "RE/T/TESQuest.h"

// Lock the numeric codes in filters.h to the CommonLib enums this build compiles against.
static_assert(static_cast<int>(RE::PACKAGE_TYPE::kEat) == 3);
static_assert(static_cast<int>(RE::PACKAGE_TYPE::kSleep) == 4);
static_assert(static_cast<int>(RE::PACKAGE_TYPE::kUseItemAt) == 8);
static_assert(static_cast<int>(RE::PACKAGE_TYPE::kSandbox) == 12);
static_assert(static_cast<int>(RE::PACKAGE_TYPE::kDialogue) == 15);
static_assert(static_cast<int>(RE::PACKAGE_TYPE::kActivate) == 20);
static_assert(static_cast<int>(RE::PACKAGE_TYPE::kSpectator) == 24);
static_assert(static_cast<int>(RE::PACKAGE_TYPE::kGetUpFromChairBed) == 26);
static_assert(static_cast<int>(RE::PACKAGE_TYPE::kDoNothing) == 27);
static_assert(static_cast<int>(RE::PACKAGE_TYPE::kInGameDialogue) == 28);
static_assert(static_cast<int>(RE::PACKAGE_TYPE::kMountActor) == 41);
static_assert(static_cast<int>(RE::PACKAGE_TYPE::kDismountActor) == 42);
static_assert(static_cast<int>(RE::PACKAGE_TYPE::kClearMountPosition) == 43);

static_assert(static_cast<int>(RE::PACKAGE_PROCEDURE_TYPE::kSleep) == 4);
static_assert(static_cast<int>(RE::PACKAGE_PROCEDURE_TYPE::kEat) == 5);
static_assert(static_cast<int>(RE::PACKAGE_PROCEDURE_TYPE::kDialogue) == 10);
static_assert(static_cast<int>(RE::PACKAGE_PROCEDURE_TYPE::kActivate) == 12);
static_assert(static_cast<int>(RE::PACKAGE_PROCEDURE_TYPE::kGreet) == 13);
static_assert(static_cast<int>(RE::PACKAGE_PROCEDURE_TYPE::kObserveDialogue) == 15);
static_assert(static_cast<int>(RE::PACKAGE_PROCEDURE_TYPE::kGetUpFromChairBed) == 19);
static_assert(static_cast<int>(RE::PACKAGE_PROCEDURE_TYPE::kMountActor) == 21);
static_assert(static_cast<int>(RE::PACKAGE_PROCEDURE_TYPE::kDismountActor) == 22);
static_assert(static_cast<int>(RE::PACKAGE_PROCEDURE_TYPE::kDoNothing) == 23);
static_assert(static_cast<int>(RE::PACKAGE_PROCEDURE_TYPE::kUseItemAt) == 26);
static_assert(static_cast<int>(RE::PACKAGE_PROCEDURE_TYPE::kClearMountPosition) == 32);
static_assert(static_cast<int>(RE::PACKAGE_PROCEDURE_TYPE::kWaitForDialogue) == 33);
static_assert(static_cast<int>(RE::PACKAGE_PROCEDURE_TYPE::kSandbox) == 35);

namespace
{
    bool QuestRunning(const RE::TESQuest* a_quest)
    {
        // IsRunning() alone is not enough: a never-started disabled quest can pass the
        // CommonLib inline check. An enabled, not-stopping, not-stopped quest is live.
        return a_quest && a_quest->IsEnabled() && a_quest->IsRunning() && !a_quest->IsStopped() &&
               !a_quest->IsStopping();
    }
}

namespace Guards
{
    bool IsTeammate(RE::Actor* a_actor)
    {
        if (!a_actor) {
            return false;
        }
        if (a_actor->IsPlayerTeammate()) {
            return true;
        }
        // Resolved once. LookupByID hits the global form table, and this used to run
        // for every scanned actor on every check interval — in a city that is the
        // whole round-robin slice, four times a second, forever.
        //
        // Type-checked via Is() + static_cast, not LookupByID<TESFaction>: this
        // CommonLib build doesn't instantiate As<TESFaction>, so the templated
        // lookup fails to link (LNK2019).
        static RE::TESFaction* followerFaction = [] {
            auto* form = RE::TESForm::LookupByID(0x0005C84E);  // CurrentFollowerFaction
            return (form && form->Is(RE::FormType::Faction)) ? static_cast<RE::TESFaction*>(form) : nullptr;
        }();
        return followerFaction && a_actor->IsInFaction(followerFaction);
    }

    bool InScene(RE::Actor* a_actor)
    {
        if (!a_actor) {
            return false;
        }
        // Same check NpcTraversalNG uses to leave scene actors alone (vtable slot 0x4A).
        if (a_actor->GetCurrentScene()) {
            return true;
        }
        if (const auto* extra = a_actor->extraList.GetByType<RE::ExtraSceneData>(); extra && extra->scene) {
            return true;
        }
        const auto& flags = a_actor->GetActorRuntimeData().boolFlags;
        return flags.any(RE::Actor::BOOL_FLAGS::kScenePackage) ||
               flags.any(RE::Actor::BOOL_FLAGS::kInRandomScene);
    }

    bool InRunningQuestAlias(RE::Actor* a_actor)
    {
        if (!a_actor) {
            return false;
        }
        const auto* arrays = a_actor->extraList.GetByType<RE::ExtraAliasInstanceArray>();
        if (!arrays) {
            return false;
        }
        // Main thread only (this runs from PlayerCharacter::Update), like the game's own
        // alias edits, so no lock is taken; the lock guards cross-thread save access.
        for (const auto* instance : arrays->aliases) {
            if (instance && QuestRunning(instance->quest)) {
                return true;
            }
        }
        return false;
    }

    bool QuestDriven(RE::Actor* a_actor)
    {
        if (!a_actor) {
            return false;
        }
        if (a_actor->IsCommandedActor()) {
            return true;
        }
        if (auto* pkg = a_actor->GetCurrentPackage(); pkg && QuestRunning(pkg->ownerQuest)) {
            return true;
        }
        return false;
    }

    bool AmbientRoutine(RE::Actor* a_actor)
    {
        auto* pkg = a_actor ? a_actor->GetCurrentPackage() : nullptr;
        if (!pkg) {
            return false;
        }
        if (npng::filters::IsAmbientPackageType(static_cast<int>(pkg->packData.packType.get()))) {
            return true;
        }
        return npng::filters::IsAmbientProcedureType(static_cast<int>(pkg->procedureType.get()));
    }

    bool IsVendor(RE::Actor* a_actor)
    {
        if (!a_actor) {
            return false;
        }
        // Engine's own merchant test. CommonLib's GetVendorFaction() caches the runtime
        // pointer in a local before CalculateCurrentVendorFaction() fills it and then
        // returns that stale local, so read the runtime field after the call instead.
        if (a_actor->GetActorRuntimeData().vendorFaction) {
            return true;
        }
        auto* computed = a_actor->GetVendorFaction();  // nodiscard; triggers the calculate
        return a_actor->GetActorRuntimeData().vendorFaction != nullptr || computed != nullptr;
    }

    bool AnimationOrAIDriven(RE::Actor* a_actor)
    {
        if (!a_actor) {
            return false;
        }
        return !a_actor->IsAIEnabled() || a_actor->IsAnimationDriven();
    }

    bool ProtectedFromUnstick(RE::Actor* a_actor, bool a_teammate)
    {
        if (!a_actor) {
            return true;
        }
        if (InScene(a_actor) || QuestDriven(a_actor)) {
            return true;
        }
        if (!a_teammate && InRunningQuestAlias(a_actor)) {
            return true;
        }
        if (AmbientRoutine(a_actor) || IsVendor(a_actor)) {
            return true;
        }
        return false;
    }
}
