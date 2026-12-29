#pragma once

#include <Geode/Geode.hpp>
#include <vector>

class BeigeTrigger final : public cocos2d::CCNode {
public:
    enum class Mode {
        Single,
        Multiple
    };

    enum class TriggerType {
        TouchObject,
        PressScreen,
        ActionMove
    };

    static BeigeTrigger* create();

    bool init() override;

    void setMode(Mode mode) { m_mode = mode; }
    Mode getMode() const { return m_mode; }

    void setTriggerType(TriggerType type) { m_type = type; }
    TriggerType getTriggerType() const { return m_type; }

    void setTargetIDs(std::vector<int> const& ids) { m_targetIDs = ids; }
    std::vector<int> const& getTargetIDs() const { return m_targetIDs; }

private:
    Mode m_mode = Mode::Single;
    TriggerType m_type = TriggerType::TouchObject;
    std::vector<int> m_targetIDs;
};
