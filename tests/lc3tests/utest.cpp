#include "mu_test.h"

#include "lc3/bit_utils.hpp"
#include "lc3/lc3_emulator.hpp"
#include "lc3/exec/add_exec.hpp" // check directly, without emulator

#include <iostream>
#include <fstream> //

BEGIN_TEST(test_bit_get)
	using namespace lc3;
	uint16_t word = 0b0001101010000011;

	for (int i = 0; i < 16; i++) {
    	bool expected = (word >> i) & 1;
    	bool res = BitUtils::get(word, i);
    	ASSERT_THAT(res == expected);
	}
END_TEST

BEGIN_TEST(test_bit_set)
	using namespace lc3;
	uint16_t word = 0b0001101010000011;
	uint16_t changed = BitUtils::set(word, 4, 1);
	ASSERT_THAT(BitUtils::get(changed, 4) == 1);

	for (int i = 0; i < 16; i++) {
    	bool expected = (changed >> i) & 1;
		ASSERT_THAT(BitUtils::get(changed, i) == expected);
	}
END_TEST


BEGIN_TEST(test_bit_flip)
	using namespace lc3;
	uint16_t word = 0b0001101010000011;

	uint16_t changed = BitUtils::flip(word, 4);
	ASSERT_THAT(BitUtils::get(changed, 4) == 1);

	for (int i = 0; i < 16; i++) {
    	bool expected = (changed >> i) & 1;
		ASSERT_THAT(BitUtils::get(changed, i) == expected);
	}

	changed = BitUtils::flip(changed, 4);
	ASSERT_THAT(BitUtils::get(changed, 4) == 0);

	for (int i = 0; i < 16; i++) {
    	bool expected = (changed >> i) & 1;
		ASSERT_THAT(BitUtils::get(changed, i) == expected);
	}
END_TEST


BEGIN_TEST(test_bit_extract_bits)
	using namespace lc3;
	uint16_t word = 0b0000000001011000;
	uint16_t extract = BitUtils::extract_bits(word, 6 ,3);
	ASSERT_THAT(extract == 0b1011);
	ASSERT_THAT(extract == 11);
END_TEST


BEGIN_TEST(test_bit_sign_extend)
	using namespace lc3;

	uint16_t result = BitUtils::sign_extend(0b00001, 5);
	ASSERT_THAT(result == 1);

	result = BitUtils::sign_extend(0b10001, 5);
	ASSERT_THAT(result == (uint16_t)-15);

	result = BitUtils::sign_extend(0b11111, 5);
	ASSERT_THAT(result == (uint16_t)-1);

END_TEST


BEGIN_TEST(test_registers_square_brackets)
	using namespace lc3;
	LC3Emulator emulator;
	ASSERT_THAT(emulator.registers()[0] == 0);
	emulator.registers()[0] = 1;
	ASSERT_THAT(emulator.registers()[0] == 1);
END_TEST


BEGIN_TEST(test_registers_get)
	using namespace lc3;
	LC3Emulator emulator;
	emulator.registers()[0] = 1;
	ASSERT_THAT(emulator.registers().get(0).has_value() == true);
	ASSERT_THAT(emulator.registers().get(0).value() == 1);

	ASSERT_THAT(emulator.registers().get(10).has_value() == false);

	ASSERT_THAT(emulator.registers().get(-4).has_value() == false);
END_TEST

BEGIN_TEST(test_registers_set)
	using namespace lc3;
	LC3Emulator emulator;
	emulator.registers().set(0, 1);
	ASSERT_THAT(emulator.registers().get(0).has_value() == true);
	ASSERT_THAT(emulator.registers().get(0).value() == 1);

	ASSERT_THAT(emulator.registers().set(10, 1) == false);

	ASSERT_THAT(emulator.registers().set(-4, 1) == false);
END_TEST

BEGIN_TEST(test_add_exec_two_registers_res_negative)
	using namespace lc3;
	LC3Emulator emulator;
	emulator.registers()[0] = 1;
	ASSERT_THAT(emulator.registers()[0] == 1);
	emulator.registers()[1] = -2;
	ASSERT_THAT(static_cast<int16_t>(emulator.registers()[1]) == -2);


	ADDExec executor;
	// add, dest = 3, source_1 = 0, source_2 = 1
	uint16_t instr = 0b0001011000000001;
	bool res = executor.execute(instr, emulator);
	ASSERT_THAT(res);
	ASSERT_THAT(static_cast<int16_t>(emulator.registers()[3]) == -1);

	ASSERT_THAT(emulator.flags().current() == CondFlag::N);
	//std::cout << "cond flag is is: " <<  static_cast<int>(emulator.flags().current()) << "\n";
