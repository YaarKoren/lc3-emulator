#include "lc3/instr_utils.hpp"
#include "lc3/bit_utils.hpp"
#include "lc3/lc3_emulator.hpp"

namespace lc3 {

void InstrUtils::set_cc(uint16_t value, LC3Emulator& vm)
{
	vm.flags().update(value);
}

std::pair<uint16_t, uint16_t>
InstrUtils::decode_pc_offset(uint16_t instr, LC3Emulator& vm)
{
	uint16_t register_index = BitUtils::extract_bits(instr, 11, 9);

	uint16_t offset = BitUtils::extract_bits(instr, 8, 0);
	offset = BitUtils::sign_extend(offset, 9);

	// (after reading the instr, the pc is already incremented)
	uint16_t pc = vm.pc();

	uint16_t address = pc + offset;

	return {register_index, address};
}

std::pair<uint16_t, uint16_t>
InstrUtils::decode_base_offset(uint16_t instr, LC3Emulator& vm)
{
	uint16_t register_index = BitUtils::extract_bits(instr, 11, 9);

	uint16_t base = BitUtils::extract_bits(instr, 8, 6);

	uint16_t offset = BitUtils::extract_bits(instr, 5, 0);
	offset = BitUtils::sign_extend(offset, 6);

	uint16_t address = vm.registers()[base] + offset;

	return {register_index, address};
}


void InstrUtils::load_execute(uint16_t address, uint16_t dest, LC3Emulator& vm)
{
	uint16_t value = vm.memory_read(address);

	set_cc(value, vm);

	vm.registers()[dest] = value;
}

bool InstrUtils::store_execute(uint16_t address, uint16_t src, LC3Emulator& vm)
{
	uint16_t value = vm.registers()[src];

	if (!vm.memory_write(address, value)) {
		return false;
	}

	return true;
}

void InstrUtils::arithmetic_execute(uint16_t instr,
							        LC3Emulator& vm,
                                    std::function<uint16_t(uint16_t, uint16_t)> op)

{
	uint16_t dest = BitUtils::extract_bits(instr, 11, 9);
	uint16_t source_1 = BitUtils::extract_bits(instr, 8, 6);

	bool imm_flag = BitUtils::get(instr, 5);

	uint16_t value;

	if (imm_flag) {
		uint16_t imm = BitUtils::extract_bits(instr, 4, 0);
		imm = BitUtils::sign_extend(imm, 5);
		value = op(vm.registers()[source_1], imm);
	} else {
		uint16_t source_2 = BitUtils::extract_bits(instr, 2 , 0);
		value = op(vm.registers()[source_1], vm.registers()[source_2]);
	}

	set_cc(value, vm);

	vm.registers()[dest] = value;
}

} // namespace lc3
