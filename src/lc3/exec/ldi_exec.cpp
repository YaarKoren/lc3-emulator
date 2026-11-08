#include "lc3/exec/ldi_exec.hpp"
#include "lc3/bit_utils.hpp"
#include "lc3/lc3_emulator.hpp"
#include "lc3/instr_utils.hpp"

namespace lc3 {


bool LDIExec::execute(uint16_t instr, LC3Emulator& vm)
{
	auto [dest, address] = InstrUtils::decode_pc_offset(instr, vm);

	uint16_t new_address = vm.memory_read(address);

	InstrUtils::load_execute(new_address, dest, vm);

	return true;
}

} // namespace lc3
