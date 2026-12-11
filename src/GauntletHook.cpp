
#include <Geode/Geode.hpp>
#include <Geode/modify/GauntletNode.hpp>
#include "GauntletMetadata.hpp"

using namespace geode::prelude;

class $modify(ExtendedGauntletNode, GauntletNode) {
    static std::string nameForType(GauntletType type) {
        int id = static_cast<int>(type);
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

    void generateNode() {
        GauntletNode::generateNode();

        if (!m_gauntlet || !m_gauntletInfoNode)
            return;

        if (static_cast<int>(m_gauntlet->m_packID) != 63)
            return;

        auto children = m_gauntletInfoNode->getChildren();

        if (!children || children->count() < 2)
            return;

        auto icon = typeinfo_cast<CCSprite*>(children->objectAtIndex(0));
        auto shadow = typeinfo_cast<CCSprite*>(children->objectAtIndex(1));

        if (icon) {
            icon->setAnchorPoint({0.5f, 0.5f});
            icon->setPosition({0.f, 16.f});
            icon->setScale(0.26f);
        }

        if (shadow) {
            shadow->setAnchorPoint({0.5f, 0.5f});
            shadow->setPosition({0.f, 6.f});
            shadow->setScale(0.26f);
        }
    }
};
