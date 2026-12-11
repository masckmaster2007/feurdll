#include <Geode/Geode.hpp>
#include <Geode/modify/GauntletNode.hpp>
#include <Geode/modify/CCScale9Sprite.hpp>
#include "GauntletMetadata.hpp"

using namespace geode::prelude;

class $modify(ExtendedGauntletNode, GauntletNode) {
    static std::string nameForType(GauntletType type) {
        auto name = GauntletMetadataManager::getName(
            static_cast<int>(type)
        );

        return name.empty()
            ? GauntletNode::nameForType(type)
            : name;
    }

    static std::string frameForType(GauntletType type) {
        auto frame = GauntletMetadataManager::getSprite(
            static_cast<int>(type)
        );

        return frame.empty()
            ? GauntletNode::frameForType(type)
            : frame;
    }

    void generateNode() {
        GauntletNode::generateNode();

        auto metadata = GauntletMetadataManager::get(
            static_cast<int>(m_packID)
        );

        if (!metadata || !metadata->hasBackgroundColor)
            return;

        m_backgroundColor = metadata->backgroundColor;
    }
};