END_TEST


BEGIN_TEST(test_add_exec_two_registers_res_zero)
	using namespace lc3;
	LC3Emulator emulator;
	emulator.registers()[0] = 1;
	ASSERT_THAT(emulator.registers()[0] == 1);
	emulator.registers()[1] = -1;
	ASSERT_THAT(static_cast<int16_t>(emulator.registers()[1]) == -1);


	ADDExec executor;
	// add, dest = 3, source_1 = 0, source_2 = 1
	uint16_t instr = 0b0001011000000001;
	uint16_t res = executor.execute(instr, emulator);
	ASSERT_THAT(res);
	ASSERT_THAT(static_cast<int16_t>(emulator.registers()[3]) == 0);

	ASSERT_THAT(emulator.flags().current() == CondFlag::Z);
	//std::cout << "cond flag is is: " <<  static_cast<int>(emulator.flags().current()) << "\n";
END_TEST

BEGIN_TEST(test_add_exec_two_registers_res_poisitive)
	using namespace lc3;
	LC3Emulator emulator;
	emulator.registers()[0] = 1;
	ASSERT_THAT(emulator.registers()[0] == 1);
	emulator.registers()[1] = 41;
	ASSERT_THAT(static_cast<int16_t>(emulator.registers()[1]) == 41);


	ADDExec executor;
	// add, dest = 3, source_1 = 0, source_2 = 1
	uint16_t instr = 0b0001011000000001;
	uint16_t res = executor.execute(instr, emulator);
	ASSERT_THAT(res);
	ASSERT_THAT(static_cast<int16_t>(emulator.registers()[3]) == 42);

	ASSERT_THAT(emulator.flags().current() == CondFlag::P);
	//std::cout << "cond flag is is: " <<  static_cast<int>(emulator.flags().current()) << "\n";
END_TEST


BEGIN_TEST(test_add_exec_register_and_imm_res_negative)
	using namespace lc3;
	LC3Emulator emulator;
	emulator.registers()[0] = 1;
	ASSERT_THAT(emulator.registers()[0] == 1);


	ADDExec executor;
	// add, dest = 3, source_1 = 0, imm = -2
	// -2 = 11110
	uint16_t instr = 0b0001011000111110;
	uint16_t res = executor.execute(instr, emulator);
	ASSERT_THAT(res);
	ASSERT_THAT(static_cast<int16_t>(emulator.registers()[3]) == -1);

	ASSERT_THAT(emulator.flags().current() == CondFlag::N);
	//std::cout << "cond flag is is: " <<  static_cast<int>(emulator.flags().current()) << "\n";
END_TEST

BEGIN_TEST(test_add_exec_register_and_imm_res_zero)
	using namespace lc3;
	LC3Emulator emulator;
	emulator.registers()[0] = 1;
	ASSERT_THAT(emulator.registers()[0] == 1);


	ADDExec executor;
	// add, dest = 3, source_1 = 0, imm = -1
	// -1 = 11111
	uint16_t instr = 0b0001011000111111;
	uint16_t res = executor.execute(instr, emulator);
	ASSERT_THAT(res);
	ASSERT_THAT(static_cast<int16_t>(emulator.registers()[3]) == 0);

	ASSERT_THAT(emulator.flags().current() == CondFlag::Z);
	//std::cout << "cond flag is is: " <<  static_cast<int>(emulator.flags().current()) << "\n";
END_TEST

BEGIN_TEST(test_add_exec_register_and_imm_res_positive)
using namespace lc3;
	LC3Emulator emulator;
	emulator.registers()[0] = 1;
	ASSERT_THAT(emulator.registers()[0] == 1);


	ADDExec executor;
	// add, dest = 3, source_1 = 0, imm = 15
	// 15 = 01111
	uint16_t instr = 0b0001011000101111;
	uint16_t res = executor.execute(instr, emulator);
	ASSERT_THAT(res);
	ASSERT_THAT(static_cast<int16_t>(emulator.registers()[3]) == 16);

	ASSERT_THAT(emulator.flags().current() == CondFlag::P);
	//std::cout << "cond flag is is: " <<  static_cast<int>(emulator.flags().current()) << "\n";
