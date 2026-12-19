#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
using namespace geode::prelude;

class GepiruLayer : public CCLayer {
public:
    static GepiruLayer* create() {
        auto ret = new GepiruLayer();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool init() {
        if (!CCLayer::init()) return false;
        auto win = CCDirector::sharedDirector();
        auto winSize = win->getWinSize();

        auto bg = CCLayerColor::create();
        bg->setOpacity(220);
        this->addChild(bg, -2);

        auto photo = CCSprite::create(
            "gepiru.png"_spr
        );
        photo->setPosition({
            winSize.width / 2,
            winSize.height / 2 + 20
        });
        photo->setScale(1.5f);
        this->addChild(photo);

        auto label = CCLabelBMFont::create(
            "GEPIRU", "bigFont.fnt"
        );
        label->setPosition({
            winSize.width / 2,
            70
        });
        label->setScale(0.8f);
        this->addChild(label);

        auto backSprite = CCSprite::createWithSpriteFrameName(
            "GJ_arrow_01_001.png"
        );
        auto backBtn = CCMenuItemSpriteExtra::create(
            backSprite,
            this,
            menu_selector(GepiruLayer::onBack)
        );
        backBtn->setPosition({30, 30});
        auto backMenu = CCMenu::create();
        backMenu->addChild(backBtn);
        backMenu->setPosition({0, 0});
        this->addChild(backMenu);

        return true;
    }

    void onBack(CCObject*) {
        this->removeFromParent();
    }
};

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        auto win = CCDirector::sharedDirector();
        auto winSize = win->getWinSize();

        auto btnSprite = CCSprite::create(
            "gepiru.png"_spr
        );
        btnSprite->setScale(0.4f);
        auto btn = CCMenuItemSpriteExtra::create(
            btnSprite,
            this,
            menu_selector(MyMenuLayer::onOpen)
        );
        btn->setPosition({
            winSize.width - 45,
            winSize.height / 2
        });
        auto menu = CCMenu::create();
        menu->addChild(btn);
        menu->setPosition({0, 0});
        this->addChild(menu);
        return true;
    }

    void onOpen(CCObject*) {
        this->addChild(
            GepiruLayer::create(), 100
        );
    }
};