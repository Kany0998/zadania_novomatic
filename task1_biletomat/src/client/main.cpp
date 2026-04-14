#include <iostream>
#include <limits>
#include <string>
#include <map>
#include <iomanip>
#include "Client.hpp"
#include "CoinChange.hpp"

void printTickets(const std::vector<TicketInfo>& tickets) {
    std::cout << "\n Dostepne bilety:\n";
    for (const auto& t : tickets) {
        std::cout << "ID: " << t.id << " | " << t.name << " | Cena: " << std::fixed << std::setprecision(2) << t.price / 100.0 << "zl\n";
    }
}

void printCoins(const std::map<int, int>& coins) {
    std::cout << "\nStan kasy automatu:\n";
    for (auto i = coins.rbegin(); i != coins.rend(); ++i) {
        std::cout << std::fixed << std::setprecision(2) << i->first / 100.0 << " zl -> " << i->second << " szt\n";
    }
}

int readCoin() {
    double value;
    std::cout << "Wrczuc monete (5, 2, 1, 0.5, 0.2, 0.1): ";
    std::cin >> value;

    return static_cast<int>(value * 100 + 0.5); 
}

int main() {
    Client client("localhost", 8080);

    //Stan poczatkowy kasy
    std::map<int, int> initialCoins = {
        {200, 1},
        {100, 5},
        {50, 2},
        {20, 5},
        {10, 5}
    };

    CoinChange coinChange(initialCoins);

    std::cout << "===== Biletomat =====\n";

    while (true) {
        auto tickets = client.getAvailableTickets();

        if (tickets.empty()) {
            std::cout << "Brak Dostepnych biletow\n";
            break;
        }

        printTickets(tickets);
        printCoins(coinChange.getAvailableCoins());

        std::cout << "\n Podaj ID biletu (0 = wyjscie): ";
        int id;
        std::cin >> id;

        if (id == 0) {
            break;
        }

        //Rezerwacja Biletu
        std::string sessionId = client.reserveTicket(id);
        if (sessionId.empty()) {
            std::cout << "Nie udalo sie zarezerwowac biletu\n";
            continue;
        }
        std::cout << "Bilet zarezerwowany\n";

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::string name;
        std::cout << "Podaj imie i nazwisko: ";
        std::getline(std::cin, name);

        std::cout << "Wpisz 'anuluj' aby przerwac lub ENTER aby kontynuowac: \n";
        std::string action;
        std::getline(std::cin, action);

        if (action == "anuluj") {
            client.cancelReservation(sessionId);
            std::cout << "Rezerwacja anulowana \n";
            continue;
        }

        //Znajdz cene biletu
        int price = 0;
        for (const auto& t : tickets) {
            if (t.id == id) {
                price = t.price;
                break;
            }
        }

        //Wprowadzenia monet
        int inserted = 0;
        std::map<int, int> insertedCoins;

        std::cout << "\nCena: " << price / 100.0 << " zl\n";

        while (inserted < price) {
            std::cout << "Wplacono: " << inserted / 100.0 << " zl\n";

            int coin = readCoin();

            if (coin != 500 && coin != 200 && coin != 100 && coin != 50 && coin != 20 && coin != 10) {
                std::cout << "Nieobslugiwany nominal\n";
                continue;
            }

            inserted += coin;
            insertedCoins[coin]++;
        }

        std::cout << "Wplacono lacznie: " << inserted / 100.0 << " zl\n";

        int changeAmount = inserted - price;

        //Probujemy wydac reszte na kopii
        CoinChange tempMachine = coinChange;

        //Dodajemy wplate do kopii
        for (auto& c : insertedCoins) {
            for (int i = 0; i < c.second; i++) {
                tempMachine.addCoins(c.first);
            }
        }

        ChangeResult result{ true, {} };

        if (changeAmount > 0) {
            result = tempMachine.makeChange(changeAmount);
        }

        if (!result.success) {
            std::cout << "Tranzakcja odrzucona: brak mozliwosci wydania reszty\n";

            // Zwracamy co wrzucono
            std::cout << "Zwrot monet:\n";
            for (auto& c : insertedCoins) {
                std::cout << c.second << " x " << c.first / 100.0 << " zl\n";
            }

            client.cancelReservation(sessionId);
            continue;
        }

        // Zatwierdzamy kase
        coinChange = tempMachine;

        int ticketId = client.confirmPurchase(sessionId, name);

        if (ticketId == -1) {
            std::cout << "Blad potwierdzenia zakupu\n";
            client.cancelReservation(sessionId);
            continue;
        }

        std::cout << "\n===== SUKCES =====\n";
        std::cout << "Numer biletu: " << ticketId << std::endl;

        if (changeAmount > 0) {
            std::cout << "Reszta: " << changeAmount / 100.0 << " zl\n";

            for (auto i = result.change.rbegin(); i != result.change.rend(); ++i) {
                std::cout << i->second << " x " << i->first / 100.0 << " zl\n";
            }
        }

        else {
            std::cout << "Brak Reszty\n";
        }

        std::cout << "\nKolejny zakup? (t/n): ";
        char c;
        std::cin >> c;

        if (c != 't' && c != 'T') {
            break;
        }
    }
    return 0;
}