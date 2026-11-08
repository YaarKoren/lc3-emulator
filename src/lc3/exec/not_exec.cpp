#include "lc3/exec/not_exec.hpp"
#include "lc3/bit_utils.hpp"
#include "lc3/lc3_emulator.hpp"
#include "lc3/instr_utils.hpp"

namespace lc3 {

bool NOTExec::execute(uint16_t instr, LC3Emulator& vm)
{
	uint16_t dest = BitUtils::extract_bits(instr, 11, 9);
	uint16_t source = BitUtils::extract_bits(instr, 8, 6);

	uint16_t value = ~vm.registers()[source];

	InstrUtils::set_cc(value, vm);

	vm.registers()[dest] = value;

	return true;
}


} // namespace lc3
