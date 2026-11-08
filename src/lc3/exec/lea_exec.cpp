#include "lc3/exec/lea_exec.hpp"
#include "lc3/bit_utils.hpp"
#include "lc3/lc3_emulator.hpp"
#include "lc3/instr_utils.hpp"

#include <iostream>

namespace lc3 {


bool LEAExec::execute(uint16_t instr, LC3Emulator& vm)
{
	uint16_t dest = BitUtils::extract_bits(instr, 11, 9);

	uint16_t pc = vm.pc();
	// (after reading the instr, the pc is already incremented)

	uint16_t offset = BitUtils::extract_bits(instr, 8, 0);
	offset = BitUtils::sign_extend(offset, 9);

	uint16_t value = pc + offset;

	InstrUtils::set_cc(value, vm);

	vm.registers()[dest] = value;

	return true;
}






} // namespace lc3
