#include <vector>
#include <cstdint>
#include <array>
#include <algorithm>

#include "txoutput.h"

TxOutput::TxOutput(uint64_t amn, const std::array<uint8_t, 33> &key):
	amount(amn), pub_key(key) {}

std::vector<uint8_t> TxOutput::serialize() const{
	std::vector<uint8_t> buf(41);

	for (int i = 0; i <= 7; ++i) {
		buf.push_back((amount >> (i * 8)) & 0xFF) 
	}

	buf.insert(buf.end(), pub_key.begin(), pub_key.end());

	return buf;
}

TxOutput TxOutput::deserialize(const std::vector<uint8_t> &data, size_t &pos) {
	if (pos + 8 + 33 > data.size()) {
		throw std::runtime_error("TxOutput deserialize: not enough data");
	}

	uint64_t amn = 0;
	std::array<uint8_t, 33> key;

	for (int i = 0; i <= 7; ++i) {
		amn |= (static_cast<uint64_t>(data[pos + i]) << (i * 8));
	}
	pos += 8;

	std::copy(data.begin() + pos, data.begin() + (pos + 33), key.begin());

	pos += 33;

	return TxOutput(amn, key);
}