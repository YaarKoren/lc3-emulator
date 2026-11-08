#include "lc3/exec/br_exec.hpp"
#include "lc3/bit_utils.hpp"
#include "lc3/lc3_emulator.hpp"

namespace lc3 {

bool BRExec::execute(uint16_t instr, LC3Emulator& vm)
{
	//check if should branch
	bool branch = false;

	bool N_flag = BitUtils::get(instr, 11);

	bool Z_flag = BitUtils::get(instr, 10);

	bool P_flag = BitUtils::get(instr, 9);

	CondFlag actual_flag = vm.flags().current();

	if ( (N_flag && actual_flag == CondFlag::N) ||
		 (Z_flag && actual_flag == CondFlag::Z) ||
		 (P_flag && actual_flag == CondFlag::P)  ){
			
			branch = true;

	}

	// (after reading the instr, the pc is already incremented)
	uint16_t pc = vm.pc();

	if (branch) {
		uint16_t offset = BitUtils::extract_bits(instr, 8, 0);
		offset = BitUtils::sign_extend(offset, 9);

		uint16_t new_pc = pc + offset;

		vm.set_pc(new_pc);
	}

	return true;
}




} // namespace lc3