END_TEST


BEGIN_TEST(test_emulator_one_instr_add)
using namespace lc3;
	LC3Emulator emulator;
	emulator.registers()[0] = 1;
	ASSERT_THAT(emulator.registers()[0] == 1);

	// add, dest = 3, source_1 = 0, imm = 15
	// 15 = 101111
	uint16_t instr = 0b0001011000101111;

	uint16_t res = emulator.execute_one_intsr(instr);

	ASSERT_THAT(res);
	ASSERT_THAT(static_cast<int16_t>(emulator.registers()[3]) == 16);

	ASSERT_THAT(emulator.flags().current() == CondFlag::P);
	//std::cout << "cond flag is is: " <<  static_cast<int>(emulator.flags().current()) << "\n";
END_TEST

BEGIN_TEST(test_emulator_one_instr_lea)
	using namespace lc3;
	LC3Emulator emulator;

	// lea opcode = 1110
	// dest = 5 = 101
	// offset = 110101111
	// instr = 0b 1110 101 110101111;
	uint16_t instr = 0b1110101110101111;

	uint16_t incremented_pc = 0b0100000000011001;
	emulator.set_pc(incremented_pc);

	bool res = emulator.execute_one_intsr(instr);

	ASSERT_THAT(res);
	ASSERT_THAT((emulator.registers()[5]) == 0b0011111111001000);

	//std::cout << "registers()[5]: " << emulator.registers()[5] << "\n";

	ASSERT_THAT(emulator.flags().current() == CondFlag::P);
	//std::cout << "cond flag is is: " <<  static_cast<int>(emulator.flags().current()) << "\n";
END_TEST

BEGIN_TEST(test_load_program_file_not_found)
	using namespace lc3;
	LC3Emulator emulator;
	ASSERT_THAT(emulator.load_program("not_exist.bin") == LoadError::FileOpenError);
END_TEST

BEGIN_TEST(test_load_program_one_instr)
	using namespace lc3;
	std::ofstream file("test.bin", std::ios::binary);

	// write in Big Endian
	// start address = 0x3000
	file.put(0x30); file.put(0x00);

	// one instr
	file.put(0x10); file.put(0x00);

	file.close();

	LC3Emulator emulator;
	LoadError res = emulator.load_program("test.bin");
	ASSERT_THAT(res == LoadError::Success);
	ASSERT_THAT(emulator.pc() == 0x3000);
	ASSERT_THAT(emulator.memory_read(0x3000) == 0x1000);
END_TEST

BEGIN_TEST(test_load_program_start_address_not_valid)
	using namespace lc3;
	std::ofstream file("start_address_not_valid.bin", std::ios::binary);

	// write in Big Endian
	// invalid memory address = 0x0001
	file.put(0x00); file.put(0x01);

	// one instr
	file.put(0x10); file.put(0x00);

	file.close();

	LC3Emulator emulator;
	LoadError res = emulator.load_program("start_address_not_valid.bin");
	ASSERT_THAT(res == LoadError::InvalidOrigin);
	ASSERT_THAT(emulator.pc() == 0x3000); // did not change
	ASSERT_THAT(emulator.memory_read(0x3000) == 0x0000); // did not changge
END_TEST

BEGIN_TEST(test_load_program_second_address_not_valid)
	using namespace lc3;
	std::ofstream file("second_address_not_valid.bin", std::ios::binary);

	// write in Big Endian
	// the last valid memory address = 0xFDFF
	// (static cast since "put" wants a char, that's unsigned, and 0xFD is too big)
	file.put(static_cast<char>(0xFD)); file.put(static_cast<char>(0xFF));

	// one instr
	file.put(0x10); file.put(0x00);

	// second
	file.put(0x00); file.put(0x01);

	file.close();

	LC3Emulator emulator;
	LoadError res = emulator.load_program("second_address_not_valid.bin");
	ASSERT_THAT(res == LoadError::MemoryWriteError);
	ASSERT_THAT(emulator.pc() == 0xFDFF);
	ASSERT_THAT(emulator.memory_read(0xFDFF) == 0x1000); // did write
	ASSERT_THAT(emulator.memory_read(0xFE00) == 0x8000); // reading status register always returns "ready"
