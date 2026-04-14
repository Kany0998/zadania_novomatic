#include <gtest/gtest.h>
#include "LogParser.hpp"
#include "LogFilter.hpp"

class LogAnalyzerTest : public ::testing::Test {
protected:
    void SetUp() override {
        LogParser parser;
        entries = {
            parser.parseLine("[2023-10-25T10:00:00] [INFO] [AuthService] User logged in successfully"),
            parser.parseLine("[2023-10-25T10:05:12] [ERROR] [Database] Connection timeout"),
            parser.parseLine("[2023-10-25T10:15:30] [WARN] [AuthService] Multiple failed login attempts"),
            parser.parseLine("[2023-10-25T10:20:00] [ERROR] [Payment] Transaction rejected: insufficient funds"),
            parser.parseLine("[2023-10-25T10:25:00] [INFO] [Payment] Transaction 12345 processed")
        };
    }

    std::vector<LogEntry> entries;
    LogFilter filter;
};

// Sprawdza filtrowanie wpisów po Source
TEST_F(LogAnalyzerTest, FilterBySource) {
    FilterQuery query;
    query.source = "AuthService";

    std::vector<LogEntry> results = filter.filter(entries, query);

    EXPECT_EQ(results.size(), 2);
    EXPECT_EQ(results[0].timestamp, "2023-10-25T10:00:00");
    EXPECT_EQ(results[0].source, "AuthService");
    EXPECT_EQ(results[0].level, LogLevel::INFO);
    EXPECT_EQ(results[1].timestamp, "2023-10-25T10:15:30");
    EXPECT_EQ(results[1].source, "AuthService");
    EXPECT_EQ(results[1].level, LogLevel::WARN);
}

// Sprawdzenie kombinacji LOG_LEVEL + przedzia³ czasowy
TEST_F(LogAnalyzerTest, FilterByLevelAndTimeRange) {
    FilterQuery query;
    query.level = "ERROR";
    query.timeFrom = "2023-10-25T10:00:00";
    query.timeTo = "2023-10-25T10:10:00";

    std::vector<LogEntry> results = filter.filter(entries, query);

    EXPECT_EQ(results.size(), 1);
    EXPECT_EQ(results[0].timestamp, "2023-10-25T10:05:12");
    EXPECT_EQ(results[0].source, "Database");
    EXPECT_EQ(results[0].level, LogLevel::ERROR);
}

// Sprawdza filtrowanie po fragmencie treœci wiadomoœci
TEST_F(LogAnalyzerTest, FilterByMessagePartial) {
    FilterQuery query;
    query.message = "Transaction";

    std::vector<LogEntry> results = filter.filter(entries, query);

    EXPECT_EQ(results.size(), 2);
    EXPECT_EQ(results[0].timestamp, "2023-10-25T10:20:00");
    EXPECT_EQ(results[0].level, LogLevel::ERROR);
    EXPECT_EQ(results[0].source, "Payment");
    EXPECT_EQ(results[1].timestamp, "2023-10-25T10:25:00");
    EXPECT_EQ(results[1].level, LogLevel::INFO);
    EXPECT_EQ(results[1].source, "Payment");
}