#include "lc3/program_loader.hpp"
#include "lc3/lc3_emulator.hpp"


#include <cstdint> // uint16_t
#include <fstream> // ifstream

namespace lc3 {

LoadError ProgramLoader::load_program(const std::string& path, LC3Emulator& vm)
{
	// read file's content in binary mode
	std::ifstream file(path, std::ios::binary);

	if (!file) {
		return LoadError::FileOpenError;
	}

	// load to memory in Big Endian

	// get start address
    uint16_t high = file.get();
    uint16_t low  = file.get();
    uint16_t address = (high << 8) | low;
	if (!Memory::is_writable_memory_address(address)) {
		return LoadError::InvalidOrigin;
	}
	vm.set_pc(address);

	// get instructions and write to memory
	uint16_t instr;
	while (file.peek() != EOF) {
		high = file.get();
		low  = file.get();
		instr = (high << 8) | low;
		if (!vm.memory_write(address, instr)) {
			return LoadError::MemoryWriteError;
		}
		++address;
	}
	return LoadError::Success;
}


} // namespace lc3
