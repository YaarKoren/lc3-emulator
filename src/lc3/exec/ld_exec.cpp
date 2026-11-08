#include "lc3/exec/ld_exec.hpp"
#include "lc3/bit_utils.hpp"
#include "lc3/lc3_emulator.hpp"
#include "lc3/instr_utils.hpp"

namespace lc3 {

bool LDExec::execute(uint16_t instr, LC3Emulator& vm)
{
	auto [dest, address] = InstrUtils::decode_pc_offset(instr, vm);

	InstrUtils::load_execute(address, dest, vm);

	return true;
}

} // namespace lc3
