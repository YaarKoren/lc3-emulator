#include "lc3/instruction_executor_registry.hpp"
#include "lc3/op_code.hpp"

#include "lc3/exec/add_exec.hpp"
#include "lc3/exec/and_exec.hpp"
#include "lc3/exec/br_exec.hpp"
#include "lc3/exec/jmp_exec.hpp"
#include "lc3/exec/jsr_exec.hpp"
#include "lc3/exec/ld_exec.hpp"
#include "lc3/exec/ldi_exec.hpp"
#include "lc3/exec/ldr_exec.hpp"
#include "lc3/exec/lea_exec.hpp"
#include "lc3/exec/not_exec.hpp"
//#include "lc3/exec/rti_exec.hpp"
#include "lc3/exec/st_exec.hpp"
#include "lc3/exec/sti_exec.hpp"
#include "lc3/exec/str_exec.hpp"
#include "lc3/exec/trap_exec.hpp"

namespace lc3 {

void InstructionExecuterRegistry::createExecutors()
{
    m_executors[static_cast<uint16_t>(OpCode::OP_ADD)] = std::make_unique<ADDExec>();
    m_executors[static_cast<uint16_t>(OpCode::OP_AND)] = std::make_unique<ANDExec>();
	m_executors[static_cast<uint16_t>(OpCode::OP_BR)] = std::make_unique<BRExec>();
	m_executors[static_cast<uint16_t>(OpCode::OP_JMP)] = std::make_unique<JMPExec>();
	m_executors[static_cast<uint16_t>(OpCode::OP_JSR)] = std::make_unique<JSRExec>();
	m_executors[static_cast<uint16_t>(OpCode::OP_LD)] = std::make_unique<LDExec>();
	m_executors[static_cast<uint16_t>(OpCode::OP_LDI)] = std::make_unique<LDIExec>();
	m_executors[static_cast<uint16_t>(OpCode::OP_LDR)] = std::make_unique<LDRExec>();
	m_executors[static_cast<uint16_t>(OpCode::OP_LEA)] = std::make_unique<LEAExec>();
	m_executors[static_cast<uint16_t>(OpCode::OP_NOT)] = std::make_unique<NOTExec>();
	//m_executors[static_cast<uint16_t>(OpCode::OP_RTI)] = std::make_unique<RTIExec>();
	m_executors[static_cast<uint16_t>(OpCode::OP_ST)] = std::make_unique<STExec>();
	m_executors[static_cast<uint16_t>(OpCode::OP_STI)] = std::make_unique<STIExec>();
	m_executors[static_cast<uint16_t>(OpCode::OP_STR)] = std::make_unique<STRExec>();
	m_executors[static_cast<uint16_t>(OpCode::OP_TRAP)] = std::make_unique<TRAPExec>();
}

IInstructionExecutor*
InstructionExecuterRegistry::get_executor(uint16_t opcode) const
{
	auto it = m_executors.find(opcode);
	if (it == m_executors.end())
	{
		return nullptr;
	}

	return it->second.get();
}


} // namespace lc3




