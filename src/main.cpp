#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

// Adds a small entry point to the Geometry Dash main menu.
// The module behaviour is intentionally kept separate from this starter UI
// so features can be implemented and tested one at a time.
class $modify(SevenOneEightMMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto menu = this->getChildByID("bottom-menu");
        if (!menu) {
            log::warn("718M Client: bottom-menu was not found; entry button was skipped.");
            return true;
        }

        auto sprite = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
        if (!sprite) {
            log::warn("718M Client: could not create the menu icon.");
            return true;
        }

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(SevenOneEightMMenuLayer::on718MButton)
        );
        if (!button) {
            return true;
        }

        button->setID("718m-client-entry"_spr);
        menu->addChild(button);
        menu->updateLayout();
        return true;
    }

    void on718MButton(CCObject*) {
        FLAlertLayer::create(
            "718M Client",
            "718M Client v0.1.0 is loaded.\n\n"
            "The starter contains a 240-slot module catalogue. Open the 718M Client mod settings to view the categories.\n\n"
            "Module switches currently save preferences only; gameplay effects will be added in later builds.",
            "OK"
        )->show();
    }
};