END_TEST

BEGIN_TEST(test_load_program_real_program)
	using namespace lc3;
	LC3Emulator emulator;
	LoadError res = emulator.load_program("../lc3/print10.bin");

	ASSERT_THAT(res == LoadError::Success);
	ASSERT_THAT(emulator.pc() == 0x3000);
	ASSERT_THAT(emulator.memory_read(0x3000) == 0xE00A);
END_TEST



BEGIN_TEST(test_emulator_one_instr_ld)
	using namespace lc3;
	LC3Emulator vm;

	// ld opcode = 0010
	// dest = 5 = 101
	// offset = 110101111
	// instr = 0010 101 110101111
	uint16_t instr = 0b0010101110101111;

	uint16_t incremented_pc = 0b0100000000011001;
	vm.set_pc(incremented_pc);

	uint16_t address_to_load_from = 0b0011111111001000;
	uint16_t value = 0b1010101010101010;
	vm.memory_write(address_to_load_from, value);

	bool res = vm.execute_one_intsr(instr);

	ASSERT_THAT(res);
	ASSERT_THAT(vm.registers()[5] == value);

	ASSERT_THAT(vm.flags().current() == CondFlag::N);
	//std::cout << "cond flag is is: " <<  static_cast<int>(vm.flags().current()) << "\n"; // 0
END_TEST

BEGIN_TEST(test_emulator_one_instr_st)
	using namespace lc3;
	LC3Emulator vm;

	// st opcode = 0011
	// src = 5 = 101
	// offset = 110101111
	// instr = 0011 101 110101111
	uint16_t instr = 0b0011101110101111;

	uint16_t incremented_pc = 0b0100000000011001;
	vm.set_pc(incremented_pc);

	uint16_t address_to_store_in = 0b0011111111001000;
	uint16_t value = 0b1010101010101010;
	vm.registers()[5] = value;

	bool res = vm.execute_one_intsr(instr);

	ASSERT_THAT(res);
	ASSERT_THAT(vm.memory_read(address_to_store_in) == value);

	//std::cout << "vm.memory_read(address_to_store_in): " << vm.memory_read(address_to_store_in) << "\n"; // 43690
END_TEST



BEGIN_TEST(test_emulator_one_instr_ldr)
	using namespace lc3;
	LC3Emulator vm;

	// ldr opcode = 0110
	// dest reg = 5 = 101
	// base reg = 7 = 111
	// offset = 011101
	// instr = 0110 101 111 011101
	uint16_t instr = 0b0110101111011101;

	uint16_t base = 0x3000;
	vm.registers()[7] = base;
	uint16_t address_to_load_from = 0x301D;
	uint16_t value = 0b1111000011110000; // 61680

	uint16_t address = base + BitUtils::sign_extend(0b011101, 6);
	ASSERT_THAT(address == address_to_load_from);
	//std::cout << "in utest: address: " << address << "\n"; // 12317

	bool did_write = vm.memory_write(address_to_load_from, value);
	ASSERT_THAT(did_write);

	bool res = vm.execute_one_intsr(instr);

	ASSERT_THAT(res);
	ASSERT_THAT(vm.registers()[5] == value);

	//std::cout << "vm.registers()[5]: " << vm.registers()[5] << "\n"; //  61680

	ASSERT_THAT(vm.flags().current() == CondFlag::N);
	//std::cout << "cond flag is is: " <<  static_cast<int>(vm.flags().current()) << "\n"; // 0
END_TEST

BEGIN_TEST(test_emulator_one_instr_str)
	using namespace lc3;
	LC3Emulator vm;

	// st opcode = 0111
	// src reg = 5 = 101
	// base reg = 7 = 111
	// offset = 011101
	// instr = 0111 101 111 011101
	uint16_t instr = 0b0111101111011101;

	uint16_t base = 0x3000;
	vm.registers()[7] = base;
	uint16_t address_to_store_in = 0x301D;
	uint16_t value = 0b1111000011110000; // 61680

	uint16_t address = base + BitUtils::sign_extend(0b011101, 6);
	ASSERT_THAT(address == address_to_store_in);
	//std::cout << "in utest: address: " << address << "\n"; // 12317

	vm.registers()[5] = value;

	bool res = vm.execute_one_intsr(instr);

	ASSERT_THAT(res);
	ASSERT_THAT(vm.memory_read(address_to_store_in) == value);

	//std::cout << "vm.memory_read(address_to_store_in): " << vm.memory_read(address_to_store_in) << "\n"; // 61680
