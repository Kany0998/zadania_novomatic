#pragma once
#include <string>
#include <vector>
#include <map>
#include <mutex>
#include <thread>
#include <chrono>
#include <httplib.h>
#include <nlohmann/json.hpp>
#include "Models.hpp"

class Server {
public:
	Server();

	//Uruchominie serwera
	void start(int port);

	//Zatrzymanie serwera
	void stop();

private:
	httplib::Server server; //serwer HTTP
	std::vector<Ticket> tickets; //pula biletów
	std::mutex tickets_mutex; //blokada do synchronizacji dostêpu do biletów

	//Timeout rezerwacji w sekundach
	static const int RESERVATION_TIMEOUT = 60;

	// mapa sesionId  czas rezerwacji
	std::map<std::string, std::chrono::steady_clock::time_point> reservationTimes;

	// rejstracja endpointów HTTP
	void setupEndPoints();

	//endpointy
	void handleGetTickets(const httplib::Request& req, httplib::Response& res);
	void handleReserve(const httplib::Request& req, httplib::Response& res);
	void handleConfirm(const httplib::Request& req, httplib::Response& res);
	void handleCancel(const httplib::Request& req, httplib::Response& res);

	//Sprawdzenie timeoutu
	void timeoutChecker();
	std::thread timeoutThread;
	bool isRunning;



	std::string generateSessionId();
	Ticket* findTicketBySessionId(const std::string& sessionId);

};