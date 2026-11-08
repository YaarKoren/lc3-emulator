#include "lc3/memory.hpp"

#include <iostream> // cin.get

#include <sys/select.h>


namespace lc3 {

uint16_t Memory::read(uint16_t address)
{	
	return m_memory[address];
}

bool Memory::write(uint16_t address, uint16_t value)
{
	if (!is_writable_memory_address(address)){
		return false;
	}

	m_memory[address] = value;
	return true;
}

bool Memory::is_writable_memory_address(uint16_t address)
{
	return (address >= 0x3000 && address <= 0xFDFF);
}





} // namespace lc3
