#ifndef OUTPOINT_H
#define OUTPOINT_H

#include <cstdint>
#include <array>

class Outpoint {
public:
	std::array<uint8_t, 32> txid;
	uint32_t index;

	Outpoint() = default;
	Outpoint(const std::array<uint8_t, 32> &txid, uint32_t index);

    bool operator== (const Outpoint &other) const;

	std::array<uint8_t, 36> serialize() const;
	static Outpoint deserialize(const std::vector<uint8_t> &data, size_t &pos);
};


#endif //OUTPOINT_H