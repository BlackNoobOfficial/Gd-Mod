#include "BeigeTrigger.hpp"

BeigeTrigger* BeigeTrigger::create() {
    auto ret = new BeigeTrigger();
    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool BeigeTrigger::init() {
    if (!CCNode::init()) return false;

    auto bg = cocos2d::CCLayerColor::create({222, 184, 135, 255});
    bg->setContentSize({80, 80});
    this->addChild(bg);

    this->setContentSize({80, 80});
    this->setAnchorPoint({0.5f, 0.5f});
    return true;
}

void BeigeTrigger::activateTargets() {
    if (m_targetIDs.empty() || !m_active) return;

    auto playLayer = PlayLayer::get();
    if (!playLayer || !playLayer->m_level) return;

    auto doActivate = [&](int id) {
        auto obj = playLayer->m_level->getObjectByID(id);
        if (!obj) {
            log::warn("Объект с ID={} не найден", id);
            return;
        }
        log::info("Активация триггера ID={}", id);

        if (auto trigger = typeinfo_cast<GameObject*>(obj)) {
            playLayer->activateTrigger(trigger);
        }
    };

    if (m_mode == Mode::Single) {
        doActivate(m_targetIDs.front());
    } else {
        for (int id : m_targetIDs) {
            doActivate(id);
        }
    }

    m_active = false;
}

void BeigeTrigger::onTouch() {
    if (m_type == TriggerType::TouchObject) activateTargets();
}

void BeigeTrigger::onPress() {
    if (m_type == TriggerType::PressScreen) activateTargets();
}

void BeigeTrigger::onAction(int actionKind) {
    if (m_type == TriggerType::ActionMove) {
        log::info("Action kind={}", actionKind);
        activateTargets();
    }
}