#include "ModSettings.hpp"
#include "FingerSaber.hpp"
#include "ModConfig.hpp"
#include "logging.hpp"

#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "HMUI/Touchable.hpp"
#include "UnityEngine/GameObject.hpp"
#include "UnityEngine/Transform.hpp"
#include "bsml/shared/BSML-Lite.hpp"
#include "bsml/shared/BSML/Components/Settings/ToggleSetting.hpp"

static std::vector<std::string> Right_Hand_Targets = {
    "Right Thumb", "Right Index", "Right Middle", "Right Ring", "Right Pinky",
    "Left Thumb", "Left Index", "Left Middle", "Left Ring", "Left Pinky"};
static std::vector<std::string> Left_Hand_Targets = {
    "Left Thumb", "Left Index", "Left Middle", "Left Ring", "Left Pinky",
    "Right Thumb", "Right Index", "Right Middle", "Right Ring", "Right Pinky"};

static std::vector<std::string_view> Views(std::vector<std::string> const& names) {
    return std::vector<std::string_view>(names.begin(), names.end());
}

static int IndexOf(std::vector<std::string> const& names, std::string const& value) {
    for (int i = 0; i < (int) names.size(); i++)
        if (names[i] == value) return i;
    return 0;
}

void FingerSaberSettings::DidActivate(HMUI::ViewController* self, bool firstActivation, bool, bool) {
    if (!firstActivation) return;
    self->get_gameObject()->AddComponent<HMUI::Touchable*>();
    auto container = BSML::Lite::CreateScrollableSettingsContainer(self->get_transform());
    UnityEngine::Transform* parent = container->get_transform();
    auto& cfg = getModConfig();

    auto enabled = BSML::Lite::CreateToggle(parent, "Mod Enabled", cfg.ModEnabled.GetValue(), [](bool v) {
        getModConfig().ModEnabled.SetValue(v);
        modManager.update_scoreSubmission();
    });
    BSML::Lite::AddHoverHint(enabled->get_gameObject(), "Turns the mod on or off. Scores are not submitted while it is on.");

    auto otherHand = BSML::Lite::CreateToggle(parent, "Pinch-Click With Other Hand", cfg.OtherHandClicks.GetValue(),
                                              [](bool v) { getModConfig().OtherHandClicks.SetValue(v); });
    BSML::Lite::AddHoverHint(otherHand->get_gameObject(), "Point with one hand and pinch-click with the other hand.");

    auto autoPause = BSML::Lite::CreateToggle(parent, "Auto Pause", cfg.AutoPause.GetValue(),
                                              [](bool v) { getModConfig().AutoPause.SetValue(v); });
    BSML::Lite::AddHoverHint(autoPause->get_gameObject(), "Pause automatically when hands are lost.");

    auto lines = BSML::Lite::CreateToggle(parent, "Hand-Lines Rendering", cfg.handRendering.GetValue(), [](bool v) {
        getModConfig().handRendering.SetValue(v);
        if (!v) {
            modManager.disable_skeletonRender_lines(modManager.rightOVRSkeletonRenderer);
            modManager.disable_skeletonRender_lines(modManager.leftOVRSkeletonRenderer);
        }
    });
    BSML::Lite::AddHoverHint(lines->get_gameObject(), "Show the lines drawn on your hands.");

    auto handMode = BSML::Lite::CreateToggle(parent, "Hands-Only Mode", cfg.HandMode.GetValue(),
                                             [](bool v) { getModConfig().HandMode.SetValue(v); });
    BSML::Lite::AddHoverHint(handMode->get_gameObject(), "Sabers follow your wrists instead of your fingers, and you are not supersized.");

    auto smooth = BSML::Lite::CreateToggle(parent, "Smoothed Hands In Menus", cfg.SmoothedMenuHands.GetValue(),
                                           [](bool v) { getModConfig().SmoothedMenuHands.SetValue(v); });
    BSML::Lite::AddHoverHint(smooth->get_gameObject(), "Smooths your hands in the menus, but not in gameplay.");

    static auto rightViews = Views(Right_Hand_Targets);
    static auto leftViews = Views(Left_Hand_Targets);

    auto right = BSML::Lite::CreateDropdown(parent, "Right Saber Target", rightViews[cfg.RightHandTargetIdx.GetValue() % 10],
                                            std::span<std::string_view>(rightViews), [](StringW value) {
        getModConfig().RightHandTargetIdx.SetValue(IndexOf(Right_Hand_Targets, static_cast<std::string>(value)));
        modManager.update_LRTargetBone();
    });
    BSML::Lite::AddHoverHint(right->get_gameObject(), "The right saber follows this fingertip.");

    auto left = BSML::Lite::CreateDropdown(parent, "Left Saber Target", leftViews[cfg.LeftHandTargetIdx.GetValue() % 10],
                                           std::span<std::string_view>(leftViews), [](StringW value) {
        getModConfig().LeftHandTargetIdx.SetValue(IndexOf(Left_Hand_Targets, static_cast<std::string>(value)));
        modManager.update_LRTargetBone();
    });
    BSML::Lite::AddHoverHint(left->get_gameObject(), "The left saber follows this fingertip.");

    auto height = BSML::Lite::CreateSliderSetting(parent, "Platform Height Offset (m)", 0.01f, cfg.PlatformHeightOffsetMeters.GetValue(), -0.5f, 0.0f,
                                                  [](float v) { getModConfig().PlatformHeightOffsetMeters.SetValue(v); });
    BSML::Lite::AddHoverHint(height->get_gameObject(), "Platform height offset from head level.");

    auto distance = BSML::Lite::CreateSliderSetting(parent, "Platform Distance Offset (m)", 0.01f, cfg.PlatformDistanceOffsetMeters.GetValue(), -0.5f, 0.0f,
                                                    [](float v) { getModConfig().PlatformDistanceOffsetMeters.SetValue(v); });
    BSML::Lite::AddHoverHint(distance->get_gameObject(), "Platform distance offset.");
}

