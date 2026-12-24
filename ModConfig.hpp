#pragma once
#include <filesystem>
#include <fstream>
#include <string>

// Small dependency-free config, saved to
// /sdcard/ModData/com.beatgames.beatsaber/Configs/fingersaber.txt
void SaveModConfig();

template <typename T>
struct CfgValue {
    T value;
    T GetValue() const { return value; }
    void SetValue(T v, bool = true) { value = v; SaveModConfig(); }
};

struct ModConfig {
    CfgValue<float> PlatformHeightOffsetMeters{-0.34f};
    CfgValue<float> PlatformDistanceOffsetMeters{-0.25f};
    CfgValue<bool> AutoPause{true};
    CfgValue<bool> handRendering{true};
    CfgValue<bool> OtherHandClicks{false};
    CfgValue<bool> ModEnabled{true};
    CfgValue<bool> HandMode{false};
    CfgValue<bool> SmoothedMenuHands{true};
    CfgValue<int> LeftHandTargetIdx{1};
    CfgValue<int> RightHandTargetIdx{1};
};

inline ModConfig& getModConfig() {
    static ModConfig config;
    return config;
}

inline constexpr const char* CONFIG_DIR = "/sdcard/ModData/com.beatgames.beatsaber/Configs";
inline constexpr const char* CONFIG_FILE = "/sdcard/ModData/com.beatgames.beatsaber/Configs/fingersaber.txt";

inline void SaveModConfig() {
    auto& c = getModConfig();
    std::error_code ec;
    std::filesystem::create_directories(CONFIG_DIR, ec);
    std::ofstream out(CONFIG_FILE, std::ios::trunc);
    if (!out) return;
    out << "PlatformHeightOffsetMeters " << c.PlatformHeightOffsetMeters.value << '\n'
        << "PlatformDistanceOffsetMeters " << c.PlatformDistanceOffsetMeters.value << '\n'
        << "AutoPause " << c.AutoPause.value << '\n'
        << "handRendering " << c.handRendering.value << '\n'
        << "OtherHandClicks " << c.OtherHandClicks.value << '\n'
        << "ModEnabled " << c.ModEnabled.value << '\n'
        << "HandMode " << c.HandMode.value << '\n'
        << "SmoothedMenuHands " << c.SmoothedMenuHands.value << '\n'
        << "LeftHandTargetIdx " << c.LeftHandTargetIdx.value << '\n'
        << "RightHandTargetIdx " << c.RightHandTargetIdx.value << '\n';
}

inline void LoadModConfig() {
    auto& c = getModConfig();
    std::ifstream in(CONFIG_FILE);
    if (!in) { SaveModConfig(); return; }
    std::string key;
    float v;
    while (in >> key >> v) {
        if (key == "PlatformHeightOffsetMeters") c.PlatformHeightOffsetMeters.value = v;
        else if (key == "PlatformDistanceOffsetMeters") c.PlatformDistanceOffsetMeters.value = v;
        else if (key == "AutoPause") c.AutoPause.value = v != 0;
        else if (key == "handRendering") c.handRendering.value = v != 0;
        else if (key == "OtherHandClicks") c.OtherHandClicks.value = v != 0;
        else if (key == "ModEnabled") c.ModEnabled.value = v != 0;
        else if (key == "HandMode") c.HandMode.value = v != 0;
        else if (key == "SmoothedMenuHands") c.SmoothedMenuHands.value = v != 0;
        else if (key == "LeftHandTargetIdx") c.LeftHandTargetIdx.value = (int) v;
        else if (key == "RightHandTargetIdx") c.RightHandTargetIdx.value = (int) v;
    }
}
