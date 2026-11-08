#include "lc3/registers.hpp"

namespace lc3 {

std::optional<uint16_t> Registers::get (uint16_t index)
{
	if (index >= REGISTER_COUNT) {
		return std::nullopt;
	}

	return m_registers[index];
}

bool Registers::set(uint16_t index, uint16_t value)
{
	if (index >= REGISTER_COUNT) {
		return false;
	}

	m_registers[index] = value;
	return true;
}


bool Registers::is_valid_register_index(uint16_t index)
{
	if (index >= REGISTER_COUNT) {
		return false;
	}
	return true;
}




} // namespace lc3
