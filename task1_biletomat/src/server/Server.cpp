#include "Server.hpp"
#include <iostream>


Server::Server() : isRunning(false) {
	//Inicjalizacja biletów
	tickets = {
		{1, TicketType::NORMAL, 350, TicketStatus::AVAILABLE, "", ""},
		{2, TicketType::NORMAL, 350, TicketStatus::AVAILABLE, "", ""},
		{3, TicketType::REDUCED, 170, TicketStatus::AVAILABLE, "", ""},
		{4, TicketType::REDUCED, 170, TicketStatus::AVAILABLE, "", ""},
		{5, TicketType::NORMAL, 350, TicketStatus::AVAILABLE, "", ""},
	};
}

void Server::start(int port) {
	isRunning = true;
	setupEndPoints();

	//Uruchomienie w¹tku do sprawdzania timeoutu
	timeoutThread = std::thread(&Server::timeoutChecker, this);

	std::cout << "Serwer uruchomiony na porcie " << port << std::endl;
	server.listen("0.0.0.0", port);
}

void Server::stop() {
	isRunning = false;
	server.stop();
	if (timeoutThread.joinable()) {
		timeoutThread.join();
	}
}

void Server::setupEndPoints() {
	// GET /tickets - zwraca listê biletów
	server.Get("/tickets", [this](const httplib::Request& req, httplib::Response& res) {
		handleGetTickets(req, res);
		});

	// POST /reserve/:id - rezerwuje bilet
	server.Post("/reserve/:id", [this](const httplib::Request& req, httplib::Response& res) {
		handleReserve(req, res);
		});

	// POST /confirm - potwierdza zakup biletu
	server.Post("/confirm", [this](const httplib::Request& req, httplib::Response& res) {
		handleConfirm(req, res);
		});

	// POST /cancel - anuluje rezerwacjê
	server.Post("/cancel", [this](const httplib::Request& req, httplib::Response& res) {
		handleCancel(req, res);
		});
}

void Server::handleGetTickets(const httplib::Request& req, httplib::Response& res) {
	std::lock_guard<std::mutex> lock(tickets_mutex); // Zabezpieczenie dostêpu do biletów

	// Tworzenie JSON z dostêpnymi biletami
	nlohmann::json ticketsJson = nlohmann::json::array();

	for (const Ticket& ticket : tickets) {
		if (ticket.status == TicketStatus::AVAILABLE) {
			ticketsJson.push_back({
				{"id", ticket.id},
				{"type", ticketTypeToString(ticket.type)},
				{"price", ticket.price}
				});
		}
	}

	res.set_content(ticketsJson.dump(), "application/json");
}

void Server::handleReserve(const httplib::Request& req, httplib::Response& res) {
	std::lock_guard<std::mutex> lock(tickets_mutex); // Zabezpieczenie dostêpu do biletów

	// Parsowanie ID biletu z URL
	int ticketId = std::stoi(req.path_params.at("id"));

	// ZnajdŸ bilet o podanym ID
	Ticket* ticket = nullptr;
	for (Ticket& t : tickets) {
		if (t.id == ticketId) {
			ticket = &t;
			break;
		}
	}

	// SprawdŸ, czy bilet jest dostêpny
	if (!ticket || ticket->status != TicketStatus::AVAILABLE) {
		nlohmann::json response = { {"success", false}, {"message", "Bilet niedostepny"} };
		res.set_content(response.dump(), "application/json");
		return;
	}

	// Zarezerwuj bilet
	std::string sessionId = generateSessionId();
	ticket->status = TicketStatus::RESERVED;
	ticket->sessionId = sessionId;
	reservationTimes[sessionId] = std::chrono::steady_clock::now();

	nlohmann::json response = { {"success", true},
		{"sessionId", sessionId},
		{"message", "Bilet zarezerwowany"}
	};

	res.set_content(response.dump(), "application/json");
}

void Server::handleConfirm(const httplib::Request& req, httplib::Response& res) {
	std::lock_guard<std::mutex> lock(tickets_mutex); // Zabezpieczenie dostêpu do biletów
	
	// Parsowanie danych z ¿¹dania
	nlohmann::json requestJson = nlohmann::json::parse(req.body);
	std::string sessionId = requestJson["sessionId"];
	std::string ownerName = requestJson["ownerName"];

	Ticket* ticket = findTicketBySessionId(sessionId);

	if (!ticket || ticket->status != TicketStatus::RESERVED) {
		nlohmann::json response = {
			{"success", false},
			{"message", "Nieprawidlowa sesja"}
		};
		res.set_content(response.dump(), "application/json");
		return;
	}

	// Potwierdzenie zakupu
	ticket->status = TicketStatus::SOLD;
	ticket->ownerName = ownerName;
	ticket->sessionId = "";
	reservationTimes.erase(sessionId); // Usuniêcie czasu rezerwacji

	nlohmann::json response = {
		{"success", true},
		{"ticketId", ticket->id},
		{"message", "Zakup potwierdzony"}
	};
	res.set_content(response.dump(), "application/json");
}

void Server::handleCancel(const httplib::Request& req, httplib::Response& res) {
	std::lock_guard<std::mutex> lock(tickets_mutex); // Zabezpieczenie dostepu do biletów

	// Parsowanie danych z ¿¹dania
	nlohmann::json requestJson = nlohmann::json::parse(req.body);
	std::string sessionId = requestJson["sessionId"];

	Ticket* ticket = findTicketBySessionId(sessionId);

	if (!ticket) {
		nlohmann::json response = {
			{"success", false},
			{"message", "Nieprawidlowa sesja"}
		};
		res.set_content(response.dump(), "application/json");
		return;
	}

	// Anulowanie rezerwacji
	ticket->status = TicketStatus::AVAILABLE;
	ticket->sessionId = "";
	reservationTimes.erase(sessionId); // Usuniêcie czasu rezerwacji

	nlohmann::json response = {
		{"success", true},
		{"message", "Rezerwacja anulowana"}
	};

	res.set_content(response.dump(), "application/json");
}

void Server::timeoutChecker() {
	while (isRunning) {
		// Sprawdzenie timeoutu rezerwacji
		std::this_thread::sleep_for(std::chrono::seconds(5));

		std::lock_guard<std::mutex> lock(tickets_mutex); // Zabezpieczenie dostêpu do biletów
		auto now = std::chrono::steady_clock::now();

		// Iteracja po rezerwacjach i sprawdzanie, czy któraœ z nich przekroczy³a limit czasu
		for (auto i = reservationTimes.begin(); i != reservationTimes.end();) {
			auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - i->second).count();

			if (elapsed >= RESERVATION_TIMEOUT) {
				// timeout przekroczony, anuluj rezerwacjê
				Ticket* ticket = findTicketBySessionId(i->first);
				if (ticket) {
					ticket->status = TicketStatus::AVAILABLE;
					ticket->sessionId = "";
					std::cout << "Rezerwacja dla sesji " << i->first << " anulowana z powodu timeoutu." << std::endl;
				}
				i = reservationTimes.erase(i); // Usuniêcie z mapy rezerwacji
			}
			else {
				++i;
			}
		}
	}
}

std::string Server::generateSessionId() {
	static int counter = 0;
	return "session_" + std::to_string(++counter);
}

Ticket* Server::findTicketBySessionId(const std::string& sessionId) {
	for (Ticket& ticket : tickets) {
		if (ticket.sessionId == sessionId) {
			return &ticket;
		}
	}
	return nullptr;
}