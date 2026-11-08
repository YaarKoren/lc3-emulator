#ifndef OP_CODE_H
#define OP_CODE_H

namespace lc3 {

#include <cstdint> // uint16_t

enum class OpCode : uint16_t {
    OP_ADD  = 0b0001,
    OP_AND  = 0b0101,
	OP_BR = 0b0000,
	OP_JMP = 0B1100,
	OP_JSR  = 0b0100,
	OP_LD = 0b0010,
	OP_LDI = 0b1010,
	OP_LDR = 0b0110,
	OP_LEA  = 0b1110,
    OP_NOT  = 0b1001,
	OP_RTI = 0B1000,
	OP_ST = 0b0011,
	OP_STI = 0b1011,
	OP_STR = 0b0111,
	OP_TRAP = 0b1111
};


} // namespace lc3

#endif // OP_CODE_H
