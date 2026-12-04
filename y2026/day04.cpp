#include <iostream>
#include "FileReader.hpp"
#include <numeric>

int part1(const std::vector<std::string>& sequence);
void part2(const std::vector<std::string>& sequence, const int& lowerbound);
bool validNumberOfInstructions(const std::string& barcode, const int& numOfInstruct);
int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Error: File not Provided" << std::endl;
        return 1;
    }
    FileReader reader = FileReader(argv[1]);
    reader.extractContent();

    const std::vector<std::string> sequence = reader.getContent();

    const int maximumNumberOfIntruct = part1(sequence);
    part2(sequence, maximumNumberOfIntruct);

    return 0;
}

int part1(const std::vector<std::string>& sequence) {
    int totalCost = 0;
    int maximumCost = 0;
    for (const std::string& barcode : sequence) {
        int numOfInstruct = 1;

        for (; numOfInstruct < barcode.size(); numOfInstruct++) {
            if (validNumberOfInstructions(barcode, numOfInstruct)) break;
        }
        totalCost += numOfInstruct;
        maximumCost = std::max(maximumCost, numOfInstruct);
    }
    std::cout << "PART 1: " << totalCost << std::endl;
    return maximumCost;
}

void part2(const std::vector<std::string>& sequence, const int& lowerbound) {
    const std::string barcode = std::accumulate(sequence.begin(), sequence.end(), std::string{});
    int numOfInstruct = lowerbound;
    for (; numOfInstruct < barcode.size(); numOfInstruct++) {
        if (validNumberOfInstructions(barcode, numOfInstruct)) break;
    }

    std::cout << "PART 2: " << numOfInstruct << std::endl;
}

bool validNumberOfInstructions(const std::string& barcode, const int& numOfInstruct) {
    std::unordered_map<int, char> positionToChar{};

    for (int i = 0; i < barcode.size(); i++) {
        if (barcode[i] == '?') continue;

        if (positionToChar.find(i % numOfInstruct) == positionToChar.end()) {
            positionToChar[i % numOfInstruct] = barcode[i];
            continue;
        }

        if (positionToChar[i % numOfInstruct] != barcode[i]) {
            return false;
        }
    }
    return true;
}