END_TEST

BEGIN_TEST(test_br_exec_no_branch)
    using namespace lc3;
    LC3Emulator vm;

	// st opcode = 0000
	// N = 1
	// Z = 0
	// P = 0
    // offset = 1 = 000000001
	// instr = 0000 1 0 0 000000001
    uint16_t instr = 0b0000100000000001;

    vm.flags().set(CondFlag::P);
    vm.set_pc(0x3000); // 12288

    bool res = vm.execute_one_intsr(instr);

    ASSERT_THAT(res);
    ASSERT_THAT(vm.pc() == 0x3000);  // pc did not change
	//std::cout << "vm.pc(): " << vm.pc() << "\n"; // 12288
END_TEST

BEGIN_TEST(test_br_exec_branch_N)
    using namespace lc3;
    LC3Emulator vm;

	// st opcode = 0000
	// N = 1
	// Z = 0
	// P = 0
    // offset = 1 = 000000001
	// instr = 0000 1 0 0 000000001
    uint16_t instr = 0b0000100000000001;

    vm.flags().set(CondFlag::N);
    vm.set_pc(0x3000); // 12288

    bool res = vm.execute_one_intsr(instr);

    ASSERT_THAT(res);
    ASSERT_THAT(vm.pc() == 0x3001);
	//std::cout << "vm.pc(): " << vm.pc() << "\n"; // 12289
END_TEST

BEGIN_TEST(test_br_exec_branch_NP)
    using namespace lc3;
    LC3Emulator vm;

	// st opcode = 0000
	// N = 1
	// Z = 0
	// P = 1
    // offset = 1 = 000000001
	// instr = 0000 1 0 1 000000001
    uint16_t instr = 0b0000101000000001;

    vm.flags().set(CondFlag::N);
    vm.set_pc(0x3000); // 12288

    bool res = vm.execute_one_intsr(instr);

    ASSERT_THAT(res);
    ASSERT_THAT(vm.pc() == 0x3001);
	//std::cout << "vm.pc(): " << vm.pc() << "\n"; // 12289
END_TEST

BEGIN_TEST(test_trap_halt)
    using namespace lc3;
    LC3Emulator vm;

    // TRAP opcode = 1111
    // trap vector = 0x25 = 00100101
    // instr = 1111 0000 00100101
    uint16_t instr = 0b1111000000100101;

	vm.set_running();
    ASSERT_THAT(vm.is_running() == true);

    vm.execute_one_intsr(instr);
    ASSERT_THAT(vm.is_running() == false);
END_TEST

BEGIN_TEST(test_trap_puts)
    using namespace lc3;
    LC3Emulator vm;

	// TRAP opcode = 1111
	// trap vector = 0x22 = 00100010
	// instr = 1111 0000 00100010
	uint16_t instr = 0b1111000000100010;

    vm.memory_write(0x3000, 'H');
    vm.memory_write(0x3001, 'i');
    vm.memory_write(0x3002, 0x0000);  // null terminator

	ASSERT_THAT(vm.memory_read(0x3000) == 'H');
	ASSERT_THAT(vm.memory_read(0x3001) == 'i');
	ASSERT_THAT(vm.memory_read(0x3002) == 0x0000);

    vm.registers()[0] = 0x3000;  // first address

	vm.execute_one_intsr(instr);
    ASSERT_THAT(vm.registers()[0] == 0x3000); // did not change
END_TEST

BEGIN_TEST(test_step)
    using namespace lc3;
    LC3Emulator vm;

    // LEA opcode = 1110
	// dest reg = 000
	// offset = 000001010
	// instr = 1110 000 000001010
	uint16_t instr = 0b1110000000001010;

    vm.memory_write(0x3000, instr);

    vm.set_pc(0x3000);
    bool res = vm.step();

	uint16_t incremented_pc = 0x3001;
	uint16_t offset = 0b000001010;
	uint16_t value = incremented_pc + offset;

    ASSERT_THAT(vm.pc() == incremented_pc);

	ASSERT_THAT(res);
	ASSERT_THAT(vm.registers()[0] == value);
END_TEST

