#include "lc3/bit_utils.hpp"

namespace lc3 {

uint16_t BitUtils::extract_bits(uint16_t word, int start_index, int end_index)
{
	// create mask of 1, in the size we want to exrtract
	int length = start_index - end_index + 1;
	uint16_t mask = (1 << length) - 1;

	// shift right, to get rid of the bits after end_index
	word = word >> end_index;

	// and with mask, to get the wanted bits
	return word & mask;
}


bool BitUtils::get(uint16_t word, int index)
{
	word = word >> index;
	return word & 1;
}


uint16_t BitUtils::set(uint16_t word, int index, bool val)
{
	if (val == 1) {
		// set to 1 by "or" with 1
		uint16_t mask = 1 << index;
		word |= mask;
	} else { // val == 0
		// set to 0 by "and" with 0
		uint16_t mask =  ~(1 << index);
		word &= mask;
	}
	return word;
}


uint16_t BitUtils::flip(uint16_t word, int index)
{
	// flip with "xor" with 1
	uint16_t mask = 1 << index;
	word ^= mask;
	return word;
}

uint16_t BitUtils::sign_extend(uint16_t number, int bits_count)
{
	// check the sign of the number, by shifitng right
	// get the MSB
	int shift = bits_count - 1;
	bool sign = number >> shift;
	if (sign) {
		// sign = 1 ==> negative number ==> extend with ones
		// create 11..11
		uint16_t mask = 0xFFFF;
		//shit left bits_count time, to fill in the number
		mask = mask << bits_count;
		// pad the number with ones in the "empty bits", using "or" with the mask
		number |= mask;
	}

	// if sign is 0, do nothing (it's already padded with zeros)

	return number;
}




} // namespace lc3
