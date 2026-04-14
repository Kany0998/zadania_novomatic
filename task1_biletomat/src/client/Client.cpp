#include "Client.hpp"
#include <nlohmann/json.hpp>
#include <iostream>

Client::Client(const std::string& host, int port) :
	client(host, port) {

}

std::vector<TicketInfo> Client::getAvailableTickets() {
	std::vector<TicketInfo> tickets;

	// Wysy³anie ¿¹dania GET do serwera
	auto res = client.Get("/tickets");
	if (!res) {
		std::cerr << "Blad polaczenia z serwerem: " << res.error() << std::endl;
		return tickets;
	}

	if (res->status != 200) {
		std::cerr << "Server zwrocil blad HTTP: " << res->status << std::endl;
		return tickets;
	}

	// Parsowanie odpowiedzi JSON
	try {
		auto jsonResponse = nlohmann::json::parse(res->body);

		for (const auto& item : jsonResponse) {
			TicketInfo info;
			info.id = item.at("id").get<int>();
			info.price = item.at("price").get<int>();

			std::string type = item.at("type").get<std::string>();

			if (type == "NORMAL") {
				info.name = "Bilet normalny";
			} 
			
			else if (type == "REDUCED") {
				info.name = "Bilet ulgowy";
			} 
			
			else {
				info.name = "Nieznany typ biletu";
			}
			tickets.push_back(info);
		}
	}
	catch (const std::exception& e) {
		std::cerr << "Blad parsowania odpowiedzi /tickets: " << e.what() << std::endl;
	}

	return tickets;
}

std::string Client::reserveTicket(int ticketId) {
	std::string path = "/reserve/" + std::to_string(ticketId);

	//Wysylanie zadania rezerwacji wybranego biletu
	auto res = client.Post(path.c_str(), "", "application/json");

	if (!res) {
		std::cerr << "Blad polaczenia z serwerem: " << res.error() << std::endl;
		return "";
	}

	if (res->status != 200) {
		std::cerr << "Server zwrocil blad HTTP: " << res->status << std::endl;
		return "";
	}

	try {
		auto jsonResponse = nlohmann::json::parse(res->body);

		bool success = jsonResponse.at("success").get<bool>();

		if (!success) {
			std::cerr << jsonResponse.value("message", "Nie udalo sie zarezerwowac biletu") << std::endl;
			return "";
		}

		return jsonResponse.at("sessionId").get<std::string>();
	}

	catch (const std::exception& e) {
		std::cerr << "Blad parsowania odpowiedzi /reserve: " << e.what() << std::endl;
		return "";
	}
}

int Client::confirmPurchase(const std::string& sessionId, const std::string& ownerName) {
	// Przygotowanie danych potrzebnych do potwierdzenia zakupu
	nlohmann::json requestJson = {
		{"sessionId", sessionId},
		{"ownerName", ownerName}
	};

	auto res = client.Post("/confirm", requestJson.dump(), "application/json");

	if (!res) {
		std::cerr << "Blad polaczenia z serverem podczas potwierdzania zakupu: "  << std::endl;
		return -1;
	}

	if (res->status != 200) {
		std::cerr << "Server zwrocil blad HTTP podczas potwierdzania zakupu: " << res->status << std::endl;
		return -1;
	}

	try {
		auto jsonResponse = nlohmann::json::parse(res->body);

		bool success = jsonResponse.at("success").get<bool>();
		if (!success) {
			std::cerr << jsonResponse.value("message", "Nie udalo sie potwierdzic zakupu") << std::endl;
			return -1;
		}

		//Zwarcamy numer kupionego biletu
		return jsonResponse.at("ticketId").get<int>();
	}
	
	catch(const std::exception& e){
		std::cerr << "Blad parsowania odpowiedzi /confirm: " << e.what() << std::endl;
		return -1;
	}
}



bool Client::cancelReservation(const std::string& sessionId) {
	// Przygotowanie danych do anulownia rezerwacji
	nlohmann::json requestJson = {
		{"sessionId", sessionId}
	};

	auto res = client.Post("/cancel", requestJson.dump(), "application/json");

	if (!res) {
		std::cerr << "Blad polaczenia z serverem podczas anulowania rezerwacji: " << std::endl;
		return false;
	}

	if (res->status != 200) {
		std::cerr << "Server zwrocil blad HTTP: " << res->status << std::endl;
		return false;
	}

	try {
		auto jsonResponse = nlohmann::json::parse(res->body);
		return jsonResponse.at("success").get<bool>();
	}

	catch (const std::exception& e) {
		std::cerr << "Blad parsownia odpowiedzi /cancel" << e.what() << std::endl;
		return false;
	}
}