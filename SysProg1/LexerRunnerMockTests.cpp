#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <stdexcept>
#include <vector>
#include <string>

#include "LexerRunner.h"
#include "ISourceReader.h"
#include "ILogger.h"

using ::testing::_;
using ::testing::HasSubstr;
using ::testing::InSequence;
using ::testing::Return;
using ::testing::Throw;

class MockSourceReader : public ISourceReader {
public:
    MOCK_METHOD(std::string, ReadSource, (), (override));
};

class MockLogger : public ILogger {
public:
    MOCK_METHOD(void, Log, (const std::string& message), (override));
};

TEST(LexerRunnerMockTest, ProcessesValidSourceFromMockReader) {
    MockSourceReader mockReader;
    MockLogger mockLogger;

    EXPECT_CALL(mockReader, ReadSource())
        .Times(1)
        .WillOnce(Return("program test"));

    EXPECT_CALL(mockLogger, Log(_))
        .Times(3);

    LexerRunner runner(mockReader, mockLogger);
    auto tokens = runner.Run();

    ASSERT_EQ(tokens.size(), 2u);
    EXPECT_EQ(tokens[0].value, "program");
    EXPECT_EQ(tokens[0].type, TokenType::Keyword);
    EXPECT_EQ(tokens[1].value, "test");
    EXPECT_EQ(tokens[1].type, TokenType::Identifier);
}

TEST(LexerRunnerMockTest, VerifiesCallOrder) {
    MockSourceReader mockReader;
    MockLogger mockLogger;

    InSequence seq;

    EXPECT_CALL(mockLogger, Log("start lexer run"));
    EXPECT_CALL(mockReader, ReadSource())
        .WillOnce(Return("program test"));
    EXPECT_CALL(mockLogger, Log("source loaded"));
    EXPECT_CALL(mockLogger, Log("tokenization finished"));

    LexerRunner runner(mockReader, mockLogger);
    auto tokens = runner.Run();

    ASSERT_EQ(tokens.size(), 2u);
}

TEST(LexerRunnerMockTest, ReaderThrowsException) {
    MockSourceReader mockReader;
    MockLogger mockLogger;

    EXPECT_CALL(mockLogger, Log("start lexer run"));
    EXPECT_CALL(mockReader, ReadSource())
        .WillOnce(Throw(std::runtime_error("File read error")));
    EXPECT_CALL(mockLogger, Log("source loaded"))
        .Times(0);
    EXPECT_CALL(mockLogger, Log("tokenization finished"))
        .Times(0);

    LexerRunner runner(mockReader, mockLogger);

    EXPECT_THROW(runner.Run(), std::runtime_error);
}

TEST(LexerRunnerMockTest, LexerThrowsExceptionForInvalidSource) {
    MockSourceReader mockReader;
    MockLogger mockLogger;

    EXPECT_CALL(mockReader, ReadSource())
        .WillOnce(Return("'HELLO"));

    EXPECT_CALL(mockLogger, Log(_))
        .Times(2);

    LexerRunner runner(mockReader, mockLogger);

    EXPECT_THROW(runner.Run(), std::runtime_error);
}

TEST(LexerRunnerMockTest, UsesParameterMatcherForLoggerMessage) {
    MockSourceReader mockReader;
    MockLogger mockLogger;

    EXPECT_CALL(mockReader, ReadSource())
        .WillOnce(Return("program test"));

    EXPECT_CALL(mockLogger, Log(HasSubstr("start")))
        .Times(1);
    EXPECT_CALL(mockLogger, Log(HasSubstr("source")))
        .Times(1);
    EXPECT_CALL(mockLogger, Log(HasSubstr("finished")))
        .Times(1);

    LexerRunner runner(mockReader, mockLogger);
    auto tokens = runner.Run();

    ASSERT_FALSE(tokens.empty());
}

TEST(LexerRunnerMockTest, ReturnsDifferentValuesOnSequentialCalls) {
    MockSourceReader mockReader;
    MockLogger mockLogger;

    EXPECT_CALL(mockReader, ReadSource())
        .Times(3)
        .WillOnce(Return("program one"))
        .WillOnce(Return("program two"))
        .WillOnce(Return("program three"));

    EXPECT_CALL(mockLogger, Log(_))
        .Times(9);

    LexerRunner runner(mockReader, mockLogger);

    auto tokens1 = runner.Run();
    auto tokens2 = runner.Run();
    auto tokens3 = runner.Run();

    ASSERT_EQ(tokens1[1].value, "one");
    ASSERT_EQ(tokens2[1].value, "two");
    ASSERT_EQ(tokens3[1].value, "three");
}