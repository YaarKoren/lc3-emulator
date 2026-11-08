#include "lc3/exec/st_exec.hpp"
#include "lc3/bit_utils.hpp"
#include "lc3/lc3_emulator.hpp"
#include "lc3/instr_utils.hpp"

namespace lc3 {


bool STExec::execute(uint16_t instr, LC3Emulator& vm)
{
	auto [src, address] = InstrUtils::decode_pc_offset(instr, vm);

	return InstrUtils::store_execute(address, src, vm);
}


} // namespace lc3
