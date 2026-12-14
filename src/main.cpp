#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

namespace {
    bool settingEnabled(char const* key) {
        return Mod::get()->getSettingValue<bool>(key);
    }
}

// 718M Client's first set of working modules.
// These options are applied locally and do not edit level data or online records.
class $modify(SevenOneEightMPlayLayer, PlayLayer) {
    struct Fields {
        Ref<CCLabelBMFont> coordinateHUD;
    };

    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) {
            return false;
        }

        // Gameplay module: begin each level in Practice Mode when requested.
        if (settingEnabled("auto-practice")) {
            this->togglePracticeMode(true);
        }

        // Visual modules: these are applied once when the level is created.
        if (settingEnabled("hide-background-effects")) {
            this->toggleBGEffectVisibility(false);
        }
        if (settingEnabled("hide-ghost-effect")) {
            this->toggleGhostEffect(false);
        }

        // Interface module: live player position overlay.
        auto label = CCLabelBMFont::create("", "chatFont.fnt");
        if (label) {
            auto winSize = CCDirector::get()->getWinSize();
            label->setAnchorPoint({ 0.f, 1.f });
            label->setScale(0.55f);
            label->setOpacity(210);
            label->setPosition({ 8.f, winSize.height - 8.f });
            label->setZOrder(1000);
            label->setID("718m-coordinate-hud"_spr);
            this->addChild(label, 1000);
            m_fields->coordinateHUD = label;
        }

        // Refresh at 10 Hz; there is no need to hook the full game update loop.
        this->schedule(schedule_selector(SevenOneEightMPlayLayer::refresh718MHud), 0.1f);
        this->refresh718MHud(0.f);
        return true;
    }

    void refresh718MHud(float) {
        // Keep this option live while a level is running.
        if (m_player2) {
            m_player2->setVisible(!settingEnabled("hide-player-two"));
        }

        auto label = m_fields->coordinateHUD.data();
        if (!label) {
            return;
        }

        bool showCoordinates = settingEnabled("show-coordinates");
        label->setVisible(showCoordinates);
        if (!showCoordinates || !m_player1) {
            return;
        }

        auto message = fmt::format(
            "718M  |  X: {:.0f}  Y: {:.0f}",
            m_player1->getPositionX(),
            m_player1->getPositionY()
        );
        label->setString(message.c_str());
    }
};

// A small main-menu entry explains where to find the modules.
class $modify(SevenOneEightMMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto menu = this->getChildByID("bottom-menu");
        if (!menu) {
            // Fall back to the second CCMenu so the shortcut still works
            // when another mod has not assigned the standard node ID.
            menu = this->getChildByType<CCMenu>(1);
        }
        if (!menu) {
            log::warn("718M Client: bottom menu was not found; skipping the menu shortcut.");
            return true;
        }

        auto sprite = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
        if (!sprite) {
            log::warn("718M Client: the menu shortcut icon could not be created.");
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
            "718M Client v1.0.0",
            "Your client is loaded.\n\n"
            "Open Geode > Mods > 718M Client > Settings to configure the modules.\n\n"
            "Included: Auto Practice, Player Coordinates HUD, Hide Background Effects, "
            "Hide Ghost Effect, and Hide Player 2.\n\n"
            "Some visual options apply when a level starts; restart the level after changing them.",
            "OK"
        )->show();
    }
};
