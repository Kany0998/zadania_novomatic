#pragma once
#include <string>


// Status biletu
enum class TicketStatus {
	AVAILABLE,
	SOLD,
	RESERVED
};

//Typ biletu
enum class TicketType {
	NORMAL,
	REDUCED
};

//Struktura  biletu
struct Ticket {
	int id;
	TicketType type;
	double price;
	TicketStatus status;
	std::string ownerName;
	std::string sessionId;	// String zamist int bo mo¿e byæ alfanumeryczny
};

inline std::string ticketStatusToString(TicketStatus status) {
	switch (status) {
		case TicketStatus::AVAILABLE:
			return "AVAILABLE";
		case TicketStatus::SOLD:
			return "SOLD";
		case TicketStatus::RESERVED:
			return "RESERVED";
		default:
			return "UNKNOWN";
	}
}

inline std::string ticketTypeToString(TicketType type) {
	switch (type) {
		case TicketType::NORMAL:
			return "NORMAL";
		case TicketType::REDUCED:
			return "REDUCED";
		default:
			return "UNKNOWN";
	}
}


