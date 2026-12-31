#include "JumpRouter.hpp"

#include <Geode/Geode.hpp>
#include <Geode/binding/GJKeybindManager.hpp>
#include <Geode/binding/LevelSettingsObject.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include <Geode/cocos/text_input_node/CCIMEDispatcher.h>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/utils/Keyboard.hpp>

#include <cstdint>
#include <optional>

namespace {

using namespace geode::prelude;
using hold_jump::Edge;

class $modify(JumpHoldPlayLayer, PlayLayer) {
    struct Fields {
        static inline std::uint64_t nextSession = 0;
        const std::uint64_t inputSession = ++nextSession;
    };

public:
    static std::uint64_t getInputSession(PlayLayer* layer) {
        return layer ? static_cast<JumpHoldPlayLayer*>(layer)->m_fields->inputSession : 0;
    }
};

Edge getEdge(KeyboardInputData::Action action) {
    switch (action) {
        case KeyboardInputData::Action::Press: return Edge::Press;
        case KeyboardInputData::Action::Repeat: return Edge::Repeat;
        case KeyboardInputData::Action::Release: return Edge::Release;
    }
    return Edge::Repeat;
}

bool inGameplay(PlayLayer const* layer) {
    return layer && layer->m_started && !layer->m_isPaused && !layer->m_playerDied
        && !layer->m_hasCompletedLevel && !layer->m_levelEndAnimationStarted
        && layer->m_levelSettings && !layer->m_levelSettings->m_twoPlayerMode
        && !CCKeyboardDispatcher::get()->getCaptureMode()
        && !CCIMEDispatcher::sharedDispatcher()->hasDelegate();
}

std::optional<GJActionID> jumpBinding(KeyboardInputData const& input) {
    auto* manager = GJKeybindManager::sharedState();
    if (!manager) return std::nullopt;

    // Ask the same manager as CCKeyboardDispatcher, including level overrides.
    const auto mods = static_cast<int>(input.modifiers);
    const auto actions = manager->actionsForKey(
        CCKeyboardDispatcher::convertKeyCode(input.key),
        (mods & KeyboardModifier::Control) != 0,
        (mods & KeyboardModifier::Alt) != 0,
        (mods & KeyboardModifier::Shift) != 0
    );
    // Keep compound bindings on GD's normal input path.
    if (actions.size() != 1) return std::nullopt;
    const auto action = static_cast<GJActionID>(actions.front());
    if (action == GJActionID::Player1Jump || action == GJActionID::Player2Jump) {
        return action;
    }
    return std::nullopt;
}

class JumpHold final {
public:
    bool onKey(enumKeyCodes original, KeyboardInputData& input) {
        auto* level = PlayLayer::get();
        const auto session = JumpHoldPlayLayer::getInputSession(level);
        if (m_inputSession && m_inputSession != session) {
            m_router.cancel();
            m_inputSession = 0;
            m_jumpAction.reset();
        }

        const auto key = static_cast<hold_jump::Key>(original);
        const auto edge = getEdge(input.action);
        std::optional<GJActionID> binding;
        if (!m_router.tracks(key)) {
            if (edge != Edge::Press || !inGameplay(level)) return ListenerResult::Propagate;
            binding = jumpBinding(input);
            if (!binding) return ListenerResult::Propagate;
        }

        // If disabled during an existing hold, finish that hold normally.
        const bool capture = m_router.active() || Mod::get()->getSettingValue<bool>("enabled");
        const auto output = m_router.route(key, static_cast<hold_jump::Key>(input.key), edge, capture);
        if (!output) return ListenerResult::Stop;

        if (output->additionalPress) {
            // GD ignores a second native down while jump is already marked held.
            // Queue this physical press at its original time, with no release.
            level->queueButton(static_cast<int>(PlayerButton::Jump), true,
                m_jumpAction == GJActionID::Player2Jump, input.timestamp);
            return ListenerResult::Stop;
        }
        if (m_router.active()) {
            m_inputSession = session;
            m_jumpAction = binding;
        } else {
            m_inputSession = 0;
            m_jumpAction.reset();
        }

        // Keep the native jump-held state for the first down and the last up.
        input.key = static_cast<enumKeyCodes>(output->key);
        return ListenerResult::Propagate;
    }

private:
    hold_jump::JumpRouter m_router;
    // Keep an identity without retaining the scene through DLL shutdown.
    std::uint64_t m_inputSession = 0;
    std::optional<GJActionID> m_jumpAction;
};

} // namespace

$execute {
    static JumpHold jumpHold;
    static auto listener = geode::KeyboardInputEvent().listen(
        [](cocos2d::enumKeyCodes original, geode::KeyboardInputData& input) {
            return jumpHold.onKey(original, input);
        }
    );
    geode::log::info("Jump Hold {} ready. Enabled: {}",
        geode::Mod::get()->getVersion().toVString(), geode::Mod::get()->getSettingValue<bool>("enabled"));
}
