#include <Geode/loader/Mod.hpp>
#include <Geode/modify/GameObject.hpp>
#include <algorithm>
#include "serialization.hpp"

using namespace geode;

// Core save-string technique and property mapping from kxtbit/HighPrecisionEditor (MIT).
// This is a reduced experimental port, not a port of all upstream features.
class $modify(PrecisionSaveObject2091, GameObject) {
    std::string getSaveString(GJBaseGameLayer* layer) override {
        auto save = GameObject::getSaveString(layer);
        auto mod = Mod::get();
        bool position = mod->getSettingValue<bool>("position");
        bool rotation = mod->getSettingValue<bool>("rotation");
        bool scale = mod->getSettingValue<bool>("scale");
        if (!position && !rotation && !scale) return save;
        return precision_save::rewrite(save, [&](std::string_view key) -> std::optional<std::string> {
            using precision_save::number;
            if (position && key == "2") return number(getPositionX());
            if (position && key == "3") return number(getPositionY() - 90.f);
            if (rotation && (key == "6" || key == "131")) return number(m_fRotationX);
            if (rotation && key == "132") return number(m_fRotationY);
            if (scale && key == "32") return number(std::max(m_scaleX, m_scaleY));
            if (scale && key == "128") return number(m_scaleX);
            if (scale && key == "129") return number(m_scaleY);
            return std::nullopt;
        });
    }
};
