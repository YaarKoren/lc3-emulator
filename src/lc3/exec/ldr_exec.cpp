#include "lc3/exec/ldr_exec.hpp"
#include "lc3/bit_utils.hpp"
#include "lc3/lc3_emulator.hpp"
#include "lc3/instr_utils.hpp"

#include <iostream>
namespace lc3 {


bool LDRExec::execute(uint16_t instr, LC3Emulator& vm)
{
	auto [dest, address] = InstrUtils::decode_base_offset(instr, vm);

	InstrUtils::load_execute(address, dest, vm);

	return true;
}


} // namespace lc3
