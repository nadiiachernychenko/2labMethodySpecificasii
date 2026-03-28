#pragma once
#include "ISourceReader.h"
#include "ILogger.h"
#include "Lexer.h"
#include <vector>

class LexerRunner {
private:
    ISourceReader& reader;
    ILogger& logger;

public:
    LexerRunner(ISourceReader& reader, ILogger& logger);
    std::vector<Token> Run();
};