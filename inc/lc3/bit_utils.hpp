#ifndef BIT_UTILS_H
#define BIT_UTILS_H

#include <cstdint> // uint16_t

namespace lc3 {

class BitUtils {
public:
	/**
	 * returns the bits [start_index, end_index] of word, including
	 * indices go from left to right; start is higher, end is lower
	 */
	static uint16_t extract_bits(uint16_t word, int start_index, int end_index);

	static bool get(uint16_t word, int index);

	/**
	 * set the bit in the given index to val (0 or 1)
	 */
	static uint16_t set(uint16_t word, int index, bool val);

	/**
	 * flip the bit int the given index (0 ==> 1, 1 ==> 0)
	 */
	static uint16_t flip(uint16_t word, int index);

	/**
	 * sign extention
	 *
	 * @param number number to sign extend
	 * @param bits_count number of bits in the number (in binary)
	 * @return the number with sign extension (0 ==> zeros, 1 ==> ones)
	 */
	static uint16_t sign_extend(uint16_t number, int bits_count);



private:

};





} // namespace lc3

#endif // BIT_UTILS_H
