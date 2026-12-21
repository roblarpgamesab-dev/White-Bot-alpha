#include "../includes.hpp"

#include <Geode/modify/MenuLayer.hpp>
#include <ctime>

namespace {

constexpr const char* kSetting = "seasonal_play_logo";

const char* seasonalLogoForDate(int month, int day) {
    if (month == 12 && day >= 24)
        return "christmas";
    if (month == 12 && day >= 1)
        return "advent";
    if (month == 1 && day <= 6)
        return "epiphany";
    if (month == 2 && day <= 20)
        return "tet";
    if (month == 11 && day == 2)
        return "all-souls";
    if (month == 11 && day <= 2)
        return "all-saints";
    if (month == 10)
        return "halloween";
    if (month == 9 && day >= 1 && day <= 10)
        return "national-day";
    if (month == 9)
        return "back-to-school";
    if (month == 8 && day == 15)
        return "assumption";
    if (month == 8)
        return "summer";
    if (month == 7 && day == 7)
        return "tanabata";
    if (month == 7)
        return "summer";
    if (month == 6 && day == 21)
        return "fathers-day";
    if (month == 6)
        return "rainy-day";
    if (month == 5)
        return "fathers-day";
    if (month == 4 && day >= 10 && day <= 20)
        return "easter";
    if (month == 4)
        return "cherry-blossom";
    if (month == 3 && day == 8)
        return "womens-day";
    if (month == 3 && day >= 25)
        return "palm-sunday";
    if (month == 3)
        return "lent";
    if (month == 2 && day == 14)
        return "valentine";
    if (month == 1)
        return "winter-v2";
    return "cherry-blossom";
}

std::string getSelectedLogo() {
    auto mod = Mod::get();
    auto selection = mod->getSettingValue<std::string>(kSetting);
    if (selection != "Automatic")
        return selection;

    std::time_t now = std::time(nullptr);
    std::tm local{};
#ifdef GEODE_IS_WINDOWS
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    return seasonalLogoForDate(local.tm_mon + 1, local.tm_mday);
}

std::string logoSpriteName(const std::string& logo) {
    return "logos/" + logo + ".png";
}

CCNode* findNodeByID(CCNode* root, const std::string& id) {
    if (!root)
        return nullptr;
    if (root->getID() == id)
        return root;
    if (auto children = root->getChildren()) {
        for (unsigned int i = 0; i < children->count(); ++i) {
            if (auto node = typeinfo_cast<CCNode*>(children->objectAtIndex(i)))
                if (auto found = findNodeByID(node, id))
                    return found;
        }
    }
    return nullptr;
}

void applyLogoToMenu(MenuLayer* menu) {
    if (!menu)
        return;

    CCNode* playButton = menu->getChildByID("play-button");
    if (!playButton) {
        playButton = menu->getChildByID("playButton");
    }
    if (!playButton)
        playButton = findNodeByID(menu, "play-button");

    if (playButton) {
        if (auto oldLogo = playButton->getChildByID("whitebot-seasonal-logo"_spr))
            oldLogo->removeFromParent();

        if (auto oldLogo = playButton->getChildByID("seasonal-logo"))
            oldLogo->removeFromParent();

        if (auto item = typeinfo_cast<CCMenuItemSpriteExtra*>(playButton)) {
            if (CCObject* first = item->getChildren() ? item->getChildren()->objectAtIndex(0) : nullptr) {
                if (auto sprite = typeinfo_cast<CCSprite*>(first))
                    sprite->setOpacity(0);
            }
        }

        auto spriteName = logoSpriteName(getSelectedLogo());
        auto logo = CCSprite::createWithSpriteFrameName(spriteName.c_str());
        if (!logo)
            logo = CCSprite::create(spriteName.c_str());
        if (!logo)
            return;

        logo->setID("whitebot-seasonal-logo"_spr);
        logo->setPosition(playButton->getContentSize() / 2.f);

        float targetSize = std::max(playButton->getContentSize().width,
                                    playButton->getContentSize().height);
        if (targetSize <= 0.f)
            targetSize = 150.f;
        logo->setScale(targetSize / logo->getContentSize().width);

        playButton->addChild(logo);
        logo->setZOrder(100);
    }
}

} // namespace

class $modify(WhiteBotSeasonalLogoMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init())
            return false;

        applyLogoToMenu(this);
        return true;
    }
};

$execute {
    geode::listenForSettingChanges<std::string>(
        kSetting,
        +[](std::string) {
            if (auto menu = MenuLayer::get())
                applyLogoToMenu(menu);
        }
    );
}
