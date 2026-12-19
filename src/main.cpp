// Star Giver - adds a "+ Stars" button to the main menu.
// Each click adds the amount from the mod's settings to your star stat,
// live, while the game is running. Uses the game's own GameStatsManager.
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <climits>

using namespace geode::prelude;

class $modify(StarGiverMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto spr = ButtonSprite::create("+ Stars");
        auto btn = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(StarGiverMenu::onGiveStars)
        );
        auto menu = CCMenu::create();
        menu->addChild(btn);
        auto win = CCDirector::sharedDirector()->getWinSize();
        menu->setPosition({ win.width - 60.f, win.height - 25.f });
        this->addChild(menu);
        return true;
    }

    void onGiveStars(CCObject*) {
        int64_t amount = Mod::get()->getSettingValue<int64_t>("amount");
        auto gsm = GameStatsManager::sharedState();

        // stat "6" is the star count in the save
        long long cur = gsm->getStat("6");
        long long next = cur + amount;
        if (next > INT_MAX) next = INT_MAX;
        gsm->setStat("6", static_cast<int>(next));

        FLAlertLayer::create(
            "Star Giver",
            fmt::format("Stars: {} -> {}", cur, next),
            "OK"
        )->show();
    }
};
