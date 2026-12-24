#include "main.hpp"
#include "logging.hpp"
#include "FingerSaber.hpp"
#include "ModConfig.hpp"
#include "ModSettings.hpp"

#include "custom-types/shared/register.hpp"
#include "bsml/shared/BSML.hpp"

modloader::ModInfo modInfo = {MOD_ID, VERSION, 0};

extern "C" __attribute__((visibility("default"))) void setup(CModInfo* info) {
    *info = modInfo.to_c();
    Paper::Logger::RegisterFileContextId(MOD_ID);
    LoadModConfig();
    INFO("Completed setup!");
}

extern "C" __attribute__((visibility("default"))) void late_load() {
    il2cpp_functions::Init();
    custom_types::Register::AutoRegister();
    BSML::Init();

    INFO("Installing hooks...");
    modManager.InstallHooks();
    INFO("Installed all hooks!");

    BSML::Register::RegisterSettingsMenu("FingerSaber", FingerSaberSettings::DidActivate, false);
    BSML::Register::RegisterGameplaySetupTab("FingerSaber", FingerSaberSettings::GameplaySetupActivated);

    modManager.update_LRTargetBone();
    modManager.update_scoreSubmission();
}
