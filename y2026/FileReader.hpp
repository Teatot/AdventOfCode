#ifndef FILEREADER_HPP
#define FILEREADER_HPP

#include <iostream>
#include <fstream>

class FileReader {
public:
    FileReader(const std::string fileName);
    int extractContent();
    void printContent() const;

    std::vector<std::string> getContent() const;

private:
    std::string fileName;
    std::vector<std::string> content;
};

#endif