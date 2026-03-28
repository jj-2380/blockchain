#include <array>
#include <cstdint>


#include "txinput.h"
#include "outpoint.h"

TxInput::TxInput(const Outpoint &op, const std::array<uint8_t, 64> &sig, const std::array<uint8_t, 33> &key): 
	outpoint(op), signature(sig), pub_key(key){}

std::array<uint8_t, 129> TxOutput::serialize() const {
	std::array<uint8_t, 129> buf;

	std::array<uint8_t, 32> serialized_op = outpoint.serialize();

	std::copy(serialized_op.begin(), serialized_op.end(), buf.begin());
	std::copy(signature.begin(), signature.end(), buf.begin() + 32);
	std::copy(pub_key.begin(), pub_key.end(), buf.begin() + (32 + 64));

	return buf;
}

static TxInput TXInput::deserialize(const std::vector<uint8_t> &data, size_t &pos) {
	if (pos + 129 > data.size()) {
		throw std::runtime_error("TxInput deserialize: not enough data");
	}

	Outpoint op = Outpoint::deserialize(data, pos);
	std::array<uint8_t, 64> sig;
	std::array<uint8_t, 33> key;

	std::copy(data.begin() + pos, data.begin() + (pos + 64), sig.begin());
	pos += 64;

	std::copy(data.begin() + pos, data.begin() + (pos + 33), key.begin());
	pos += 33;

	return TxInput(op, sig, key)
}