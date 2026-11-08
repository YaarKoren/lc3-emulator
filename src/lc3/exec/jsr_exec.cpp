#include "lc3/exec/jsr_exec.hpp"
#include "lc3/bit_utils.hpp"
#include "lc3/lc3_emulator.hpp"
#include "lc3/instr_utils.hpp"

namespace lc3 {


bool JSRExec::execute(uint16_t instr, LC3Emulator& vm)
{

	bool offset_flag = BitUtils::get(instr, 11);

	uint16_t new_pc;

	if (offset_flag) {
		uint16_t offset = BitUtils::extract_bits(instr, 10,	 0);
		offset = BitUtils::sign_extend(offset, 11);
		new_pc= vm.pc() + offset;
	} else {
		uint16_t base_r = BitUtils::extract_bits(instr, 8, 6);
		new_pc = vm.registers()[base_r];
	}

	vm.registers()[7] = vm.pc();
	vm.set_pc(new_pc);
	return true;
}


} // namespace lc3
