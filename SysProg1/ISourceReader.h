#pragma once
#include <string>

class ISourceReader {
public:
    virtual ~ISourceReader() = default;
    virtual std::string ReadSource() = 0;
};