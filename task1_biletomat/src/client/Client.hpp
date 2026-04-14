#pragma once
#include <string>
#include <vector>
#include <httplib.h>
#include "Models.hpp"

struct TicketInfo{
	int id;
	std::string name; // Bilet normalny, ulgowy
	int price; // Cena biletu w gorszach
};

class Client {
public:
	Client(const std::string& host, int port);

	// Pobierz listê dostêpnych biletów
	std::vector<TicketInfo> getAvailableTickets();

	// Zarezerwuj bilet
	std::string	reserveTicket(int ticketId);

	// Potwierdz zakup biletu
	int confirmPurchase(const std::string& sessionId, const std::string& ownerName);

	//Anuluj rezerwacjê
	bool cancelReservation(const std::string& sessionId);

private:
	httplib::Client client;
};
