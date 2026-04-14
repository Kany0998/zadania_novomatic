#include <iostream>
#include <string>
#include "LogParser.hpp"
#include "LogFilter.hpp"

void printEntry(const LogEntry& entry) {
	std::cout << "[" << entry.timestamp << "] "
			  << "[" << logLevelToString(entry.level) << "] "
			  << "[" << entry.source << "] "
			  << entry.message << std::endl;
}

void printResults(const std::vector<LogEntry>& entries) {
	if (entries.empty()) {
		std::cout << "Brak logow spelniajacych kryteria." << std::endl;
		return;
	}
	for (const LogEntry& entry : entries) {
		printEntry(entry);
	}
}

std::string extractValue(const std::string& query, const std::string& key) {
	// Szukamy wzorca np: SOURCE="
	std::string prefix = key + "=\"";

	// zwracamy pozycje poczatku wzorca lub npos jeœli nie znaleziono
	size_t start = query.find(prefix);
	if(start == std::string::npos) {
		return "";
	}

	// Pozycja poczatku wartosci to pozycja poczatku wzorca + dlugosc wzorca
	size_t valueStart = start + prefix.size();

	// Szukamy pozycji konca wartosci czyli nastepnego znaku " po pozycji poczatku wartosci lub npos jeœli nie znaleziono
	size_t valueEnd = query.find("\"", valueStart);
	if (valueEnd == std::string::npos) {
		return "";
	}

	//Zwracamy substring od pozycji poczatku wartosci do pozycji konca wartosci
	return query.substr(valueStart, valueEnd - valueStart);
}

void extractTimeRange(const std::string& query, std::string& from, std::string& to) {
	// Sprawdzamy czy query zawiera TIMESTAMP
	size_t timestampPos = query.find("TIMESTAMP");

	if (timestampPos != std::string::npos) {
		// szukamy "od \"" od pozycji timestamp
		size_t fromPos = query.find("od \"", timestampPos);
		if (fromPos != std::string::npos) {
			size_t start = fromPos + 4; // 4 to dlugosc "od \""
			size_t end = query.find("\"", start); // szukamy konca wartosci od pozycji start

			if (end != std::string::npos) {
				from = query.substr(start, end - start);// wyciagamy date od
			}
		}

		// szukamy "do \"" od pozycji timestamp
		size_t toPos = query.find("do \"", timestampPos);
		if (toPos != std::string::npos) {
			size_t start = toPos + 4;
			size_t end = query.find("\"", start);

			if (end != std::string::npos) {
				to = query.substr(start, end - start);// wyciagamy date do
			}
		}
		return; //Timestamp zosta³ przetworzony, mo¿emy zakoñczyæ funkcjê
	}
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
		std::cout << "Uzycie: log_analyzer <sciezka_do_pliku_logu>" << std::endl;
		return 1;
    }

	LogParser parser;
	std::vector<LogEntry> entries = parser.parseFile(argv[1]);

	if (entries.empty()) {
		std::cout << "Brak logow do analizy." << std::endl;
		return 1;
	}

	std::cout << "Wczytano " << entries.size() << " logow." << std::endl;
	std::cout << "|-|-|-|-|-|-|-|-|-|-|-|-|-|-|-|-|-|" << std::endl;
	std::cout << "Skladnia zapytania: " << std::endl;
	std::cout <<"TIMESTAMP od \"YYYY-MM-DDTHH-MM-SS\" do \"YYYY-MM-DDTHH:MM:SS\""<< std::endl;
	std::cout << "LOG_LEVEL=\"INFO|WARN|ERROR\"" << std::endl;
	std::cout << "SOURCE=\"nazwa_zrodla\"" << std::endl;
	std::cout << "MESSAGE=\"fragment_wiadomosci\"" << std::endl;
	std::cout << "Kombinacje zapytan sa dozwolone, np LOG_LEVEL=\"ERROR\" TIMESTAMP od \"2023-10-25T10:00:00\" do \"2023-10-25T10:10:00\" " << std::endl;
	std::cout << "all - wyswietla wszystkie logi" << std::endl;
	std::cout << "exit - konczy program" << std::endl;
	std::cout << "|-|-|-|-|-|-|-|-|-|-|-|-|-|-|-|-|-|" << std::endl;

	LogFilter filter;
	std::string input;
	while (true) {
		std::cout << "Wprowadz zapytanie: ";
		std::getline(std::cin, input);

		if (input == "exit") {
			break;
		}

		else if (input == "all") {
			printResults(entries);
			continue;
		}

		FilterQuery query;
		query.level = extractValue(input, "LOG_LEVEL");
		query.source = extractValue(input, "SOURCE");
		query.message = extractValue(input, "MESSAGE");
		extractTimeRange(input, query.timeFrom, query.timeTo);

		std::cout << "Wyniki:" << std::endl;
		std::cout << "|-|-|-|-|-|-|-|-|-|-|-|-|-|-|-|-|-|" << std::endl;

		std::vector<LogEntry> results = filter.filter(entries, query);
		printResults(results);
	}
}