#pragma once
#include "ISourceReader.h"
#include <string>

class FileSourceReader : public ISourceReader {
private:
    std::string filename;

public:
    explicit FileSourceReader(const std::string& filename);
    std::string ReadSource() override;
};