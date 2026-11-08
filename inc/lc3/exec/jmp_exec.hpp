#ifndef JMP_EXEC_H
#define JMP_EXEC_H

#include "lc3/i_instruction_executor.hpp"

namespace lc3 {

class JMPExec : public IInstructionExecutor {
public:
	bool execute(uint16_t instr, LC3Emulator& vm) override;
};

} // namespace lc3

#endif // JMP_EXEC_H
