
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/ui/Popup.hpp>

using namespace geode::prelude;

class SoundboardPopup : public Popup {
protected:
    bool init() {
        if (!Popup::init(300.f, 220.f)) {
            return false;
        }

        this->setTitle("SOUNDBOARD");

        if (m_closeBtn) {
            m_closeBtn->setVisible(false);
            m_closeBtn->setEnabled(false);
        }

        auto addSoundButton = [&](const char* label,
            ccColor4B color,
            SEL_MenuHandler handler,
            float x, float y) {

            auto bg = CCLayerColor::create(color, 130.f, 48.f);

            auto text = CCLabelBMFont::create(
                label, "bigFont.fnt"
            );
            text->setPosition({65.f, 24.f});
            text->setScale(0.30f);
            bg->addChild(text);

            auto button = CCMenuItemSpriteExtra::create(
                bg, this, handler
            );

            auto menu = CCMenu::create();
            menu->setPosition({x, y});
            menu->addChild(button);
            m_mainLayer->addChild(menu);
        };

        // Top row
        addSoundButton(
            "Indian Christmas 1",
            {40, 120, 220, 255},
            menu_selector(SoundboardPopup::onSound1),
            16.f, 100.f
        );

        addSoundButton(
            "Man Scream",
            {35, 170, 90, 255},
            menu_selector(SoundboardPopup::onSound2),
            156.f, 100.f
        );

        // Bottom row
        addSoundButton(
            "Indian Christmas 2",
            {130, 75, 210, 255},
            menu_selector(SoundboardPopup::onSound3),
            16.f, 40.f
        );

        addSoundButton(
            "Alarm Quiet",
            {230, 135, 35, 255},
            menu_selector(SoundboardPopup::onSound4),
            156.f, 40.f
        );

        // Upper-left close button
        auto xLabel = CCLabelBMFont::create("X", "bigFont.fnt");
        xLabel->setScale(0.8f);

        auto closeButton = CCMenuItemSpriteExtra::create(
            xLabel, this,
            menu_selector(SoundboardPopup::onClosePopup)
        );

        auto closeMenu = CCMenu::create();
        closeMenu->setPosition({20.f, 200.f});
        closeMenu->addChild(closeButton);
        m_mainLayer->addChild(closeMenu);

        return true;
    }

    void playSound(const char* filename) {
        auto path = (
            Mod::get()->getResourcesDir() / "audio" / filename
        ).string();

        log::info("Soundboard: Trying {}", path);

        int channel = FMODAudioEngine::sharedEngine()->playEffect(
            path, 1.f, 0.f, 1.f
        );

        log::info("Soundboard: playback result = {}", channel);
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
