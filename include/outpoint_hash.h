#ifndef OUTPOINT_HASH_H
#define OUTPOINT_HASH_H

#include <functional>
#include <string_view>

#include "outpoint.h"

namespace std {
	template<>
	struct hash<Outpoint> {
		size_t operator()(const Outpoint &op) const noexcept {
			std::vector<uint8_t> bytes = op.serialize();
			std::string_view sv(reinterpret_cast<const char *>(bytes.data()), bytes.size());
			return std::hash<std::string_view>{}(sv);
		}
	};
}


#endif //OUTPOINT_HASH_H