BEGIN_TEST(test_run_print10)
	using namespace lc3;
	LC3Emulator vm;
	LoadError res = vm.load_program("../lc3/print10.bin");
	ASSERT_THAT(res == LoadError::Success);

	vm.run();
END_TEST

BEGIN_TEST(test_emulator_one_instr_ldi)
	using namespace lc3;
	LC3Emulator vm;

	// ldi opcode = 1010
	// dest = 5 = 101
	// offset = 110101111
	// instr = 1010 101 110101111
	uint16_t instr = 0b1010101110101111;

	uint16_t incremented_pc = 0b0100000000011001; // 16409
	vm.set_pc(incremented_pc);

	uint16_t address_to_get_address_from = 0b0011111111001000; // 16328
	uint16_t address_to_load_value_from = 0x3010; // 12304
	uint16_t value = 0b1010101010101010; // 43690
	vm.memory_write(address_to_get_address_from, address_to_load_value_from);
	vm.memory_write(address_to_load_value_from, value);

	bool res = vm.execute_one_intsr(instr);

	ASSERT_THAT(res);

	//std::cout << "vm.registers()[5]: " << vm.registers()[5] << "\n"; // 43690
	ASSERT_THAT(vm.registers()[5] == value);


	ASSERT_THAT(vm.flags().current() == CondFlag::N);
	//std::cout << "cond flag is is: " <<  static_cast<int>(vm.flags().current()) << "\n"; // 0
END_TEST

BEGIN_TEST(test_emulator_one_instr_sti)
	using namespace lc3;
	LC3Emulator vm;

	// sti 	opcode = 1011
	// src = 5 = 101
	// offset = 110101111
	// instr = 1011 101 110101111
	uint16_t instr = 0b1011101110101111;

	uint16_t incremented_pc = 0b0100000000011001; // 16409
	vm.set_pc(incremented_pc);

	uint16_t address_to_get_address_from = 0b0011111111001000; // 16328
	uint16_t address_to_store_in_value = 0x3010; // 12304
	vm.memory_write(address_to_get_address_from, address_to_store_in_value);

	uint16_t value = 0b1010101010101010; // 43690
	vm.registers()[5] = value;

	bool res = vm.execute_one_intsr(instr);

	ASSERT_THAT(res);
	ASSERT_THAT(vm.memory_read(address_to_store_in_value) == value);

	//std::cout << "memory_read(address_to_store_in_value): " << vm.memory_read(address_to_store_in_value) << "\n"; // 43690
END_TEST

BEGIN_TEST(test_emulator_one_instr_and_2_registers)
	using namespace lc3;
	LC3Emulator vm;
	int source_1 = 0;
	int source_2 = 1;
	vm.registers()[source_1] = 0b000000000001011;
	vm.registers()[source_2] = 0b000000000010011;
	uint16_t res_value = 0b000000000001011 & 0b000000000010011;
	ASSERT_THAT(res_value == 0b000000000000011);

	// and opcode = 0101
	// dest = 5 = 101
	// source_1 = 0
	// source_2 = 1
	// bit 5 = 0
	// insrt = 0101 101 000 000 001
	uint16_t instr = 0b0101101000000001;

	bool res = vm.execute_one_intsr(instr);

	ASSERT_THAT(res);

	//std::cout << "vm.registers()[5]: " << vm.registers()[5] << "\n"; // 3
	ASSERT_THAT(vm.registers()[5] == res_value);

	ASSERT_THAT(vm.flags().current() == CondFlag::P);
	//std::cout << "cond flag is is: " <<  static_cast<int>(vm.flags().current()) << "\n"; // 2
END_TEST

BEGIN_TEST(test_emulator_one_instr_and_imm)
	using namespace lc3;
	LC3Emulator vm;
	int source_1 = 0;
	vm.registers()[source_1] = 0b0000000000010011;
	// imm = 0b01011;
	uint16_t res_value = 0b000000000001011 & 0b000000000010011;
	ASSERT_THAT(res_value == 0b000000000000011);

	// 10011
	// 01011
	// 00011

	// and opcode = 0101
	// dest = 5 = 101
	// source_1 = 0
	// imm = 01011
	// bit 5 = 1
	// insrt = 0101 101 000 1 01011
	uint16_t instr = 0b0101101000101011;

	bool res = vm.execute_one_intsr(instr);

	ASSERT_THAT(res);
	ASSERT_THAT(vm.registers()[5] == res_value);

	ASSERT_THAT(vm.flags().current() == CondFlag::P);
	//std::cout << "cond flag is is: " <<  static_cast<int>(vm.flags().current()) << "\n"; // 2