// The tab in the Gameplay Setup panel (left of the song list), like the original mod
static UnityW<BSML::ToggleSetting> tabEnabled, tabHandMode, tabLines;

void FingerSaberSettings::GameplaySetupActivated(UnityEngine::GameObject* tab, bool firstActivation) {
    auto& cfg = getModConfig();
    if (firstActivation) {
        auto container = BSML::Lite::CreateScrollableSettingsContainer(tab->get_transform());
        UnityEngine::Transform* p = container->get_transform();

        tabEnabled = BSML::Lite::CreateToggle(p, "Mod Enabled", cfg.ModEnabled.GetValue(), [](bool v) {
            getModConfig().ModEnabled.SetValue(v);
            modManager.update_scoreSubmission();
        });
        BSML::Lite::AddHoverHint(tabEnabled->get_gameObject(), "Disables the mod.");

        tabHandMode = BSML::Lite::CreateToggle(p, "Hand Mode", cfg.HandMode.GetValue(), [](bool v) {
            getModConfig().HandMode.SetValue(v);
        });
        BSML::Lite::AddHoverHint(tabHandMode->get_gameObject(), "Use hands instead of fingers.");

        tabLines = BSML::Lite::CreateToggle(p, "Hand-Lines Rendering", cfg.handRendering.GetValue(), [](bool v) {
            getModConfig().handRendering.SetValue(v);
            if (!v) {
                modManager.disable_skeletonRender_lines(modManager.rightOVRSkeletonRenderer);
                modManager.disable_skeletonRender_lines(modManager.leftOVRSkeletonRenderer);
            }
        });
        BSML::Lite::AddHoverHint(tabLines->get_gameObject(), "Toggle the hand-lines rendering");
    } else {
        // keep the tab in sync with the Mod Settings page
        if (tabEnabled) tabEnabled->set_Value(cfg.ModEnabled.GetValue());
        if (tabHandMode) tabHandMode->set_Value(cfg.HandMode.GetValue());
        if (tabLines) tabLines->set_Value(cfg.handRendering.GetValue());
    }
}
