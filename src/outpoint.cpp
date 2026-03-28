#include <array>
#include <vector>
#include <algorithm>

#include "outpoint.h"

Outpoint::Outpoint(const std::array<uint8_t, 32> &txid, uint32_t index):
	txid(txid), index(index){}

bool Outpoint::operator== (const Outpoint &other) const {
	return (this->index == other.index) && (this->txid == other.txid)
}

std::array<uint8_t, 36> Outpoint::serialize() const {
	std::array<uint8_t, 36> buf;

	std::copy(txid.begin(), txid.end(), buf.begin());

	for (int i = 0; i <= 3; ++i) {
		buf[i + 32] = static_cast<uint8_t>((index >> (i * 8)) & 0xFF)
	}

	return buf;
}

static Outpoint Outpoint::deserialize(const std::vector<uint8_t> &data, size_t &pos) {
	if (pos + 36 > data.size()) {
		throw std::runtime_error("Outpoint deserialize: not enough data");
	}

	std::array<uint8_t, 32> txid;
	uint32_t index;

	std::copy(data.begin(), data.begin() + 32, txid.begin());
	pos += 32;

	for (int i = 0; i <= 3; ++i) {
		index |= (static_cast<uint32_t>(data[pos + i]) << (i * 8));
	}
	pos += 4;

	return Outpoint(txid, index);
}
