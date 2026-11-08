#ifndef INSTR_UTILS_H
#define INSTR_UTILS_H

#include <cstdint> // uint16_t
#include <utility> // pair
#include <optional>
#include <functional> // function

namespace lc3 {

class LC3Emulator;

class InstrUtils {
public:

	/**
	 * update the condition flags based on the value
	 * @param value the value to check
	 * @param vm the emulator instance
	 */
	static void set_cc(uint16_t value, LC3Emulator& vm);

	/**
	 * extract register index (dest register, or src register) and address
	 * address is calculated by adding the sign-extended offset to the incremented PC
	 * for LD and ST instructions
	 * @return {register_index, address}
	 */
	static std::pair<uint16_t, uint16_t>
	decode_pc_offset(uint16_t instr, LC3Emulator& vm);

	/**
	 * extract register index (dest register, or src register) and address
	 * address is calculated by adding the sign-extended offset to the base register
	 * for LDR and STR instructions
	 * @return {register_index, address}
	 */
	static std::pair<uint16_t, uint16_t>
	decode_base_offset(uint16_t instr, LC3Emulator& vm);

	/**
	 * load value from memory and write it to the dest register
	 * also update the condition flags
	 * for LD, LDI,LDR instructions
	 */
	static void load_execute(uint16_t address, uint16_t dest, LC3Emulator& vm);

	/**
	 * read value from src register and store it to memory
	 * for ST, STI, STR instructions
	 * @return true on success, false on fail (fail to write to memory)
	 */
	static bool store_execute(uint16_t address, uint16_t src, LC3Emulator& vm);

	/**
	 * execute an arithmetic instruction (ADD, AND)
	 * @param instr the instruction to execute
	 * @param vm the emulator instance
	 * @param op the arithmetic operation to perform (e.g. for ADD, op is [](uint16_t a, uint16_t b) { return a + b; })
	 */
	static void arithmetic_execute(uint16_t instr,
					        LC3Emulator& vm,
                            std::function<uint16_t(uint16_t, uint16_t)> op);

private:

};





} // namespace lc3

#endif // INSTR_UTILS_H
