#include "lc3/exec/jmp_exec.hpp"
#include "lc3/bit_utils.hpp"
#include "lc3/lc3_emulator.hpp"
#include "lc3/instr_utils.hpp"

namespace lc3 {


bool JMPExec::execute(uint16_t instr, LC3Emulator& vm)
{
	uint16_t base_r = BitUtils::extract_bits(instr, 8, 6);
	vm.set_pc(vm.registers()[base_r]);

	return true;
}


} // namespace lc3
