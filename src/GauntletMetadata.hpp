
#pragma once

#include <Geode/Geode.hpp>
#include <string>
#include <unordered_map>
#include <optional>

struct GauntletMetadata {
    std::string name;
    std::string sprite;
    std::string frameName;

    cocos2d::ccColor3B backgroundColor = {255, 255, 255};
    cocos2d::ccColor3B labelColor = {255, 255, 255};

    float scale = 1.0f;

    bool hasBackgroundColor = false;
    bool hasLabelColor = false;
};

namespace GauntletMetadataManager {
    void load();
    void loadSprites();

    std::optional<GauntletMetadata> get(int type);

    std::string getName(int type);
    std::string getSprite(int type);
}
