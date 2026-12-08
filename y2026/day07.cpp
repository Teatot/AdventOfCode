#include "FileReader.hpp"
#include <iostream>
#include <queue>
#include <unordered_set>

using ConnectionMap = std::unordered_map<std::string, std::pair<std::string, std::string>>;

std::vector<std::vector<std::string>> splitWhiteSpace(const std::vector<std::string>& input);
ConnectionMap getConnectionMap(const std::vector<std::vector<std::string>>& input);
std::pair<std::string, std::string> splitPosition(const std::string& pos);

void part1(const ConnectionMap& connMap);
void part2(const ConnectionMap& connMap);

std::pair<std::string, std::string> traverseForPosition(
    const ConnectionMap& connMap,
    ConnectionMap& updatedMap,
    const std::string& key
);

bool isNumber(const std::string& s);
std::pair<std::string, std::string> splitOffset(const std::string& s);

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Error: File not Provided" << std::endl;
    }
    FileReader reader = FileReader(argv[1]);
    reader.extractContent();

    std::vector<std::vector<std::string>> split = splitWhiteSpace(reader.getContent());
    ConnectionMap connMap = getConnectionMap(split);

    part1(connMap);
    part2(connMap);
    return 0;
}

void part1(const ConnectionMap& connMap) {
    ConnectionMap updatedMap;

    const std::string searchKey = "SHOVEL";
    const auto [xPos, yPos] = traverseForPosition(connMap, updatedMap, searchKey);
    std::cout << "PART 1: " << xPos << "," << yPos << std::endl;
}

void part2(const ConnectionMap& connMap) {

    const std::string searchKey = "X";
}

std::vector<std::vector<std::string>> splitWhiteSpace(const std::vector<std::string>& input) {
    std::vector<std::vector<std::string>> result{};
    for (const std::string& line : input) {

        std::vector<std::string> segment{};
        std::string newLine{};
        for (const char& c : line) {
            if (c == ' ') {
                segment.push_back(newLine);
                newLine = "";
            }
            else {
                newLine.push_back(c);
            }
        }
        segment.push_back(newLine);
        result.push_back(segment);
    }
    return result;
}

ConnectionMap getConnectionMap(const std::vector<std::vector<std::string>>& input) {
    ConnectionMap map{};
    std::queue<std::vector<std::string>> queue{};

    for (const std::vector<std::string>& sequence : input) {
        const int size = sequence.size();
        std::string key = sequence.front();
        // Specific Location Position
        if (size == 4) {
            std::pair<std::string, std::string> pos = splitPosition(sequence.back());
            map[key] = pos;
        }
        // Directions based on another location
        else if (size == 5) {
            auto [xOffset, yOffset] = splitPosition(sequence.at(2));
            std::string ref = sequence.back();
            map[key] = {ref + xOffset, ref + yOffset};
        }
        // Inbetween Two Locations
        else if (size == 6) {
            std::string lowerRef = sequence.at(3);
            std::string upperRef = sequence.back();
            map[key] = {lowerRef, upperRef};
        }
    }
    return map;
}

std::pair<std::string, std::string> splitPosition(const std::string& pos) {
    auto commaLocation = pos.find(',');
    std::string first = pos.substr(0, commaLocation);
    std::string second = pos.substr(commaLocation + 1);
    return {first, second};
}

std::pair<std::string, std::string> traverseForPosition(
    const ConnectionMap& connMap,
    ConnectionMap& updatedMap,
    const std::string& key
) {
    if (updatedMap.find(key) != updatedMap.end()) {
        return updatedMap[key];
    }

    const auto [xPos, yPos] = connMap.at(key);

    if (isNumber(xPos) && isNumber(yPos)) {
        updatedMap[key] = {xPos, yPos};
        return {xPos, yPos};
    }
    const auto [xHost, xOffset] = splitOffset(xPos);
    const auto [yHost, yOffset] = splitOffset(yPos);
    // Offset
    if (xHost == yHost) {
        const auto [x, y] = traverseForPosition(connMap, updatedMap, xHost);
        const std::string newX = std::to_string(std::stoi(x) + std::stoi(xOffset));
        const std::string newY = std::to_string(std::stoi(y) + std::stoi(yOffset));
        updatedMap[key] = {newX, newY};
        return {newX, newY};
    }
    const auto [lowX, lowY] = traverseForPosition(connMap, updatedMap, xHost);
    const auto [uppX, uppY] = traverseForPosition(connMap, updatedMap, yHost);
    const std::string newX = std::to_string((int) (std::stoi(lowX) + std::stoi(uppX)) / 2);
    const std::string newY = std::to_string((int) (std::stoi(lowY) + std::stoi(uppY)) / 2);
    updatedMap[key] = {newX, newY};
    return {newX, newY};
}


bool isNumber(const std::string& s) {
    if (s.empty()) return false;
    for (const char& c : s) {
        if (!std::isdigit(c)) return false;
    }
    return true;
}

std::pair<std::string, std::string> splitOffset(const std::string& s) {

    if (s.find('-') != std::string::npos) {
        auto pos = s.find('-');
        return {s.substr(0, pos), s.substr(pos)};
    }
    else if (s.find('+') != std::string::npos) {
        auto pos = s.find('+');
        return {s.substr(0, pos), s.substr(pos)};
    }
    return {s, "0"};
}