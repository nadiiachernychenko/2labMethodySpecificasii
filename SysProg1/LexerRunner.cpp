#include "LexerRunner.h"

LexerRunner::LexerRunner(ISourceReader& reader, ILogger& logger)
    : reader(reader), logger(logger) {
}

std::vector<Token> LexerRunner::Run() {
    logger.Log("start lexer run");

    std::string source = reader.ReadSource();

    logger.Log("source loaded");

    Lexer lexer(source);
    auto tokens = lexer.tokenize();

    logger.Log("tokenization finished");

    return tokens;
}