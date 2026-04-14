#pragma once
#include <string>
#include <vector>
#include "LogEntry.hpp"

struct FilterQuery {
	std::string level;
	std::string source;
	std::string message;
	std::string timeFrom;
	std::string timeTo;
};

class LogFilter {
public:
	std::vector<LogEntry> filter(const std::vector<LogEntry>& entries, const FilterQuery& query);

private:
	bool matchesLevel(const LogEntry& entry, const std::string& level);
	bool matchesSource(const LogEntry& entry, const std::string& source);
	bool matchesMessage(const LogEntry& entry, const std::string& message);
	bool matchesTimeRange(const LogEntry& entry, const std::string& timeFrom, const std::string& timeTo);
};