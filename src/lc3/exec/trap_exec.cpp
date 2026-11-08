#include "lc3/exec/trap_exec.hpp"
#include "lc3/bit_utils.hpp"
#include "lc3/lc3_emulator.hpp"

#include <iostream>
#include <termios.h>

namespace lc3 {

bool TRAPExec::execute(uint16_t instr, LC3Emulator& vm)
{
	uint8_t trap_vector = BitUtils::extract_bits(instr, 7, 0);

	switch (trap_vector) {
		case 0x20:  // GETC
			getc(vm);
			return true;

		case 0x21:  // OUT
			out(vm);
			return true;

		case 0x22:  // PUTS
			puts(vm);
			return true;

		case 0x23:  // IN
			in(vm);
			return true;

		case 0x25:  // HALT
			halt(vm);
			return true;

		default:
			return false;
	}

}

/* ===================== halt ===================== */
void TRAPExec::halt(LC3Emulator& vm)
{
	vm.halt();
}

/* ===================== puts ===================== */
void TRAPExec::puts(LC3Emulator& vm)
{
	uint16_t address = vm.registers()[0];

	while (true) {
        uint16_t c = vm.memory_read(address);
        if (c == 0x0000) break;
		vm.output_write(c);
        ++address;
    }
}

/* ===================== getc ===================== */
void TRAPExec::getc(LC3Emulator& vm)
{
	uint16_t input = vm.input_read();

	// mask to clear the high eight bits of R0
	uint16_t mask = 0x00FF; // 0000 0000 1111 1111

	vm.registers()[0] = input & mask;
}

/* ===================== out ===================== */
void TRAPExec::out(LC3Emulator& vm)
{
	vm.output_write(vm.registers()[0]);
}

/* ===================== in ===================== */
void TRAPExec::in(LC3Emulator& vm)
{
	vm.output_write("Input a character:\n");

    // read one char without Enter
    uint16_t input = vm.input_read();

	// mask to clear the high eight bits of R0
	uint16_t mask = 0x00FF; // 0000 0000 1111 1111

    vm.registers()[0] = input & mask;

	// echo
	vm.output_write(input);
	vm.output_write("\n");
}

} // namespace lc3
