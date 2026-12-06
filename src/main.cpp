
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/ui/Popup.hpp>
#include <filesystem>

using namespace geode::prelude;

class SoundboardPopup : public Popup {
protected:
    bool init() {
        if (!Popup::init(300.f, 220.f)) {
            return false;
        }

        this->setTitle("SOUNDBOARD");

        // Hide default close button
        if (m_closeBtn) {
            m_closeBtn->setVisible(false);
            m_closeBtn->setEnabled(false);
        }

        auto menu = CCMenu::create();
        menu->setPosition({150.f, 115.f});

        auto addButton = [&](const char* label, ccColor4B color,
                             SEL_MenuHandler handler, float x, float y) {
            auto bg = CCLayerColor::create(color, 130.f, 48.f);

            auto text = CCLabelBMFont::create(label, "bigFont.fnt");
            text->setPosition({65.f, 24.f});
            text->setScale(0.30f);
            bg->addChild(text);

            auto button = CCMenuItemSpriteExtra::create(
                bg, this, handler
            );

            button->setPosition({x, y});
            menu->addChild(button);
        };

        // Two columns, inside the popup
        addButton("Indian Christmas 1", {40, 120, 220, 255},
            menu_selector(SoundboardPopup::onSound1), -140.f, 30.f);

        addButton("Man Scream", {35, 170, 90, 255},
            menu_selector(SoundboardPopup::onSound2), 10.f, 30.f);

        addButton("Indian Christmas 2", {130, 75, 210, 255},
            menu_selector(SoundboardPopup::onSound3), -140.f, -30.f);

        addButton("Alarm Quiet", {230, 135, 35, 255},
            menu_selector(SoundboardPopup::onSound4), 10.f, -30.f);

        m_mainLayer->addChild(menu);

        // Custom X button at upper-left
        auto closeMenu = CCMenu::create();
        closeMenu->setPosition({20.f, 200.f});

        auto xLabel = CCLabelBMFont::create("X", "bigFont.fnt");
        xLabel->setScale(0.8f);

        auto closeButton = CCMenuItemSpriteExtra::create(
            xLabel, this,
            menu_selector(SoundboardPopup::onClosePopup)
        );

        closeMenu->addChild(closeButton);
        m_mainLayer->addChild(closeMenu);

        return true;
    }

    void playSound(const char* filename) {
        auto path = Mod::get()->getResourcesDir() / "audio" / filename;

        if (!std::filesystem::exists(path)) {
            log::error("Soundboard: Missing audio file: {}", path.string());
            return;
        }

        log::info("Soundboard: Playing {}", path.string());

        FMODAudioEngine::sharedEngine()->playEffect(
            path.string(), 1.f, 0.f, 1.f
        );
    }

    void onSound1(CCObject*) {
        playSound("indian-christmas-1.mp3");
    }

    void onSound2(CCObject*) {
        playSound("man-scream.mp3");
    }

    void onSound3(CCObject*) {
        playSound("indian-christmas-2.mp3");
    }

    void onSound4(CCObject*) {
        playSound("alarm-quiet.mp3");
    }

    void onClosePopup(CCObject*) {
        this->onClose(nullptr);
    }

public:
    static SoundboardPopup* create() {
        auto ret = new SoundboardPopup();

        if (ret->init()) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};

class $modify(SoundboardMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto topRightMenu = this->getChildByID("top-right-menu");

        if (topRightMenu) {
            auto sprite = ButtonSprite::create("Soundboard");

            auto button = CCMenuItemSpriteExtra::create(
                sprite,
                this,
                menu_selector(SoundboardMenuLayer::onOpenSoundboard)
            );

            topRightMenu->addChild(button);
            topRightMenu->updateLayout();
        }

        return true;
    }

    void onOpenSoundboard(CCObject*) {
        auto popup = SoundboardPopup::create();

        if (popup) {
            popup->show();
        }
    }
};
