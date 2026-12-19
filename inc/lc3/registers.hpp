#ifndef REGISTERS_H
#define REGISTERS_H

#include <cstdint> // uint16_t
#include <array>
#include <optional>
#include <cstddef> // size_t

namespace lc3 {

/**
 * The 8 general-purpose registers of the LC-3 (R0–R7), each 16 bits wide.
 *
 * Offers two ways to access a register:
 *  - get() / set():  checked access. Validate the index and report failure
 *                    instead of crashing. Use when the index is not trusted.
 *  - operator[]:     unchecked, fast access (regs[3]). Use only when the index
 *                    is already known to be valid, e.g. a 3-bit field decoded
 *                    from an instruction, which is always 0–7.
 */	
class Registers {
public:
	/// Returns the value of register 'index', or std::nullopt if the index is invalid.
	std::optional<uint16_t> get(uint16_t index);

	/// Writes `value` to register 'index'. Returns false if the index is invalid.
	bool set(uint16_t index, uint16_t value);

	/// True if 'index' refers to an existing register (0–7).
	static bool is_valid_register_index(uint16_t index);

	/**
	 * Direct access to a register, allowing both read and write: regs[1] = 5;
	 * @note No bounds check: calling with an invalid index is undefined behavior.
	 */
	uint16_t& operator[](uint16_t index);

	/// Read-only version of operator[], used when the Registers object is const.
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