END_TEST

BEGIN_TEST(test_emulator_one_instr_not)
	using namespace lc3;
	LC3Emulator vm;
	int source = 0;
	vm.registers()[source] = 0b1011011011011010;
	uint16_t res_value = 0b0100100100100101;
	ASSERT_THAT(res_value == static_cast<uint16_t>(~0b1011011011011010));

	// not opcode = 1001
	// dest = 5 = 101
	// source_1 = 0
	// insrt = 1001 101 000 111111
	uint16_t instr = 0b1001101000111111;

	bool res = vm.execute_one_intsr(instr);

	ASSERT_THAT(res);
	ASSERT_THAT(vm.registers()[5] == res_value);

	ASSERT_THAT(vm.flags().current() == CondFlag::P);
	//std::cout << "cond flag is is: " <<  static_cast<int>(vm.flags().current()) << "\n"; // 2
END_TEST

BEGIN_TEST(test_emulator_one_instr_jmp)
	using namespace lc3;
	LC3Emulator vm;

	// jmp opcode = 1100
	// base reg = 5 = 101
	// instr = 1100 000 101 000000
	uint16_t instr = 0b1100000101000000;

	uint16_t address = 0x3010;
	vm.registers()[5] = address;

	bool res = vm.execute_one_intsr(instr);

	ASSERT_THAT(res);
	ASSERT_THAT(vm.pc() == address);

	//std::cout << "vm.pc(): " << vm.pc() << "\n"; // 12304
END_TEST

BEGIN_TEST(test_emulator_one_instr_jsr)
	using namespace lc3;
	LC3Emulator vm;

	// jsr opcode = 0100
	// offset flag = 1
	// offset = 10 = 00000001010
	// instr = 0100 1 00000001010
	uint16_t instr = 0b100100000001010;

	vm.set_pc(0x3001); // 12289

	uint16_t new_pc = 0x3001 + 10;
	ASSERT_THAT(new_pc = 0x300B);

	bool res = vm.execute_one_intsr(instr);

	ASSERT_THAT(res);
	ASSERT_THAT(vm.pc() == new_pc);
	ASSERT_THAT(vm.registers()[7] = 0x3001);

	//std::cout << "vm.pc(): " << vm.pc() << "\n"; // 12299
	//std::cout << "vm.registers()[7]: " << vm.registers()[7] << "\n"; // 12289
END_TEST

BEGIN_TEST(test_emulator_one_instr_jsrr)
	using namespace lc3;
	LC3Emulator vm;

	// jsr opcode = 0100
	// offset flag = 0
	// base reg = 5 = 101
	// instr = 0100 000 101 000000
	uint16_t instr = 0b0100000101000000;

	vm.set_pc(0x3001); // 12289

	uint16_t new_pc = 0x300B; // 12299
	vm.registers()[5] = new_pc;

	bool res = vm.execute_one_intsr(instr);

	ASSERT_THAT(res);
	ASSERT_THAT(vm.pc() == new_pc);
	ASSERT_THAT(vm.registers()[7] = 0x3001);
END_TEST

BEGIN_TEST(test_emulator_one_instr_jsrr_base_is_7)
	using namespace lc3;
	LC3Emulator vm;

	// jsr opcode = 0100
	// offset flag = 0
	// base reg = 7 = 111
	// instr = 0100 000 111 000000
	uint16_t instr = 0b0100000111000000;

	vm.set_pc(0x3001); // 12289

	uint16_t new_pc = 0x300B; // 12299
	vm.registers()[7] = new_pc;

	bool res = vm.execute_one_intsr(instr);

	ASSERT_THAT(res);
	ASSERT_THAT(vm.pc() == new_pc);
	ASSERT_THAT(vm.registers()[7] = 0x3001);
END_TEST

BEGIN_TEST(test_run_fib22)
	using namespace lc3;
	LC3Emulator vm;
	LoadError res = vm.load_program("../lc3/fib22.bin");
	ASSERT_THAT(res == LoadError::Success);

	vm.run();
END_TEST

