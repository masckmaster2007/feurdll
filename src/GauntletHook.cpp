#include <Geode/Geode.hpp>
#include <Geode/modify/GauntletNode.hpp>

#include "GauntletMetadata.hpp"

using namespace geode::prelude;

class $modify(ExtendedGauntletNode, GauntletNode) {

    static std::string nameForType(GauntletType type) {
        int id = static_cast<int>(type);

        log::info("GauntletNode::nameForType called with type {}", id);

        auto name = GauntletMetadataManager::getName(id);

        if (!name.empty())
            return name;

        return GauntletNode::nameForType(type);
    }

    static std::string frameForType(GauntletType type) {
        int id = static_cast<int>(type);

        auto frame = GauntletMetadataManager::getSprite(id);

        if (!frame.empty())
            return frame;

        return GauntletNode::frameForType(type);
    }
};