#include "BeigeTrigger.hpp"

using namespace geode::prelude;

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
    if (!CCNode::init()) {
        return false;
    }

    auto background = CCLayerColor::create(ccColor4B{222, 184, 135, 255});
    if (!background) {
        return false;
    }

    background->setContentSize({80.f, 80.f});
    this->addChild(background);
    this->setContentSize({80.f, 80.f});
    this->setAnchorPoint({0.5f, 0.5f});

    return true;
}