BEGIN_TEST(test_instr_trap_getc)
    using namespace lc3;
    LC3Emulator vm;

	// TRAP opcode = 1111
	// trap vector = 0x20 = 00 100000
	// instr = 1111 0000 00100000
	uint16_t instr = 0b1111000000100000;

	vm.execute_one_intsr(instr);

	// input required: type 'a' and press Enter
    ASSERT_THAT(vm.registers()[0] == 97);  // 'a'
	ASSERT_THAT((vm.registers()[0] & 0xFF00) == 0);
END_TEST

BEGIN_TEST(test_instr_trap_in)
    using namespace lc3;
    LC3Emulator vm;

	// TRAP opcode = 1111
	// trap vector = 0x23 = 00 100011
	// instr = 1111 0000 00100011
	uint16_t instr = 0b1111000000100011;

	vm.execute_one_intsr(instr);

	// input required: type 'a' and press Enter
    ASSERT_THAT(vm.registers()[0] == 97);  // 'a'
	ASSERT_THAT((vm.registers()[0] & 0xFF00) == 0);
END_TEST

BEGIN_TEST(test_run_rogue)
	using namespace lc3;
	LC3Emulator vm;
	LoadError res = vm.load_program("../lc3/rogue.bin");
	ASSERT_THAT(res == LoadError::Success);

	vm.run();
END_TEST

BEGIN_TEST(test_run_2048)
	using namespace lc3;
	LC3Emulator vm;
	LoadError res = vm.load_program("../lc3/2048.bin");
	ASSERT_THAT(res == LoadError::Success);

	vm.run();
END_TEST

BEGIN_TEST(test_run_2048_raw_mode)
	using namespace lc3;
	LC3Emulator vm;
	LoadError res = vm.load_program("../lc3/2048.bin");
	ASSERT_THAT(res == LoadError::Success);

	vm.run_raw_mode();
END_TEST

BEGIN_TEST(test_run_rogue_raw_mode)
	using namespace lc3;
	LC3Emulator vm;
	LoadError res = vm.load_program("../lc3/rogue.bin");
	ASSERT_THAT(res == LoadError::Success);

	vm.run_raw_mode();
END_TEST


TEST_SUITE(lc3_tests!)
	TEST(test_bit_get)

	TEST(test_bit_set)

	TEST(test_bit_flip)

	TEST(test_bit_extract_bits)

	TEST(test_bit_sign_extend)

	TEST(test_registers_square_brackets)

	TEST(test_registers_get)

	TEST(test_registers_set)

	TEST(test_add_exec_two_registers_res_negative)

	TEST(test_add_exec_two_registers_res_zero)

	TEST(test_add_exec_two_registers_res_poisitive)

	TEST(test_add_exec_register_and_imm_res_negative)

	TEST(test_add_exec_register_and_imm_res_zero)

	TEST(test_add_exec_register_and_imm_res_positive)

	TEST(test_emulator_one_instr_add)

	TEST(test_emulator_one_instr_lea)

	TEST(test_load_program_file_not_found)

	TEST(test_load_program_one_instr)

	TEST(test_load_program_start_address_not_valid)

	TEST(test_load_program_second_address_not_valid)

	//TEST(test_load_program_real_program)

	TEST(test_emulator_one_instr_ld)

	TEST(test_emulator_one_instr_st)

	TEST(test_emulator_one_instr_ldr)

	TEST(test_emulator_one_instr_str)

	TEST(test_br_exec_no_branch)

	TEST(test_br_exec_branch_N)

	TEST(test_br_exec_branch_NP)

	TEST(test_trap_halt)

	TEST(test_trap_puts)

	TEST(test_step)

	TEST(test_run_print10)

	TEST(test_emulator_one_instr_ldi)

	TEST(test_emulator_one_instr_sti)

	TEST(test_emulator_one_instr_and_2_registers)

	TEST(test_emulator_one_instr_and_imm)

	TEST(test_emulator_one_instr_not)

	TEST(test_emulator_one_instr_jmp)

	TEST(test_emulator_one_instr_jsr)

	TEST(test_emulator_one_instr_jsrr)

	TEST(test_emulator_one_instr_jsrr_base_is_7)

	TEST(test_run_fib22)

	//TEST(test_instr_trap_getc)

	//TEST(test_instr_trap_in)

	//TEST(test_run_rogue)

	//TEST(test_run_2048)

	//TEST(test_run_2048_raw_mode)

	//TEST(test_run_rogue_raw_mode)

END_SUITE
