#include <iostream>
#include "FileReader.hpp"

std::vector<int> getFrequencyMap(const FileReader& reader);
void part1(const std::vector<int> frequencyMap);
void part2(const std::vector<int> frequencyMap);

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Error: please provide an input filename" << std::endl;
        return 1;
    }
    FileReader reader = FileReader(argv[1]);
    reader.extractContent();

    const std::vector<int> frequencyMap = getFrequencyMap(reader);

    part1(frequencyMap);
    part2(frequencyMap);
    return 0;
}

std::vector<int> getFrequencyMap(const FileReader& reader) {
    const int MAX_NUM = 1000;
    std::vector<int> frequency_map(MAX_NUM);

    for (std::string num : reader.getContent()) {
        frequency_map[std::stoi(num)]++;
    }
    return frequency_map;
}


void part1(const std::vector<int> frequencyMap) {

    std::vector<std::pair<int, int>> maxes(3);

    for (int num = 0; num < frequencyMap.size(); num++) {
        const int count = frequencyMap[num];
        
        // New Most Common
        if (maxes[0].first < count) {
            maxes[2] = maxes[1];
            maxes[1] = maxes[0];
            maxes[0] = {count, num};
        }
        // Second Most Common
        else if (maxes[1].first < count) {
            maxes[2] = maxes[1];
            maxes[1] = {count, num};
        }
        // Third Most Common
        else if (maxes[2].first < count) {
            maxes[2] = {count, num};
        }
    }

    int product = 1;
    for (const std::pair<int, int> pair : maxes) {
        product *= pair.second;
    }

    std::cout << "PART 1: " << product << std::endl;
}

void part2(const std::vector<int> frequencyMap) {

    std::vector<std::pair<int, int>> mins(3, {INT_MAX, 0});

    for (int num = 0; num < frequencyMap.size(); num++) {
        const int count = frequencyMap[num];
        const std::pair<int, int> val = {count, num};

        if (!count) continue;

        // Least Common
        if (mins[0].first > count) {
            mins[2] = mins[1];
            mins[1] = mins[0];
            mins[0] = val;
        }
        // Second least common
        else if (mins[1].first > count) {
            mins[2] = mins[1];
            mins[1] = val;
        }
        // Third least common
        else if (mins[2].first > count) {
            mins[2] = val;
        }
    }

    int product = 1;
    for (const std::pair<int, int> pair : mins) {
        product *= pair.second;
    }

    std::cout << "PART 2: " << product << std::endl;
}