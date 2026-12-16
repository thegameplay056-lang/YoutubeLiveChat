#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class YouTubeChatOverlay final : public CCLayerColor {
protected:
    CCTextInputNode* m_urlInput = nullptr;
    CCLabelBMFont* m_status = nullptr;
    CCLabelBMFont* m_messages = nullptr;
    bool m_paused = false;

    bool init() {
        if (!CCLayerColor::initWithColor({ 12, 12, 16, 245 })) {
            return false;
        }

        auto winSize = CCDirector::get()->getWinSize();
        this->setContentSize(winSize);
        this->setTouchEnabled(true);

        auto panel = CCLayerColor::create({ 24, 24, 31, 255 }, 440.f, 300.f);
        panel->setPosition(
            (winSize.width - panel->getContentSize().width) / 2.f,
            (winSize.height - panel->getContentSize().height) / 2.f
        );
        this->addChild(panel);

        auto title = CCLabelBMFont::create("YOUTUBE LIVE CHAT", "bigFont.fnt");
        title->setScale(0.65f);
        title->setAnchorPoint({ 0.f, 0.5f });
        title->setPosition(18.f, 276.f);
        panel->addChild(title);

        auto closeMenu = CCMenu::create();
        closeMenu->setPosition(410.f, 278.f);
        auto closeButton = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("X", "goldFont.fnt", "GJ_button_01.png", 0.7f),
            this,
            menu_selector(YouTubeChatOverlay::onClose)
        );
        closeMenu->addChild(closeButton);
        panel->addChild(closeMenu);

        m_urlInput = CCTextInputNode::create(300.f, 30.f, "Paste YouTube livestream URL", "bigFont.fnt");
        m_urlInput->setPosition(160.f, 238.f);
        panel->addChild(m_urlInput);

        auto connectMenu = CCMenu::create();
        connectMenu->setPosition(370.f, 238.f);
        auto connectButton = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("CONNECT", "goldFont.fnt", "GJ_button_01.png", 0.7f),
            this,
            menu_selector(YouTubeChatOverlay::onConnect)
        );
        connectMenu->addChild(connectButton);
        panel->addChild(connectMenu);

        m_status = CCLabelBMFont::create("●  NOT CONNECTED", "bigFont.fnt");
        m_status->setAnchorPoint({ 0.f, 0.5f });
        m_status->setScale(0.45f);
        m_status->setPosition(18.f, 205.f);
        m_status->setColor({ 255, 80, 80 });
        panel->addChild(m_status);

        auto chatBackground = CCLayerColor::create({ 8, 8, 12, 255 }, 404.f, 155.f);
        chatBackground->setPosition(18.f, 38.f);
        panel->addChild(chatBackground);

        m_messages = CCLabelBMFont::create(
            "Your livestream chat will appear here.\n\n"
            "Paste a public YouTube livestream URL above,\n"
            "then press CONNECT.",
            "chatFont.fnt"
        );
        m_messages->setAnchorPoint({ 0.f, 1.f });
        m_messages->setPosition(12.f, 140.f);
        m_messages->setScale(0.55f);
        m_messages->setColor({ 220, 220, 225 });
        chatBackground->addChild(m_messages);

        auto controls = CCMenu::create();
        controls->setPosition(220.f, 17.f);

        auto pauseButton = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("PAUSE", "goldFont.fnt", "GJ_button_01.png", 0.6f),
            this,
            menu_selector(YouTubeChatOverlay::onPause)
        );
        auto clearButton = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("CLEAR", "goldFont.fnt", "GJ_button_01.png", 0.6f),
            this,
            menu_selector(YouTubeChatOverlay::onClear)
        );
        pauseButton->setPosition(-55.f, 0.f);
        clearButton->setPosition(55.f, 0.f);
        controls->addChild(pauseButton);
        controls->addChild(clearButton);
        panel->addChild(controls);

        auto note = CCLabelBMFont::create("Initial UI preview - chat connection is not implemented yet", "chatFont.fnt");
        note->setScale(0.38f);
        note->setColor({ 150, 150, 160 });
        note->setPosition(220.f, 8.f);
        panel->addChild(note);

        return true;
    }

    void onClose(CCObject*) {
        this->removeFromParentAndCleanup(true);
    }

    void onConnect(CCObject*) {
        auto url = m_urlInput ? m_urlInput->getString() : "";
        if (url.empty()) {
            FLAlertLayer::create("YouTube Live Chat", "Paste a YouTube livestream URL first.", "OK")->show();
            return;
        }

        auto apiKey = Mod::get()->getSettingValue<std::string>("youtube-api-key");
        if (apiKey.empty()) {
            FLAlertLayer::create(
                "YouTube API key required",
                "Add your own YouTube Data API v3 key in Geode mod settings, then try again.",
                "OK"
            )->show();
            return;
        }

        FLAlertLayer::create(
            "Not connected yet",
            "The overlay is in place. The YouTube API client is the next development step.",
            "OK"
        )->show();
    }

    void onPause(CCObject*) {
        m_paused = !m_paused;
        if (m_status) {
            m_status->setString(m_paused ? "●  PAUSED" : "●  NOT CONNECTED");
            m_status->setColor(m_paused ? ccYELLOW : ccRED);
        }
    }

    void onClear(CCObject*) {
        if (m_messages) {
            m_messages->setString("Chat cleared.");
        }
    }

public:
    static YouTubeChatOverlay* create() {
        auto ret = new YouTubeChatOverlay();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};

class $modify(YouTubeChatMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto menu = this->getChildByID("bottom-menu");
        if (menu) {
            auto button = CCMenuItemSpriteExtra::create(
                ButtonSprite::create("YT CHAT", "goldFont.fnt", "GJ_button_01.png", 0.65f),
                this,
                menu_selector(YouTubeChatMenuLayer::onOpenYouTubeChat)
            );
            button->setID("youtube-live-chat-button"_spr);
            menu->addChild(button);
            menu->updateLayout();
        }

        return true;
    }

    void onOpenYouTubeChat(CCObject*) {
        auto overlay = YouTubeChatOverlay::create();
        if (overlay) {
            CCDirector::get()->getRunningScene()->addChild(overlay, 10000);
        }
    }
};
