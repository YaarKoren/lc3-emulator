#ifndef TRAP_EXEC_H
#define TRAP_EXEC_H

#include "lc3/i_instruction_executor.hpp"

namespace lc3 {

class TRAPExec : public IInstructionExecutor {
public:
	bool execute(uint16_t instr, LC3Emulator& vm) override;

private:
	void getc(LC3Emulator& vm);
	void out(LC3Emulator& vm);
	void puts(LC3Emulator& vm);
	void in(LC3Emulator& vm);
    void halt(LC3Emulator& vm);
};

} // namespace lc3

#endif // TRAP_EXEC_H
