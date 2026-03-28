#include "FileSourceReader.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

FileSourceReader::FileSourceReader(const std::string& filename)
    : filename(filename) {
}

std::string FileSourceReader::ReadSource() {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}