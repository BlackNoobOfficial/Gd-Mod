#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include "BeigeTrigger.hpp"

using namespace geode::prelude;

// Кнопка "BEIGE" в редакторе — открывает меню настроек
class $modify(BeigeEditorUI, EditorUI) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        auto menu = cocos2d::CCMenu::create();
        menu->setPosition({0, 0});
        this->addChild(menu);

        auto btn = cocos2d::CCMenuItemLabel::create(
            cocos2d::CCLabelBMFont::create("BEIGE", "goldFont.fnt"),
            this,
            menu_selector(BeigeEditorUI::openBeigeMenu)
        );
        btn->setPosition({100, 100});
        btn->setTag(9999);
        menu->addChild(btn);

        return true;
    }

    void openBeigeMenu(CCObject*) {
        auto popup = geode::Popup::create(nullptr, 400, 500);
        popup->setTitle("Beige Trigger");

        auto modeLabel = cocos2d::CCLabelBMFont::create("Mode: Single", "bigFont.fnt");
        modeLabel->setPosition({0, 80});
        modeLabel->setTag(1);
        popup->addChild(modeLabel);

        auto modeBtn = cocos2d::CCMenuItemLabel::create(
            cocos2d::CCLabelBMFont::create("Toggle Mode", "bigFont.fnt"),
            this,
            menu_selector(BeigeEditorUI::toggleMode)
        );
        modeBtn->setPosition({0, 50});
        popup->addChild(modeBtn);

        auto typeLabel = cocos2d::CCLabelBMFont::create("Type: Touch", "bigFont.fnt");
        typeLabel->setPosition({0, 10});
        typeLabel->setTag(2);
        popup->addChild(typeLabel);

        auto typeMenu = cocos2d::CCMenu::create();
        typeMenu->setPosition({0, 0});

        auto touchBtn = cocos2d::CCMenuItemLabel::create(
            cocos2d::CCLabelBMFont::create("Touch", "bigFont.fnt"),
            this,
            menu_selector(BeigeEditorUI::selectTouch)
        );
        touchBtn->setPosition({-100, -30});
        typeMenu->addChild(touchBtn);

        auto pressBtn = cocos2d::CCMenuItemLabel::create(
            cocos2d::CCLabelBMFont::create("Press", "bigFont.fnt"),
            this,
            menu_selector(BeigeEditorUI::selectPress)
        );
        pressBtn->setPosition({0, -30});
        typeMenu->addChild(pressBtn);

        auto actionBtn = cocos2d::CCMenuItemLabel::create(
            cocos2d::CCLabelBMFont::create("Action", "bigFont.fnt"),
            this,
            menu_selector(BeigeEditorUI::selectAction)
        );
        actionBtn->setPosition({100, -30});
        typeMenu->addChild(actionBtn);

        popup->addChild(typeMenu);

        auto idLabel = cocos2d::CCLabelBMFont::create("Target IDs (comma):", "bigFont.fnt");
        idLabel->setPosition({0, -100});
        popup->addChild(idLabel);

        auto input = geode::TextInput::create(200, "1,2,3");
        input->setPosition({0, -140});
        input->setID("target-ids-input");
        popup->addChild(input);

        auto confirmBtn = cocos2d::CCMenuItemLabel::create(
            cocos2d::CCLabelBMFont::create("OK", "bigFont.fnt"),
            this,
            menu_selector(BeigeEditorUI::confirmIDs)
        );
        confirmBtn->setPosition({0, -190});
        popup->addChild(confirmBtn);

        popup->show();
    }

    void toggleMode(CCObject* sender) {
        auto popup = static_cast<CCNode*>(sender);
        auto modeLabel = popup->getChildByTag(1);
        if (auto lbl = typeinfo_cast<CCLabelBMFont*>(modeLabel)) {
            static bool isMultiple = false;
            isMultiple = !isMultiple;
            lbl->setString(isMultiple ? "Mode: Multiple" : "Mode: Single");
        }
    }

    void selectTouch(CCObject*) { log::info("Type: Touch"); }
    void selectPress(CCObject*) { log::info("Type: Press"); }
    void selectAction(CCObject*) { log::info("Type: Action"); }

    void confirmIDs(CCObject*) {
        log::info("IDs confirmed");
    }
};

// Обработка Touch/Press в PlayLayer
class $modify(BeigePlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;
        return true;
    }

    void onEnter() {
        PlayLayer::onEnter();
        this->scheduleUpdate();
    }

    void update(float dt) {
        PlayLayer::update(dt);
    }

    bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) {
        if (PlayLayer::ccTouchBegan(touch, event)) {
            this->activatePressTriggers();
            return true;
        }
        return false;
    }

    void activatePressTriggers() {
        log::info("Press triggers activated");
    }
};

// Регистрация бежевого триггера в категории Creators
class $modify(BeigeLevelEditorLayer, LevelEditorLayer) {
    GameObject* createObject(int objectID, cocos2d::CCPoint position) {
        if (objectID == 9001) {
            auto obj = GameObject::createWithKey(9001);
            if (!obj) {
                obj = GameObject::createWithKey(1);
            }
            obj->setPosition(position);
            obj->setColor({222, 184, 135});
            obj->m_objectID = 9001;
            return obj;
        }
        return LevelEditorLayer::createObject(objectID, position);
    }
};