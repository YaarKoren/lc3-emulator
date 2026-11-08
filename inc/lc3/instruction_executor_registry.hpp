#ifndef INSTRCUTION_EXECUTOR_REGISTRY_H
#define INSTRCUTION_EXECUTOR_REGISTRY_H

#include "lc3/i_instruction_executor.hpp"

#include <unordered_map>
#include <memory> // unique_ptr

namespace lc3 {

class InstructionExecuterRegistry {
public:
	InstructionExecuterRegistry() = default;
    ~InstructionExecuterRegistry() = default;

    InstructionExecuterRegistry(const InstructionExecuterRegistry&) = delete;
    InstructionExecuterRegistry& operator=(const InstructionExecuterRegistry&) = delete;

    InstructionExecuterRegistry(InstructionExecuterRegistry&&) = default;
    InstructionExecuterRegistry& operator=(InstructionExecuterRegistry&&) = default;

    void createExecutors();
	IInstructionExecutor* get_executor(uint16_t opcode) const;

private:
	std::unordered_map<uint16_t, std::unique_ptr<IInstructionExecutor>> m_executors;
};


} // namespace lc3

#endif // INSTRCUTION_EXECUTOR_REGISTRY_H
