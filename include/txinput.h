#ifndef TXINPUT_H
#define TXINPUT_H

#include <vector>
#include <array>

#include "outpoint.h"

class TxInput {
public:
	Outpoint outpoint;
	std::array<uint8_t, 64> signature;
	std::array<uint8_t, 33> pub_key;

	TxInput() = default;
	TxInput(const Outpoint &op, const std::array<uint8_t, 64> &sig, const std::array<uint8_t, 33> &key);

	std::array<uint8_t, 129> serialize() const;
	static TxInput deserialize(const std::vector<uint8_t> &data, size_t &pos);

};


#endif // TXINPUT_H
