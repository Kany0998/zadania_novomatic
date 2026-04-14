#include "CoinChange.hpp"

CoinChange::CoinChange(const std::map<int, int>& coins) : availableCoins(coins) {}

const std::map<int, int>& CoinChange::getAvailableCoins() const {
	return availableCoins;
}

void CoinChange::addCoins(int denomination) {
	availableCoins[denomination]++;
}

ChangeResult CoinChange::makeChange(int amount) {
	//Nie wiemy jaki bedzie wynik, wiêc na razie mamy niepowodzenie
	ChangeResult result;
	result.success = false;

	// Tworzymy kopiê dostêpnych monet, aby nie modyfikowaæ stanu kasy podczas obliczeñ
	std::map<int, int> tempCoins = availableCoins;
	std::map<int, int> coinUsed; // Przechowuje jakie monety zosta³y u¿yte do wydania reszty

	int remainingAmount = amount;

	// Iterujemy po nomina³ach od najwiêkszego do najmniejszego w odwroconej mapie
	for (auto i = tempCoins.rbegin(); i != tempCoins.rend(); ++i) {
		int denomination = i->first;
		int count = i->second;
		
		// Jeœli nomina³ jest wiêkszy ni¿ pozosta³a kwota, pomijamy go
		if (denomination > remainingAmount) {
			continue;
		}

		// Obliczamy ile monet tego nomina³u mo¿emy u¿yæ
		int needed = remainingAmount / denomination;
		int use = std::min(needed, count);

		if (use > 0) {
			coinUsed[denomination] = use;
			remainingAmount -= use * denomination;
			i->second -= use; // Aktualizujemy tymczasowy stan kasy
		}

		if (remainingAmount == 0) {
			result.success = true;
			result.change = coinUsed;
			availableCoins = tempCoins; // Aktualizujemy stan kasy tylko jeœli uda³o siê wydaæ resztê
			return result;
		}


	}
	return result;
}