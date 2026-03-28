#ifndef TXOUTPUT_H
#define TXOUTPUT_H

#include <cstdint>
#include <array>
#include <vector>

class TxOutput {
public:
	uint64_t amount;
	std::array<uint8_t, 33> pub_key;

	TxOutput() = default;
	TxOutput(uint64_t amn, const std::array<uint8_t, 33> &key);

	std::vector<uint8_t> serialize() const;
	static TxOutput deserialize(const std::vector<uint8_t> &data, size_t &pos);
};


#endif //TXOUTPUT_H