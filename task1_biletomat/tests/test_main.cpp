#include <gtest/gtest.h>
#include <thread>
#include <chrono>
#include <map>
#include <vector>

#include "CoinChange.hpp"
#include "Client.hpp"
#include "Server.hpp"

class ServerFixture : public ::testing::Test {
protected:
    static constexpr int PORT = 8080;

    Server* server = nullptr;
    std::thread serverThread;

    void SetUp() override {
        server = new Server();

        serverThread = std::thread([this]() {
            server->start(PORT);
            });

        // Dajemy serwerowi chwilê na start
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }

    void TearDown() override {
        if (server) {
            server->stop();
        }

        if (serverThread.joinable()) {
            serverThread.join();
        }

        delete server;
        server = nullptr;
    }
};

// Sprawdza czy automat wydaje poprawn¹ resztê dla kwoty 1.50 z³
TEST(CoinChangeTests, ShouldReturnCorrectChangeFor150Groszy) {
    std::map<int, int> initialCoins = {
        {200, 1},
        {100, 5},
        {50, 2}
    };

    CoinChange machine(initialCoins);

    ChangeResult result = machine.makeChange(150);

    ASSERT_TRUE(result.success);
    ASSERT_EQ(result.change.size(), 2u);
    EXPECT_EQ(result.change.at(100), 1);
    EXPECT_EQ(result.change.at(50), 1);
}

// Sprawdza czy algorytm wykrywa brak mo¿liwoœci wydania reszty
TEST(CoinChangeTests, ShouldFailWhenChangeCannotBeReturned) {
    std::map<int, int> initialCoins = {
        {200, 10},
        {100, 0},
        {50, 0},
        {20, 0},
        {10, 0}
    };

    CoinChange machine(initialCoins);

    ChangeResult result = machine.makeChange(220);

    EXPECT_FALSE(result.success);
    EXPECT_TRUE(result.change.empty());
}

// Sprawdza czy rezerwacja zmniejsza liczbê dostêpnych biletów
TEST_F(ServerFixture, ReserveTicketShouldReduceAvailableTicketsCount) {
    Client client("localhost", PORT);

    auto ticketsBefore = client.getAvailableTickets();
    ASSERT_FALSE(ticketsBefore.empty());

    int chosenId = ticketsBefore.front().id;

    std::string sessionId = client.reserveTicket(chosenId);
    ASSERT_FALSE(sessionId.empty());

    auto ticketsAfter = client.getAvailableTickets();

    EXPECT_EQ(ticketsAfter.size(), ticketsBefore.size() - 1);
}

// Sprawdza czy anulowanie rezerwacji przywraca bilet do puli
TEST_F(ServerFixture, CancelReservationShouldRestoreTicketToPool) {
    Client client("localhost", PORT);

    auto ticketsBefore = client.getAvailableTickets();
    ASSERT_FALSE(ticketsBefore.empty());

    int chosenId = ticketsBefore.front().id;

    std::string sessionId = client.reserveTicket(chosenId);
    ASSERT_FALSE(sessionId.empty());

    bool cancelled = client.cancelReservation(sessionId);
    EXPECT_TRUE(cancelled);

    auto ticketsAfterCancel = client.getAvailableTickets();

    EXPECT_EQ(ticketsAfterCancel.size(), ticketsBefore.size());

    bool foundAgain = false;
    for (const auto& ticket : ticketsAfterCancel) {
        if (ticket.id == chosenId) {
            foundAgain = true;
            break;
        }
    }

    EXPECT_TRUE(foundAgain);
}