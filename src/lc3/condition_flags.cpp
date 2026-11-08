#include "lc3/condition_flags.hpp"

namespace lc3 {

ConditionFlags::ConditionFlags(CondFlag initial)
: m_current(initial)
{

}

void ConditionFlags::update(uint16_t value)
{
    if (value >> 15 == 1) { // bit 15 is 1 ==> value is negative
        m_current = CondFlag::N;
    } else if (value == 0) {
        m_current = CondFlag::Z;
    } else {
        m_current = CondFlag::P;
    }
}

} // namespace lc3
