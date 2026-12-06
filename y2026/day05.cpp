#include <iostream>
#include "FileReader.hpp"
#include <unordered_set>
#include <numeric>


std::vector<std::string> extractIntructions(const std::vector<std::string>& input);
void part1(const std::vector<std::string>& instructions);
void part2(const std::vector<std::string>& instructions);

void threeCombinationSums(
    std::unordered_set<int>& setOfDistinctSums,
    std::vector<std::unordered_set<std::string>>& stepRef,
    const std::vector<std::string>& instructions,
    const int& curStep,
    const std::string& curNum
);
void anyCombinationSums(
    std::unordered_set<long>& setOfDistinctSums,
    std::unordered_set<std::string>& seenNumSet,
    const std::vector<std::string>& instructions,
    const std::string& curNum
);

std::string applyInstruction(const std::string& num, const std::string& instruction, const int digitCap = -1);
std::string toOctal(const std::string& num);
std::string replaceAWithB(const std::string& num, const char& A, const char& B);

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Error: File not Provided" << std::endl;
    }
    FileReader reader = FileReader(argv[1]);
    reader.extractContent();

    const std::vector<std::string> instructions = extractIntructions(reader.getContent());
    part1(instructions);
    part2(instructions);

    return 0;
}

std::vector<std::string> extractIntructions(const std::vector<std::string>& input) {
    std::vector<std::string> instructions{};
    std::string element;

    for (const char& ch : input[0]) {
        if (ch == '[') {
            element = "";
        }
        else if (ch == ']') {
            instructions.push_back(element);
        }
        else {
            element.push_back(ch);
        }
    }
    return instructions;
}

void part1(const std::vector<std::string>& instructions) {
    std::unordered_set<int> setOfSums{};
    std::vector<std::unordered_set<std::string>> stepRef(3);

    threeCombinationSums(setOfSums, stepRef, instructions, 0, "0");
    std::cout << "PART 1: " << std::accumulate(setOfSums.begin(), setOfSums.end(), 0) << std::endl;
}

void part2(const std::vector<std::string>& instructions) {
    std::unordered_set<long> setOfSums{};
    std::unordered_set<std::string> seenSet(instructions.size());

    anyCombinationSums(setOfSums, seenSet, instructions, "0");
    std::cout << "PART 2: " << std::accumulate(setOfSums.begin(), setOfSums.end(), 0L) << std::endl;
}

void threeCombinationSums(
    std::unordered_set<int>& setOfDistinctSums,
    std::vector<std::unordered_set<std::string>>& stepRef,
    const std::vector<std::string>& instructions,
    const int& curStep,
    const std::string& curNum
){
    if (curStep == 3) {
        setOfDistinctSums.insert(std::stoi(curNum));
        return;
    }

    if (stepRef[curStep].find(curNum) != stepRef[curStep].end()) {
        return;
    }
    stepRef[curStep].insert(curNum);

    for (const std::string& instruct : instructions) {
        std::string newNum = applyInstruction(curNum, instruct);
        threeCombinationSums(setOfDistinctSums, stepRef, instructions, curStep + 1, newNum);
    }
}

void anyCombinationSums(
    std::unordered_set<long>& setOfDistinctSums,
    std::unordered_set<std::string>& seenNumSet,
    const std::vector<std::string>& instructions,
    const std::string& curNum
) {
    if (seenNumSet.find(curNum) != seenNumSet.end()) {
        return;
    }
    seenNumSet.insert(curNum);
    setOfDistinctSums.insert(std::stoi(curNum));

    for (const std::string& instruct : instructions) {
        std::string newNum = applyInstruction(curNum, instruct, 4);
        anyCombinationSums(setOfDistinctSums, seenNumSet, instructions, newNum);
    }
}

std::string applyInstruction(const std::string& num, const std::string& instruction, const int digitCap) {
    std::string result{};
    // [bksp]
    if (instruction[0] == 'b') {
        result = (num.size() == 1) ? "0" : std::string(num.begin(), num.end() - 1);
    }
    // [oct]
    else if (instruction[0] == 'o') {
        result = toOctal(num);
    }
    // [*A]
    else if (instruction[0] == '*') {
        int product = std::stoi(num) * (instruction.back() - '0');
        result = std::to_string(product);
    }
    // [/A]
    else if (instruction[0] == '/') {
        int dividend = (int) (std::stoi(num) / (instruction.back() - '0'));
        result = std::to_string(dividend);
    }
    // [A->B]
    else if (instruction.size() > 1) {
        result = replaceAWithB(num, instruction.front(), instruction.back());
    }
    // [A]
    else {
        result = (num == "0") ? instruction : num + instruction[0];
    }

    if (digitCap != -1 && result.size() > digitCap) {
        return num;
    }

    return result;
}

std::string toOctal(const std::string& num) {
    int value = std::stoi(num);
    if (value == 0) return num;

    std::string result{};
    while (value > 0) {
        result.push_back('0' + (value % 8));
        value /= 8;
    }
    std::reverse(result.begin(), result.end());
    return result;
}

std::string replaceAWithB(const std::string& num, const char& A, const char& B) {
    std::string result{};
    for (const char& c : num) {
        if (c == A) {
            result.push_back(B);
        }
        else {
            result.push_back(c);
        }
    }
    return result;
}