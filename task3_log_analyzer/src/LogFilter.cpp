#include "LogFilter.hpp"

std::vector<LogEntry> LogFilter::filter(const std::vector<LogEntry>& entries, const FilterQuery& query) {
	
	std::vector<LogEntry> filteredEntries;

	for (const LogEntry& entry : entries) {
		if (!query.level.empty() && !matchesLevel(entry, query.level)) {
			continue;
		}

		if(!query.source.empty() && !matchesSource(entry, query.source)) {
			continue;
		}

		if(!query.message.empty() && !matchesMessage(entry, query.message)) {
			continue;
		}

		if (!query.timeFrom.empty() || !query.timeTo.empty()) {
			if (!matchesTimeRange(entry, query.timeFrom, query.timeTo)) {
				continue;
			}
		}
		// Jeœli wpis przeszed³ wszystkie filtry, dodaj go do wyników
		filteredEntries.push_back(entry);

	}
	return filteredEntries;
}

bool LogFilter::matchesLevel(const LogEntry& entry, const std::string& level) {
	return logLevelToString(entry.level) == level;
}

bool LogFilter::matchesSource(const LogEntry& entry, const std::string& source) {
	return entry.source == source;
}

bool LogFilter::matchesMessage(const LogEntry& entry, const std::string& message) {
	return entry.message.find(message) != std::string::npos;
}

bool LogFilter::matchesTimeRange(const LogEntry& entry, const std::string& from, const std::string& to) {
	
	if(!from.empty() && entry.timestamp < from) {
		return false;
	}

	if(!to.empty() && entry.timestamp > to) {
		return false;
	}

	return true;
}

