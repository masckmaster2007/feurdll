#include "GauntletMetadata.hpp"

using namespace geode::prelude;

namespace {
    std::unordered_map<int, GauntletMetadata> s_metadata;
}

void GauntletMetadataManager::load() {
    s_metadata.clear();

    auto path = Mod::get()->getConfigDir() / "gauntlets.json";
    auto contents = utils::file::readString(path);

    if (!contents) {
        log::warn("Could not read gauntlets.json");
        return;
    }

    auto parsed = matjson::parse(contents.unwrap());

    if (!parsed) {
        log::error("Invalid gauntlets.json");
        return;
    }

    auto types = parsed.unwrap()["types"];

    for (auto const& [key, value] : types) {
        try {
            int type = std::stoi(key);

            GauntletMetadata metadata;
            metadata.name = value["name"].asString()
                .unwrapOr("Unknown Gauntlet");
            metadata.sprite = value["sprite"].asString()
                .unwrapOr("");

            metadata.frameName =
                "extended_gauntlet_" + std::to_string(type) + ".png";

            s_metadata[type] = metadata;

            log::info("Registered custom gauntlet type {}", type);
        }
        catch (...) {
            log::warn("Invalid gauntlet metadata key: {}", key);
        }
    }
}

std::optional<GauntletMetadata>
GauntletMetadataManager::get(int type) {
    auto it = s_metadata.find(type);

    if (it == s_metadata.end())
        return std::nullopt;

    return it->second;
}

std::string GauntletMetadataManager::getName(int type) {
    auto metadata = get(type);
    return metadata ? metadata->name : "";
}

std::string GauntletMetadataManager::getSprite(int type) {
    auto metadata = get(type);
    return metadata ? metadata->frameName : "";
}

void GauntletMetadataManager::loadSprites() {
    for (auto const& [type, metadata] : s_metadata) {
        if (metadata.sprite.empty())
            continue;

        auto path = Mod::get()->getConfigDir() / metadata.sprite;

        auto texture = CCTextureCache::sharedTextureCache()
            ->addImage(path.string().c_str(), false);

        if (!texture) {
            log::warn("Failed to load gauntlet sprite for type {}", type);
            continue;
        }

        auto frame = CCSpriteFrame::createWithTexture(
            texture,
            CCRect(
                0,
                0,
                texture->getPixelsWide(),
                texture->getPixelsHigh()
            )
        );

        CCSpriteFrameCache::sharedSpriteFrameCache()
            ->addSpriteFrame(frame, metadata.frameName.c_str());
    }
}