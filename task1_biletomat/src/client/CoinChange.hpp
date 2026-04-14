#pragma once
#include <map>

// Wynik wydawania reszty
struct ChangeResult {
	bool success; // Czy wydawanie reszty siê powiod³o
	std::map<int, int> change; // Nomina³y w groszach i ich iloœci np: {500,2} 2 monety 5z³, {200,1} 1 moneta 2z³
};

class CoinChange {
public:
	CoinChange(const std::map<int, int>& coins);

	// Oblicza sposób wydania reszty dla podanej kwoty na podstawie dostêpnych monet
	ChangeResult makeChange(int amount);

	// Zwroæ aktualny stan kasy
	const std::map<int, int>& getAvailableCoins() const;

	// Dodaj monety do kasy gdy klient p³aci
	void addCoins(int denomination);

private:
	//Stan kasy
	std::map<int, int> availableCoins;

};