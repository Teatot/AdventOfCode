#include "FileReader.hpp"

FileReader::FileReader(const std::string fileName) {
    this->fileName = fileName;
    this->content = {};
}

std::vector<std::string> FileReader::getContent() const {
    return content;
}

void FileReader::printContent() const {
    for (const std::string line : content) {
        std::cout << line << std::endl;
    }
}

int FileReader::extractContent() {
    std::ifstream file(fileName);

    if (!file) {
        std::cerr << "Could not open " << fileName << std::endl;
        return 1;
    }

    std::string line;
    while (std::getline(file, line)) {
        content.push_back(line);
    }

    return 0;
}