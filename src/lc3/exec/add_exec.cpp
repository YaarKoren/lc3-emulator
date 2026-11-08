#include "lc3/exec/add_exec.hpp"
#include "lc3/bit_utils.hpp"
#include "lc3/lc3_emulator.hpp"
#include "lc3/instr_utils.hpp"

namespace lc3 {


bool ADDExec::execute(uint16_t instr, LC3Emulator& vm)
{
	InstrUtils::arithmetic_execute(instr, vm,
										  [](uint16_t a, uint16_t b) {
										      return a + b;
										  });

	return true;
}




} // namespace lc3
