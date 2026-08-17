#include "DFlipFlopModel.h"

namespace Core {

DFlipFlopModel::DFlipFlopModel()
    : m_previousClock(LogicLevel::Low)
    , m_q(LogicLevel::Low)
{
}

void DFlipFlopModel::updateClock(LogicLevel newClockLevel, LogicLevel dInput, QString *warningOut)
{
    const bool risingEdge = (m_previousClock == LogicLevel::Low && newClockLevel == LogicLevel::High);

    if (risingEdge) {
        if (dInput == LogicLevel::Undefined && warningOut)
            *warningOut = LogicReference::floatingInputWarning();
        m_q = dInput;
    }

    m_previousClock = newClockLevel;
}

void DFlipFlopModel::reset()
{
    m_previousClock = LogicLevel::Low;
    m_q = LogicLevel::Low;
}

} // namespace Core
