#include <iostream>
#include "FileReader.hpp"

std::vector<std::vector<char>> convertGrid(const FileReader& reader);

int part1(const std::vector<std::vector<char>>& grid);
int part2(const std::vector<std::vector<char>>& grid);

int findNextTreeOnRow(const std::vector<std::vector<char>>& grid, const int rowIndex, const int curCellIndex);
std::vector<int> findNextTreesOnRow(const std::vector<std::vector<char>>& grid, const int rowIndex, const int curCellIndex);
bool isSquare(const std::vector<std::vector<char>>& grid, const std::pair<int, int> position, const int distance);

std::vector<std::pair<int, int>> findAllTrees(const std::vector<std::vector<char>>& grid);
std::vector<std::pair<int, int>> filterTreesByRow(const std::vector<std::pair<int, int>>& trees, const int rowIndexBoundary);
std::vector<std::pair<int, int>> filterTreesByCells(const std::vector<std::pair<int, int>>& trees, const int cellIndexBoundary);
int computeRotatedSquares(const std::vector<std::vector<char>>& grid, const std::vector<std::pair<int, int>>& trees, const std::pair<int, int> position);
bool isRotatedSquare(const std::vector<std::vector<char>>& grid, const std::pair<int, int> curPosition, const std::pair<int, int> nextPosition);

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Error: please provide an input filename" << std::endl;
        return 1;
    }
    FileReader reader = FileReader(argv[1]);
    reader.extractContent();
    std::vector<std::vector<char>> grid = convertGrid(reader);

    int normalSquaresAmount = part1(grid);
    int rotatedSquaresAmount = part2(grid);

    std::cout << "PART 1: " << normalSquaresAmount << std::endl;
    std::cout << "PART 2: " << normalSquaresAmount + rotatedSquaresAmount << std::endl;

    return 0;
}

std::vector<std::vector<char>> convertGrid(const FileReader& reader) {
    std::vector<std::vector<char>> grid{};

    for (const std::string line : reader.getContent()) {
        std::vector<char> row{};
        
        for (const char ch : line) {
            row.push_back(ch);
        }
        grid.push_back(row);
    }
    return grid;
}

int part1(const std::vector<std::vector<char>>& grid) {
    int squareCount = 0;

    for (int rowIndex = 0; rowIndex < grid.size(); rowIndex++) {
        int cellIndex = findNextTreeOnRow(grid, rowIndex, -1);
        std::vector<int> nextCellIndices;
        while (cellIndex != -1 && (nextCellIndices = findNextTreesOnRow(grid, rowIndex, cellIndex)).size()) {

            for (const int nextCellIndex : nextCellIndices) {
                if (isSquare(grid, {rowIndex, cellIndex}, nextCellIndex - cellIndex)) {
                    squareCount++;
                }
            }
            cellIndex = nextCellIndices[0];
        }
    }

    return squareCount;
}

int part2(const std::vector<std::vector<char>>& grid) {
    int squareCount = 0;
    std::vector<std::pair<int, int>> treePositions = findAllTrees(grid);

    for (int rowIndex = 0; rowIndex < grid.size(); rowIndex++) {

        std::vector<std::pair<int, int>> filteredRowTrees = filterTreesByRow(treePositions, rowIndex);

        for (const int curCellIndex : findNextTreesOnRow(grid, rowIndex, -1)) {

            std::vector<std::pair<int, int>> filteredRowsAndCellsTree = filterTreesByCells(filteredRowTrees, curCellIndex);
            squareCount += computeRotatedSquares(grid, filteredRowsAndCellsTree, {rowIndex, curCellIndex});
        }
    }

    return squareCount;
}

int findNextTreeOnRow(const std::vector<std::vector<char>>& grid, const int rowIndex, const int curCellIndex) {
    for (int cellIndex = curCellIndex + 1; cellIndex < grid[rowIndex].size(); cellIndex++) {
        if (grid[rowIndex][cellIndex] == '#') {
            return cellIndex;
        }
    }
    return -1;
}

std::vector<int> findNextTreesOnRow(const std::vector<std::vector<char>>& grid, const int rowIndex, const int curCellIndex) {
    std::vector<int> indices{};
    for (int cellIndex = curCellIndex + 1; cellIndex < grid[rowIndex].size(); cellIndex++) {
        if (grid[rowIndex][cellIndex] == '#') {
            indices.push_back(cellIndex);
        }
    }
    return indices;
}


bool isSquare(const std::vector<std::vector<char>>& grid, const std::pair<int, int> position, const int distance) {
    int rowIndex = position.first;
    int cellIndex = position.second;

    if (rowIndex + distance >= grid.size() || grid[rowIndex + distance][cellIndex] != '#') {
        return false;
    }

    if (cellIndex + distance >= grid[rowIndex].size() || grid[rowIndex + distance][cellIndex + distance] != '#') {
        return false;
    }

    return true;
}

std::vector<std::pair<int, int>> findAllTrees(const std::vector<std::vector<char>>& grid) {
    std::vector<std::pair<int, int>> trees{};

    for (int rowIndex = 0; rowIndex < grid.size(); rowIndex++) {
        for (int cellIndex = 0; cellIndex < grid[rowIndex].size(); cellIndex++) {
            if (grid[rowIndex][cellIndex] == '#') {
                trees.push_back({rowIndex, cellIndex});
            }
        }
    }
    return trees;
}

std::vector<std::pair<int, int>> filterTreesByRow(const std::vector<std::pair<int, int>>& trees, const int rowIndexBoundary) {
    std::vector<std::pair<int, int>> filteredTrees{};

    for (const auto [curRow, curCell] : trees) {
        if (curRow > rowIndexBoundary) {
            filteredTrees.push_back({curRow, curCell});
        }
    }
    return filteredTrees;
}

std::vector<std::pair<int, int>> filterTreesByCells(const std::vector<std::pair<int, int>>& trees, const int cellIndexBoundary) {
    std::vector<std::pair<int, int>> filteredTrees{};

    for (const auto [curRow, curCell] : trees) {
        if (curCell > cellIndexBoundary) {
            filteredTrees.push_back({curRow, curCell});
        }
    }
    return filteredTrees;
}

int computeRotatedSquares(const std::vector<std::vector<char>>& grid, const std::vector<std::pair<int, int>>& trees, const std::pair<int, int> position) {
    int squareCount = 0;

    for (const std::pair<int, int> nextPosition : trees) {
        if (isRotatedSquare(grid, position, nextPosition)) {
            squareCount++;
        }
    }
    return squareCount;
}

bool isRotatedSquare(const std::vector<std::vector<char>>& grid, const std::pair<int, int> curPosition, const std::pair<int, int> nextPosition) {
    int xDistance = nextPosition.first - curPosition.first;
    int yDistance = nextPosition.second - curPosition.second;

    if (curPosition.second - xDistance < 0 || curPosition.first + yDistance >= grid.size()) {
        return false;
    }

    if (grid[curPosition.first + yDistance][curPosition.second - xDistance] != '#') {
        return false;
    }

    if (nextPosition.second - xDistance < 0 || nextPosition.first + yDistance >= grid.size()) {
        return false;
    }

    if (grid[nextPosition.first + yDistance][nextPosition.second - xDistance] != '#') {
        return false;
    }
    return true;
}

