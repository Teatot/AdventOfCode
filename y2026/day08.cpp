#include <iostream>
#include "FileReader.hpp"

std::vector<std::string> extractInput(const std::vector<std::string>& input);

void part1(const std::string& seed, const int& passwordStart, const int& passwordLength);
void part2(const std::string& seed, const int& passwordStart, const int& passwordLength);

std::string reverseString(const std::string& s);
char findCharAtIndex(const std::string& seed, const long& index, const long& curWindowSize, const long& curWindowStart, const long& curEnd);

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Error: File Not Provided" << std::endl;
    }
    FileReader reader = FileReader(argv[1]);
    reader.extractContent();

    auto input = extractInput(reader.getContent());
    std::string seed = input[0];
    int passwordStart = std::stoi(input[1]);
    int passwordLength = std::stoi(input[2]);

    part1(seed, passwordStart, passwordLength);
    part2(seed, passwordStart, passwordLength);
    return 0;
}

std::vector<std::string> extractInput(const std::vector<std::string>& input) {
    std::vector<std::string> data{};
    for (const std::string& s : input) {
        data.push_back(s.substr(s.find(':') + 2));
    }
    return data;
}

void part1(const std::string& seed, const int& passwordStart, const int& passwordLength) {
    auto s = seed;
    int windowSize = 1;
    int windowPos = 0;
    int size = seed.size();

    while (size < passwordStart + passwordLength) {
        std::string extension = s.substr(windowPos, windowSize);
        s.append(reverseString(extension));

        size += extension.size();
        windowPos++;
        windowSize++;
    }
    std::cout << "PART 1: " << s.substr(passwordStart - 1, passwordLength) << std::endl;
}

void part2(const std::string& seed, const int& passwordStart, const int& passwordLength) {
    auto s = seed;
    long windowSize = 1;
    long windowPos = 0;
    long size = seed.size();
    long newStart = passwordStart + 100000000000000L;

    while (size < newStart + passwordLength) {
        size += windowSize;
        windowPos++;
        windowSize++;
    }

    std::string result{};
    for (long offset = 0; offset < passwordLength; offset++) {
        result.push_back(findCharAtIndex(seed, newStart + offset - 1, windowSize - 1, windowPos - 1, size));
    }

    std::cout << "PART 2: " << result << std::endl;
}

std::string reverseString(const std::string& s) {
    if (s.size() == 1) return s;

    std::string result{};
    for (int i = s.size() - 1; i >= 0; i--) {
        result.push_back(s[i]);
    }
    return result;
}

char findCharAtIndex(const std::string& seed, const long& index, const long& curWindowSize, const long& curWindowStart, const long& curEnd) {
    auto cIndex = index;
    auto cWindSize = curWindowSize;
    auto cWindStart = curWindowStart;
    auto cEnd = curEnd;
    while (cIndex >= seed.size()) {
        long prevEnd = cEnd - cWindSize;
        long offset = cIndex - prevEnd;
        long newIndex = cWindStart + cWindSize - offset - 1;

        cWindSize--; 
        cWindStart--;
        cEnd = prevEnd;

        if (offset < 0) continue;

        cIndex = newIndex;
    }
    return seed[cIndex];
}