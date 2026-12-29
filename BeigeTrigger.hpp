#pragma once
#include <Geode/Geode.hpp>
#include <Geode/binding/GameObject.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/PlayLayer.hpp>

using namespace geode::prelude;

class BeigeTrigger : public cocos2d::CCNode {
public:
    enum class Mode { Single = 0, Multiple = 1 };
    enum class TriggerType { TouchObject = 0, PressScreen = 1, ActionMove = 2 };

    Mode m_mode = Mode::Single;
    TriggerType m_type = TriggerType::TouchObject;
    std::vector<int> m_targetIDs;
    bool m_active = true;

    static BeigeTrigger* create();
    bool init() override;

    void setMode(Mode mode) { m_mode = mode; }
    Mode getMode() const { return m_mode; }

    void setTriggerType(TriggerType type) { m_type = type; }
    TriggerType getTriggerType() const { return m_type; }

    void setTargetIDs(const std::vector<int>& ids) { m_targetIDs = ids; }
    std::vector<int> getTargetIDs() const { return m_targetIDs; }

    void activateTargets();
    void onTouch();
    void onPress();
    void onAction(int actionKind);
};