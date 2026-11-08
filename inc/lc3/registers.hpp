#ifndef REGISTERS_H
#define REGISTERS_H

#include <cstdint> // uint16_t
#include <array>
#include <optional>
#include <cstddef> // size_t

namespace lc3 {

class Registers {
public:
	std::optional<uint16_t> get(uint16_t index);
	bool set(uint16_t index, uint16_t value);


	static bool is_valid_register_index(uint16_t index);


	/**
	 * this functions should be called with a valid registers index
	 * @note Calling this function with non valid index results in UB.
	 */
	uint16_t& operator[](uint16_t index);
	const uint16_t& operator[](uint16_t index) const;

private:
	static constexpr int REGISTER_COUNT = 8;
	std::array<uint16_t, REGISTER_COUNT> m_registers {}; // initialized with zeros
};

inline uint16_t& Registers::operator[](uint16_t index)
{
	return m_registers[index];
}

inline const uint16_t& Registers::operator[](uint16_t index) const
{
	return m_registers[index];
}


} // namespace lc3

#endif // REGISTERS_H
