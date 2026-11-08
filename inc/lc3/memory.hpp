	#ifndef MEMORY_H
	#define MEMORY_H

	#include <cstdint> // uint16_t
	#include <array>
	#include <optional>

	namespace lc3 {

	/**
	* Represents the LC3 memory space (65536 words of 16 bits each).
	*
	* Memory map:
	*   0x0000 - 0x2FFF  : System reserved (read only)
	*   0x3000 - 0xFDFF  : User program space (read + write)   (12288 - 65023)
	*   0xFE00 - 0xFFFF  : Device registers reserved (read only)
	*
	* Read  : allowed from any address (0x0000 - 0xFFFF)
	* Write : allowed only in user space (0x3000 - 0xFDFF)
	*/

	class Memory {
	public:
		/**
		* reads a value from any memory address
		*/
		uint16_t read(uint16_t address);

		/**
		* write a value to memory
		* returns false if address is not in the writable space (user space, 0x3000 - 0xFDFF)
		*/
		bool write(uint16_t address, uint16_t value);

		/**
		* returns true if address is in the writable space (user space, 0x3000 - 0xFDFF)
		*/
		static bool is_writable_memory_address(uint16_t address);

	private:
		static constexpr unsigned int MEMORY_SIZE = 1u << 16;
		std::array<uint16_t, MEMORY_SIZE> m_memory {}; // initialized with zeros


	};


	} // namespace lc3

	#endif // MEMORY_H
