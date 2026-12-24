#pragma once
#include "HMUI/ViewController.hpp"
#include "UnityEngine/GameObject.hpp"

namespace FingerSaberSettings {
void DidActivate(HMUI::ViewController* self, bool firstActivation, bool addedToHierarchy, bool screenSystemEnabling);
void GameplaySetupActivated(UnityEngine::GameObject* tab, bool firstActivation);
}
