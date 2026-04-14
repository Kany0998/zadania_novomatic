#pragma once
#include <string>
#include <vector>
#include "LogEntry.hpp"

class LogParser {
public:
	// wczytaj dane z plikow i zwroc wektor wpisow
	std::vector<LogEntry> parseFile(const std::string& filePath);

	// parsuje pojedyncza linie tekstu
	LogEntry parseLine(const std::string& line);
};