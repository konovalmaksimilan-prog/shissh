#include "hooks.h"

#include <cstdint>

#include "../../patterns.h"
#include "../chadware2.h"
#include "../features/model_preview/model_preview.h"
#include "../features/skinchanger/skinchanger.h"
#include "../features/skinchanger/agent_voice_changer.h"
#include "../features/skinchanger/music_kit_changer.h"
#include "../features/skinchanger/knife_animation.h"
#include "../globals/globals.h"
#include "../interfaces/interfaces.h"
#include "../utils/memory/patternscan/patternscan.h"
#include "../utils/memory/vfunc/vfunc.h"

void __fastcall H::hkFrameStageNotify(void* instance, int stage)
{
    CallbackGuard scope(ActiveCallbacks);
    const auto original = FrameStageNotify.GetOriginal();

    if (!original)
        return;

    KnifeAnimation::FrameStage(stage);

    if (stage == FRAME_NET_UPDATE_END)
    {
        const bool inGame = I::EngineClient && I::EngineClient->connected() && I::EngineClient->in_game();
        g_ctx->local_pawn = inGame ? I::GetLocalPawn() : nullptr;

        if (g_ctx->local_pawn)
            SkinChanger::Run();
    }

    if (stage == FRAME_RENDER_END)
        AgentVoice::Update();

    if (stage == FRAME_RENDER_END)
        SkinChanger::RunAgentChanger();

    original(instance, stage);

    if (stage == FRAME_NET_UPDATE_END)
    {
        SkinChanger::RunGloveChanger();
        SkinChanger::ProcessPendingKeychains();
        MusicKitChanger::UpdateInventory();

        const bool inGame = I::EngineClient && I::EngineClient->connected() && I::EngineClient->in_game();
        g_ctx->local_pawn = inGame ? I::GetLocalPawn() : nullptr;
    }

    if (stage == FRAME_RENDER_END)
        ModelPreview::ProcessMainThread();

    KnifeAnimation::FrameStage(stage);
}

bool __fastcall H::hkMouseInputEnabled(void* instance)
{
    CallbackGuard scope(ActiveCallbacks);
    const auto original = MouseInputEnabled.GetOriginal();
    return chadware.renderer.menu.showMenu ? false : original(instance);
}

void* H::hkIsRelativeMouseMode(void* instance, bool active)
{
    CallbackGuard scope(ActiveCallbacks);
    const auto original = IsRelativeMouseMode.GetOriginal();

    if (chadware.renderer.menu.showMenu)
        return original(instance, false);

    if (I::EngineClient && !I::EngineClient->in_game())
        return original(instance, false);

    return original(instance, active);
}

void* __fastcall H::hkAgentVoiceStart(void* system, void* out, std::uint32_t opaque, std::uint32_t guid,
    std::uint32_t eventHash, int source, std::uint16_t seed,
    const void* packedParams, std::uint32_t packedSize, const void* timing)
{
    CallbackGuard scope(ActiveCallbacks);
    const auto replacement = AgentVoice::SoundEvent(eventHash, source, seed);
    return AgentVoiceStart.GetOriginal()(system, out, opaque, guid, replacement, source, seed, packedParams, packedSize, timing);
}

void __fastcall H::hkAgentRadioText(void* hud, const RadioTextMessage* message)
{
    CallbackGuard scope(ActiveCallbacks);
    AgentVoice::ObserveRadio(message);
    AgentRadioText.GetOriginal()(hud, message);
}

std::uintptr_t __fastcall H::hkAgentLevelInit(void* manager)
{
    CallbackGuard scope(ActiveCallbacks);
    AgentVoice::LevelChange change;
    return AgentLevelInit.GetOriginal()(manager);
}

std::uintptr_t __fastcall H::hkAgentLevelShutdown(void* manager)
{
    CallbackGuard scope(ActiveCallbacks);
    AgentVoice::LevelChange change;
    return AgentLevelShutdown.GetOriginal()(manager);
}

