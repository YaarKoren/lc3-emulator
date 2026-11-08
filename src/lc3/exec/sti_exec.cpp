#include "lc3/exec/sti_exec.hpp"
#include "lc3/bit_utils.hpp"
#include "lc3/lc3_emulator.hpp"
#include "lc3/instr_utils.hpp"

namespace lc3 {


bool STIExec::execute(uint16_t instr, LC3Emulator& vm)
{
	auto [src, address] = InstrUtils::decode_pc_offset(instr, vm);

	uint16_t new_address = vm.memory_read(address);

	return InstrUtils::store_execute(new_address, src, vm);
}


} // namespace lc3
