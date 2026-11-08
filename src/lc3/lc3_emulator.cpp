#include "lc3/lc3_emulator.hpp"
#include "lc3/op_code.hpp"
#include "lc3/bit_utils.hpp"
#include "lc3/program_loader.hpp"
#include "lc3/console_io.hpp"

#include <iostream>
#include <termios.h>

namespace lc3 {

LC3Emulator::LC3Emulator()
: m_memory{}
, m_registers{}
, m_flags(CondFlag::Z)
, m_pc(0x3000)
, m_running(false)
, m_executor_registry{}
, m_io(std::make_unique<ConsoleIO>())
{
    m_executor_registry.createExecutors();
}

/* ===================== run ===================== */
// no raw mode
void LC3Emulator::run()
{
    set_running();
    while (is_running()) {
        bool res = step();
        if (!res) {
            halt();  // stop on error
        }
    }
}

// raw mode
void LC3Emulator::run_raw_mode()
{ 
	// save original terminal state
    struct termios original;
    tcgetattr(0, &original);

	// set raw mode
    struct termios raw = original;
    raw.c_lflag &= ~(ICANON | ECHO); // disable buffering + echo
    tcsetattr(0, TCSANOW, &raw);

	run();

	// restore terminal
    tcsetattr(0, TCSANOW, &original);
}

/* ===================== step ===================== */
bool LC3Emulator::step()
{
    // fetch
    uint16_t instr = memory_read(m_pc++);

    // decode + execute
    return execute_one_intsr(instr);
}

/* ===================== execute_one_intsr ===================== */
bool LC3Emulator::execute_one_intsr(uint16_t instr)
{
	uint16_t opcode = BitUtils::extract_bits(instr, 15, 12);

	IInstructionExecutor* executor = m_executor_registry.get_executor(opcode);

	if (!executor) {
		std::cout << "no such opcode :(" << "\n";
		return false;
	}

	return executor->execute(instr, *this);
}

/* ===================== memory read & write ===================== */
uint16_t LC3Emulator::memory_read(uint16_t address)
{
	// handle special address reading: getting input
	// a program may check this address for input
	if (address == 0xFE00) {
		if (m_io->input_ready()) {
			return static_cast<uint16_t>(1u << 15);
		} else {
			return uint16_t{0};
		}
	}

	if (address == 0xFE02) {
		return input_read();
	}

	return memory().read(address);
}

bool LC3Emulator::memory_write(uint16_t address, uint16_t value) 
{
	return memory().write(address, value);
}

} // namespace lc3