std::int64_t __fastcall H::hkMusicBackground(CLegacyGameUI* ui)
{
    CallbackGuard scope(ActiveCallbacks);
    MusicKitChanger::MusicRequest request(ui);
    return MusicBackground.GetOriginal()(ui);
}

void __fastcall H::hkMusicEvent(void* instance, IGameEvent* event)
{
    CallbackGuard scope(ActiveCallbacks);
    MusicKitChanger::EventMusic replacement(event);
    MusicEvent.GetOriginal()(instance, event);
}

void __fastcall H::hkMusicCue(void* context, int cue, std::uint16_t kit, float nativeValue)
{
    CallbackGuard scope(ActiveCallbacks);
    MusicCue.GetOriginal()(context, cue, MusicKitChanger::CueKit(cue, kit), nativeValue);
}

char __fastcall H::hkKnifeInspect(C_CSWeaponBase* weapon)
{
    CallbackGuard scope(ActiveCallbacks);
    const auto context = KnifeAnimation::BeforeInspect(weapon);
    const char result = KnifeInspect.GetOriginal()(weapon);
    KnifeAnimation::AfterInspect(weapon, context, result);
    return result;
}

std::int64_t __fastcall H::hkKnifeReflect(WeaponGraphController* controller, C_CSWeaponBase* weapon)
{
    CallbackGuard scope(ActiveCallbacks);
    const auto context = KnifeAnimation::BeforeReflection(controller, weapon);
    const auto result = KnifeReflect.GetOriginal()(controller, weapon);
    KnifeAnimation::AfterReflection(controller, weapon, context);
    return result;
}

void H::Hooks::init()
{
    AgentVoice::Initialize();
    KnifeAnimation::Initialize();

    AgentLevelInit.Add(M::scan("client.dll", Patterns::AgentRulesLevelInit), reinterpret_cast<void*>(&hkAgentLevelInit));
    AgentLevelShutdown.Add(M::scan("client.dll", Patterns::AgentRulesLevelShutdown), reinterpret_cast<void*>(&hkAgentLevelShutdown));
    AgentVoiceStart.Add(M::scan("client.dll", Patterns::AgentVoiceStart), reinterpret_cast<void*>(&hkAgentVoiceStart));
    AgentRadioText.Add(M::scan("client.dll", Patterns::AgentRadioText), reinterpret_cast<void*>(&hkAgentRadioText));
    MusicBackground.Add(M::scan("client.dll", Patterns::UpdateMusicBackground), reinterpret_cast<void*>(&hkMusicBackground));
    MusicEvent.Add(M::scan("client.dll", Patterns::MusicEventHandler), reinterpret_cast<void*>(&hkMusicEvent));
    MusicCue.Add(M::scan("client.dll", Patterns::PlayMusicCue), reinterpret_cast<void*>(&hkMusicCue));
    KnifeInspect.Add(M::scan("client.dll", Patterns::KnifeInspect), reinterpret_cast<void*>(&hkKnifeInspect));
    KnifeReflect.Add(M::scan("client.dll", Patterns::KnifeReflect), reinterpret_cast<void*>(&hkKnifeReflect));
    FrameStageNotify.Add(M::scan("client.dll", Patterns::FrameStageNotify), reinterpret_cast<void*>(&hkFrameStageNotify));
    MouseInputEnabled.Add(M::GetVFunc<23U>(I::Input), reinterpret_cast<void*>(&hkMouseInputEnabled));
    IsRelativeMouseMode.Add(M::GetVFunc<76U>(I::InputSystem), reinterpret_cast<void*>(&hkIsRelativeMouseMode));
}

void H::Hooks::shutdown()
{
    auto restore = [](auto& hook)
    {
        if (hook.IsHooked())
            hook.Restore();
    };

    restore(AgentVoiceStart);
    restore(AgentRadioText);
    restore(AgentLevelInit);
    restore(AgentLevelShutdown);
    restore(MusicBackground);
    restore(MusicEvent);
    restore(MusicCue);
    restore(KnifeInspect);
    restore(KnifeReflect);
    restore(IsRelativeMouseMode);
    restore(MouseInputEnabled);
    restore(FrameStageNotify);
}
