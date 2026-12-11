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

        // The type ID is stored on the gauntlet object.
        if (!m_gauntlet)
            return;

        int type = static_cast<int>(m_gauntlet->m_packID);

        auto metadata = GauntletMetadataManager::get(type);
        if (!metadata || !metadata->hasBackgroundColor)
            return;

        m_backgroundColor = metadata->backgroundColor;

        // The button background is a direct child with z-order -1.
        auto children = this->getChildren();
        if (!children)
            return;

        for (unsigned int i = 0; i < children->count(); ++i) {
            auto child = children->objectAtIndex(i);

            auto background =
                typeinfo_cast<cocos2d::extension::CCScale9Sprite*>(child);

            if (background) {
                background->setColor(metadata->backgroundColor);
                break;
            }
        }
    }
};
