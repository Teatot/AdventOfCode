#include <iostream>
#include <string>
#include <unordered_map>
#include "FileReader.hpp"

void part1(const std::string program);
void part2(const std::string program);
int computeHopDistance(const char cur, const char next);
int getNextInstruction(const int curInd, std::vector<std::pair<char, int>>& frequency);

const std::unordered_map<char, int> CODES = {
    {'r', 1},
    {'o', 2},
    {'y', 3},
    {'g', 4},
    {'b', 5},
    {'v', 6}
};
const int CODES_SIZE = CODES.size();

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Error: please provide an input filename" << std::endl;
        return 1;
    }
    FileReader reader = FileReader(argv[1]);
    reader.extractContent();

    const std::string program = reader.getContent()[0];

    part1(program);
    part2(program);

    return 0;
}

void part1(const std::string program) {
    int elapsedDistance = 0;
    char curPos = 'r';

    for (const char nextPos : program) {
        elapsedDistance += computeHopDistance(curPos, nextPos);
        curPos = nextPos;
    }

    std::cout << "PART 1: " << elapsedDistance << std::endl;
}

void part2(const std::string program) {
    int elapsedDistance = 0;
    int curPos = 0;
    std::vector<std::pair<char, int>> code_map = {
        {'r', 0},
        {'o', 0},
        {'y', 0},
        {'g', 0},
        {'b', 0},
        {'v', 0}
    };

    for (const char code : program) {
        int index = CODES.at(code) - 1;
        code_map[index].second++;
    }

    int nextPos;
    while ((nextPos = getNextInstruction(curPos, code_map)) != -1) {
        char curInstruct = code_map[curPos].first;
        char nextIntruct = code_map[nextPos].first;
        elapsedDistance += computeHopDistance(curInstruct, nextIntruct);
        curPos = nextPos;
    }

    std::cout << "PART 2: " << elapsedDistance << std::endl;
}

int computeHopDistance(const char cur, const char next) {
    int difference = CODES.at(next) - CODES.at(cur);

    if (difference > 0) {
        return difference;
    }
    return CODES_SIZE + difference;
}

int getNextInstruction(const int curInd, std::vector<std::pair<char, int>>& frequency) {
    for (int offset = 0; offset < CODES_SIZE; offset++) {
        int difference = curInd - offset;
        int ind = difference >= 0 ? difference : difference + CODES_SIZE;

        auto& curInstruction = frequency[ind];
        if (curInstruction.second > 0) {
            curInstruction.second--;
            return ind;
        }
    }
    return -1; // No More Instructions Left
}