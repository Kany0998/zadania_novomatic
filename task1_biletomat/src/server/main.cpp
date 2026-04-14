#include <iostream>
#include "Server.hpp"

int main() {
	Server server;
	std::cout << "Uruchamianie serwera..." << std::endl;
	std::cout << "Port: 8080" << std::endl;
	server.start(8080);

    return 0;
}