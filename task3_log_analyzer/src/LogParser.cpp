#include "LogParser.hpp"
#include <fstream>
#include <iostream>

static std::string extractBracketContent(const std::string& line, size_t& pos) {
	size_t start = line.find('[', pos);
	size_t end = line.find(']', start);

	// Jeœli nie znaleziono nawiasów, zwróæ pusty string
	if (start == std::string::npos || end == std::string::npos) {
		pos = line.size(); // Przesuñ pozycjê na koniec, aby zakoñczyæ dalsze przeszukiwanie
		return "";
	}
	pos = end + 1; // Ustaw pozycjê na znak po zamkniêciu nawiasu
	return line.substr(start + 1, end - start - 1);
}


std::vector<LogEntry> LogParser::parseFile(const std::string& filePath) {
	std::vector<LogEntry> entries;
	std::ifstream file(filePath);

	if (!file.is_open()) {
		std::cerr << "Nie mozna otworzyc pliku: " << filePath << std::endl;
		return entries;
	}

	std::string line;

	while (std::getline(file, line)) {
		if (!line.empty()) {
			
			// usuwamy \r jeœli plik by³ zapisany w formacie Windows
			if (!line.empty() && line.back() == '\r') {
				line.pop_back();
			}
				
			entries.push_back(parseLine(line));
		}
	}

	return entries;
}

LogEntry LogParser::parseLine(const std::string& line) {
	// Format Log: [timestamp] [level] [source] message
	LogEntry entry;
	size_t pos = 0;

	entry.timestamp = extractBracketContent(line, pos);
	std::string levelStr = extractBracketContent(line, pos);
	entry.source = extractBracketContent(line, pos);
	entry.level = parseLogLevel(levelStr);

	// Reszta po trzech nawiasach to wiadomoœæ
	if (pos < line.size()) {
		entry.message = line.substr(pos);
		if (!entry.message.empty() && entry.message[0] == ' ') {
			entry.message.erase(0, 1); // Usuñ wiod¹c¹ spacjê
		}
	}
	return entry;
}