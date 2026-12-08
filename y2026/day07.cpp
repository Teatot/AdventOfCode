#include "FileReader.hpp"
#include <Eigen/Dense>
#include <iostream>
#include <queue>
#include <unordered_set>

using Position = std::pair<std::string, std::string>;
using ConnectionMap = std::unordered_map<std::string, std::vector<Position>>;
using PositionMap = std::unordered_map<std::string, Position>;

std::vector<std::vector<std::string>> splitWhiteSpace(const std::vector<std::string>& input);
ConnectionMap getConnectionMap(const std::vector<std::vector<std::string>>& input);
std::pair<std::string, std::string> splitPosition(const std::string& pos);

void part1(const ConnectionMap& connMap);
void part2(const ConnectionMap& connMap);

std::pair<std::string, std::string> traverseForPosition(
    const ConnectionMap& connMap,
    PositionMap& updatedMap,
    const std::string& key
);
bool isNumber(const std::string& s);
std::pair<std::string, std::string> splitOffset(const std::string& s);

std::vector<std::string> getRelatedVariables(const ConnectionMap& connMap, const std::string& key);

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
    PositionMap updatedMap;

    const std::string searchKey = "SHOVEL";
    const auto [xPos, yPos] = traverseForPosition(connMap, updatedMap, searchKey);
    std::cout << "PART 1: " << xPos << "," << yPos << std::endl;
}

void part2(const ConnectionMap& connMap) {
    const std::string searchKey = "X";
    std::vector<std::string> relatedVariables = getRelatedVariables(connMap, searchKey);

    // Building the Matrix
    std::unordered_map<std::string, int> column{};
    for (int i = 0; i < relatedVariables.size(); i++) {
        column[relatedVariables[i]] = i;
    }

    std::vector<std::pair<std::string, Position>> equations;
    for (const std::string& var : relatedVariables) {
        if (connMap.find(var) != connMap.end()) {
            for (const auto& position : connMap.at(var)) {
                equations.push_back({var, position});
            }
        }
    }

    Eigen::MatrixXd A = Eigen::MatrixXd::Zero(equations.size(), relatedVariables.size());
    Eigen::MatrixXd b = Eigen::MatrixXd::Zero(equations.size(), 2);

    // Populating the Matrices
    for (int row = 0; row < equations.size(); row++) {
        const auto& [name, position] = equations[row];
        const auto& [first, second] = position;
        const int col = column.at(name);

        if (isNumber(first) && isNumber(second)) {
            A(row, col) += 1;
            b(row, 0) = std::stod(first);
            b(row, 1) = std::stod(second);
            continue;
        }

        const auto [xHost, xOffset] = splitOffset(first);
        const auto [yHost, yOffset] = splitOffset(second);

        if (xHost == yHost) {
            A(row, col) += 1;
            A(row, column.at(xHost)) -= 1;
            b(row, 0) = std::stod(xOffset);
            b(row, 1) = std::stod(yOffset);
            continue;
        } 
        A(row, col) += 2;
        A(row, column.at(xHost)) -= 1;
        A(row, column.at(yHost)) -= 1;
    }

    // Solving the Matrix
    Eigen::FullPivLU<Eigen::MatrixXd> solver(A);
    Eigen::MatrixXd positions = solver.solve(b);
    const int index = column.at(searchKey);

    std::cout << "PART 2: " << positions(index, 0) << "," << positions(index, 1) << std::endl;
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
            map[key].push_back(pos);
        }
        // Directions based on another location
        else if (size == 5) {
            auto [xOffset, yOffset] = splitPosition(sequence.at(2));
            std::string ref = sequence.back();
            map[key].push_back({ref + xOffset, ref + yOffset});
        }
        // Inbetween Two Locations
        else if (size == 6) {
            std::string lowerRef = sequence.at(3);
            std::string upperRef = sequence.back();
            map[key].push_back({lowerRef, upperRef});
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
    PositionMap& updatedMap,
    const std::string& key
) {
    if (updatedMap.find(key) != updatedMap.end()) {
        return updatedMap[key];
    }

    // Preserve part 1's previous choice of the last definition.
    const auto [xPos, yPos] = connMap.at(key).back();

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

std::vector<std::string> getRelatedVariables(const ConnectionMap& connMap, const std::string& key) {
    std::vector<std::string> vars{};
    std::queue<std::string> next;
    next.push(key);

    while (!next.empty()) {
        std::string curVar = next.front();
        next.pop();

        if (std::find(vars.begin(), vars.end(), curVar) != vars.end()) continue;
        vars.push_back(curVar);

        for (const auto& [k, instructions] : connMap) {
            for (const auto& pos : instructions) {
                if (isNumber(pos.first) && isNumber(pos.second)) continue;

                const auto [xHost, xOffset] = splitOffset(pos.first);
                const auto [yHost, yOffset] = splitOffset(pos.second);

                if (k != curVar && xHost != curVar && yHost != curVar) continue;

                next.push(k);
                next.push(xHost);
                next.push(yHost);
            }
        }
    }
    return vars;
}
