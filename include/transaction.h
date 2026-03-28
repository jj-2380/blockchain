#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <cstdint>
#include <vector>

class Transaction {
private:
	uint32_t version;
	std::vector<TxInput> inputs;
	std::vector<TxOutput> outputs;

};


#endif //TRANSACTION_H