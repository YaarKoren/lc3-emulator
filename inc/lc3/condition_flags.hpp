#ifndef COND_FLAGS_H
#define COND_FLAGS_H

#include <cstdint> // uint16_t

namespace lc3 {

enum class CondFlag {
	N,
	Z,
	P
};

class ConditionFlags {
public:
	ConditionFlags(CondFlag initial = CondFlag::Z);

	void update(uint16_t value);
 	CondFlag current() const;
	void set(CondFlag flag);

private:
	CondFlag m_current = CondFlag::Z;  // initialized with zero flag
};

inline CondFlag ConditionFlags::current() const
{
	return m_current;
}

inline void ConditionFlags::set(CondFlag flag)
{
    m_current = flag;
}


} // namespace lc3

#endif // COND_FLAGS_H
