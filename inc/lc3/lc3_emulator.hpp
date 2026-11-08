#ifndef LC3_EMULATOR_H
#define LC3_EMULATOR_H

#include "lc3/memory.hpp"
#include "lc3/registers.hpp"
#include "lc3/condition_flags.hpp"
#include "lc3/i_instruction_executor.hpp"
#include "lc3/instruction_executor_registry.hpp"
#include "lc3/program_loader.hpp"
#include "lc3/io_device.hpp"

#include <cstdint> // uint16_t
#include <string>
#include <unordered_map>
#include <memory> // unique_ptr
#include <optional>
#include <iostream>

namespace lc3 {

class LC3Emulator {
public:
	LC3Emulator();
	~LC3Emulator() = default;

	LC3Emulator(const LC3Emulator&) = delete;
	LC3Emulator& operator=(const LC3Emulator&) = delete;
	
	LC3Emulator(LC3Emulator&&) = default;
	LC3Emulator& operator=(LC3Emulator&&) = default;

	LoadError load_program(const std::string& path);

	void run();
	void run_raw_mode();
	
	bool execute_one_intsr(uint16_t instr);
	bool step();
	
	Memory& memory();
	Registers& registers();
	ConditionFlags& flags();
	uint16_t pc();
	bool is_running();

	void set_pc(uint16_t word);
	void set_running(); // sets m_running to true
	void halt(); // sets m_running to false

	uint16_t memory_read(uint16_t address);
	bool memory_write(uint16_t address, uint16_t value);

    uint16_t input_read();
	void output_write(uint16_t word);
	void output_write(const std::string& str);

private:
	Memory m_memory;
	Registers m_registers;
	ConditionFlags m_flags;
	uint16_t m_pc;
	bool m_running;

	InstructionExecuterRegistry m_executor_registry;

	std::unique_ptr<IODevice> m_io;
};

inline Memory& LC3Emulator::memory()
{
	return m_memory;
}

inline Registers& LC3Emulator::registers()
{
	return m_registers;
}

inline ConditionFlags& LC3Emulator::flags()
{
	return m_flags;
}

inline uint16_t LC3Emulator::pc()
{
	return m_pc;
}

inline void LC3Emulator::set_pc(uint16_t word)
{
	m_pc = word;
}

inline void LC3Emulator::halt()
{
	m_running = false;
}

inline void LC3Emulator::set_running()
{
	m_running = true;
}

inline bool LC3Emulator::is_running()
{
	return m_running;
}

inline LoadError LC3Emulator::load_program(const std::string& path)
{
	return ProgramLoader::load_program(path, *this);
}

inline uint16_t LC3Emulator::input_read() 
{
	return m_io->input_read();
}

inline void LC3Emulator::output_write(uint16_t word)
{
	m_io->output_write(word);
}

inline void LC3Emulator::output_write(const std::string& str)
{
	m_io->output_write(str);
}

} // namespace lc3

#endif // LC3_EMULATOR_H
