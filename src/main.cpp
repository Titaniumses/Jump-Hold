#include "JumpRouter.hpp"

#include <Geode/Geode.hpp>
#include <Geode/binding/GJKeybindManager.hpp>
#include <Geode/binding/LevelSettingsObject.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include <Geode/cocos/text_input_node/CCIMEDispatcher.h>
#include <Geode/utils/Keyboard.hpp>

#include <algorithm>
#include <optional>

namespace {

using namespace geode::prelude;
using hold_jump::Edge;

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

bool isJumpBinding(KeyboardInputData const& input) {
    auto* manager = GJKeybindManager::sharedState();
    if (!manager) return false;

    // Ask the same manager as CCKeyboardDispatcher, including level overrides.
    const auto mods = static_cast<int>(input.modifiers);
    const auto actions = manager->actionsForKey(
        CCKeyboardDispatcher::convertKeyCode(input.key),
        (mods & KeyboardModifier::Control) != 0,
        (mods & KeyboardModifier::Alt) != 0,
        (mods & KeyboardModifier::Shift) != 0
    );
    return std::ranges::any_of(actions, [](int id) {
        return id == static_cast<int>(GJActionID::Player1Jump)
            || id == static_cast<int>(GJActionID::Player2Jump);
    });
}

class JumpHold final {
public:
    bool onKey(enumKeyCodes original, KeyboardInputData& input) {
        auto* level = PlayLayer::get();
        if (m_layer && (!level || m_layer->lock().data() != level)) {
            m_router.cancel();
            m_layer.reset();
        }

        const auto key = static_cast<hold_jump::Key>(original);
        const auto edge = getEdge(input.action);
        if (!m_router.tracks(key)) {
            if (edge != Edge::Press || !inGameplay(level) || !isJumpBinding(input)) {
                return ListenerResult::Propagate;
            }
        }

        // A logical press must always receive its own release. If the toggle
        // changes mid-hold, finish that hold before switching input paths.
        const bool capture = m_router.active() || Mod::get()->getSettingValue<bool>("enabled");
        const auto output = m_router.route(key, edge, capture);
        if (!output) return ListenerResult::Stop;

        if (m_router.active()) {
            if (!m_layer) m_layer.emplace(level);
        } else {
            m_layer.reset();
        }

        // Let GD update its normal key and UI jump state (including the held
        // indication read by CPS overlays). Geode preserves the event timestamp.
        input.key = static_cast<enumKeyCodes>(*output);
        return ListenerResult::Propagate;
    }

private:
    hold_jump::JumpRouter m_router;
    std::optional<WeakRef<PlayLayer>> m_layer;
};

} // namespace

$execute {
    static JumpHold jumpHold;
    static auto listener = geode::KeyboardInputEvent().listen(
        [](cocos2d::enumKeyCodes original, geode::KeyboardInputData& input) {
            return jumpHold.onKey(original, input);
        }
    );
    geode::log::info("Jump Hold ready. Enabled: {}", geode::Mod::get()->getSettingValue<bool>("enabled"));
}
