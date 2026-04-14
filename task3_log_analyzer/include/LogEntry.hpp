#pragma once
#include <string>


enum class LogLevel {
	INFO,
	WARN,
	ERROR,
	UNDEFINED // Dla logów, które nie pasuj¹ do ¿adnego poziomu np: literówki w poziomie logowania
};

struct LogEntry {
	std::string timestamp;
	LogLevel level;
	std::string source;
	std::string message;
};

// Zamiana stringa na enum LogLevel
inline LogLevel parseLogLevel(const std::string& level) {
	if (level == "INFO") {
		return LogLevel::INFO;
	}
	else if (level == "WARN") {
		return LogLevel::WARN;
	}
	else if (level == "ERROR") {
		return LogLevel::ERROR;
	}
	else {
		return LogLevel::UNDEFINED;
	}
}

// Zamiana enum LogLevel na stringa
inline std::string logLevelToString(LogLevel level) {
	switch (level) {
		case LogLevel::INFO:
			return "INFO";

		case LogLevel::WARN:
			return "WARN";

		case LogLevel::ERROR:
			return "ERROR";

		default:
			return "UNDEFINED";
	}
}