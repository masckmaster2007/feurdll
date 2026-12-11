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

        if (!m_gauntlet)
            return;

        int type = static_cast<int>(m_gauntlet->m_packID);

        auto metadata = GauntletMetadataManager::get(type);
        if (!metadata)
            return;

        // Fit custom icon and its shadow to vanilla gauntlet dimensions.
        if (m_gauntletInfoNode) {
            auto children = m_gauntletInfoNode->getChildren();

            if (children) {
                for (unsigned int i = 0; i < children->count(); ++i) {
                    auto child = children->objectAtIndex(i);

                    auto sprite = typeinfo_cast<CCSprite*>(child);
                    if (!sprite)
                        continue;

                    auto id = sprite->getID();

                    if (id != "gauntlet-sprite" &&
                        id != "gauntlet-shadow-sprite")
                        continue;

                    auto size = sprite->getContentSize();

                    if (size.width <= 0 || size.height <= 0)
                        continue;

                    constexpr float VANILLA_WIDTH = 65.0f;
                    constexpr float VANILLA_HEIGHT = 89.5f;

                    float fitScale = std::min(
                        VANILLA_WIDTH / size.width,
                        VANILLA_HEIGHT / size.height
                    );

                    float customScale = metadata->scale > 0.0f
                        ? metadata->scale
                        : 1.0f;

                    sprite->setScale(fitScale * customScale);
                }
            }
        }

        // Apply custom card background color.
        if (metadata->hasBackgroundColor) {
            m_backgroundColor = metadata->backgroundColor;

            auto children = this->getChildren();

            if (children) {
                for (unsigned int i = 0; i < children->count(); ++i) {
                    auto background = typeinfo_cast<
                        cocos2d::extension::CCScale9Sprite*
                    >(children->objectAtIndex(i));

                    if (background) {
                        background->setColor(metadata->backgroundColor);
                        break;
                    }
                }
            }
        }
    }
};
