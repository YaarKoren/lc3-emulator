#ifndef LDR_EXEC_H
#define LDR_EXEC_H

#include "lc3/i_instruction_executor.hpp"

namespace lc3 {

class LDRExec : public IInstructionExecutor {
public:
	bool execute(uint16_t instr, LC3Emulator& vm) override;
};

} // namespace lc3

#endif // LDR_EXEC_H
