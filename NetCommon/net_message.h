#pragma once
#include "net_common.h"

namespace IPOnet {
	template <typename T>
	struct message_header {
		T id{}
		uint32_t size = 0;
	};

	template <typename T>
	struct message {
		message_header<T> header{};
		std::vector<uint8_t> body;
		size_t size() {
			return sizeof(message_header<T>) + body.size();
		}
		void dump(std::ostream& os) {
			os << "ID: " << static_cast<int>(header.id)
				<< " Size: " << header.size();
		}
	};

}

template <typename T>
std::ostream& operator<<(std::ostream& os, const IPOnet::message<T>& data) {
	data.dump(os);
	return os; 
}


template <typename T, typename DataType>
IPOnet::message<T>& operator<<(IPOnet::message<T>& msg, const DataType& data) {
	size_t i = msg.body.size();
	msg.body.resize(i + sizeof(DataType));
	std::memcpy(msg.body.data() + i, &data, sizeof(DataType));
	msg.header.size = msg.size();
	return msg;

}

template <typename T, typename DataType>
IPOnet::message<T>& operator>>(IPOnet::message<T>& msg, const DataType& data) {
	size_t i = msg.body.size() - sizeof(data);
	std::memcpy(msg.body.data() + i, &data, sizeof(DataType));
	msg.body.resize(i);
	msg.header.size = msg.size();
	return msg; 
}

