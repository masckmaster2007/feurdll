#pragma once

#include <Geode/Geode.hpp>
#include <string>
#include <unordered_map>
#include <optional>

struct GauntletMetadata {
    std::string name;
    std::string sprite;
    std::string frameName;
};

namespace GauntletMetadataManager {
    void load();

    std::optional<GauntletMetadata> get(int type);

    std::string getName(int type);
    std::string getSprite(int type);

    void loadSprites();
}