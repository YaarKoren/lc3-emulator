#ifndef I_INSTRCUTION_EXECUTOR_H
#define I_INSTRCUTION_EXECUTOR_H

#include <optional>
#include <cstdint> // uint16_t

namespace lc3 {

class LC3Emulator;

class IInstructionExecutor {
public:

	// pure virtual
	virtual bool execute(uint16_t instr, LC3Emulator& vm) = 0;

	virtual ~IInstructionExecutor() = default;

private:

};





} // namespace lc3

#endif // I_INSTRCUTION_EXECUTOR_H
