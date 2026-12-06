#include "FileReader.hpp"
#include <iostream>
#include <unordered_set>
#include <queue>
#include <cmath>

void populateConnections(const std::vector<std::string>& instructions, std::unordered_map<int, std::vector<int>>& connections);
std::pair<int, std::vector<int>> parseMapping(const std::string& mapping);

void part1(const std::unordered_map<int, std::vector<int>>& connections);
void part2(const std::unordered_map<int, std::vector<int>>& connections);

void populateCorners(const std::unordered_map<int, std::vector<int>>& connections, std::vector<int>& corners);

void populateMidEdgePoint(const std::unordered_map<int, std::vector<int>>& connections, const std::vector<int>& corners, const int& steps, std::unordered_set<int>& midpoints);
std::vector<int> getNextEdgePoint(const std::unordered_map<int, std::vector<int>>& connections, const std::vector<int>& next, std::unordered_set<int>& seen);

int getCenter(const std::unordered_map<int, std::vector<int>>& connections, const std::unordered_set<int>& midpoints, const int& steps);
std::vector<int> getNextPoint(const std::unordered_map<int, std::vector<int>>& connections, const std::vector<int>& next, std::unordered_set<int>& seen);
void updateIntersection(const std::vector<int>& elementsToAdd, bool& isNew, std::unordered_set<int>& intersection);

/* Here is the intuition on developing a grid from node mappings.

We can create two equations from two corners that are ajacent to each other (i.e. same row).
Assume corner A is our top left corner and corner B is out to right corner. 

Given a point C, the distance from A can be expressed as: distFromAtoC = rowsTraveled + colsTraveled.
Since B is on the same plane as A, we can say: distFromAtoB = colsTraveled + colsFromCtoB
Solving for colsFromCtoB, we get distFromAtoB - colsTraveled and since distFromAtoB = the width of grid (i.e column), we can see that we get another equation:
    distFromBtoC = colsFromCtoB + rowsTraveled = Width - colsTraveled + rowsTraveled

This gives us two formulas with two unknowns. Solving for each variable we get the following coordinate matching:
    NOTE: (W = Width - 1 due to indexing which includes 0.)
    r = (distFromAtoC + distFromBtoC - W + 1) / 2
    c = (W - 1 + distFromAtoC - distFromBtoC) / 2

we can compute rowsTraveled and colsTraveled via BFS by finding the distance from that node to the next.
*/
std::pair<int, int> getAdjacentCornerPair(const std::unordered_map<int, std::vector<int>>& connections, const std::vector<int>& corners);
void populateDistanceMapFromNode(const std::unordered_map<int, std::vector<int>>& connections, const int& node, std::unordered_map<int, int>& distanceMap);
std::pair<int, int> getCoordPosition(const int& dimensionWidth, const int& distanceFromLeftCorner, const int& distanceFromRightCorner);
/* Required Some Help with GPT to Understanding the Re-mapping Schema.

We use Node A as our reference node.

Using the known grid positions and Cartesian coordinates of A, B, and C,
we calculate how much x and y change for each row step and column step.

The change in x from A to B is:
    xB - xA = rowStepX * (rowB - rowA) + colStepX * (colB - colA)

Here:
    rowStepX = change in x for one positive row step
    colStepX = change in x for one positive column step

We form the same equation from A to C: 
    xC - xA = rowStepX * (rowC - rowA) + colStepX * (colC - colA)

Since we have two unknowns, we use system of equations to solve for both unknowns.

We repeat this with y to find rowStepY
and colStepY.

Finally, starting at A's Cartesian coordinates, we apply these rates
to the selected node's row and column differences from A.
*/
std::pair<int, int> transformPosition(
    const std::pair<int, int>& selectNodePos,
    const std::pair<int, int>& nodeACoords,
    const std::pair<int, int>& nodeBCoords,
    const std::pair<int, int>& nodeCCoords,
    const std::pair<int, int>& nodeAPos,
    const std::pair<int, int>& nodeBPos,
    const std::pair<int, int>& nodeCPos
);


int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Error: File Not Provided" << std::endl;
        return 1;
    }
    FileReader reader = FileReader(argv[1]);
    reader.extractContent();

    std::unordered_map<int, std::vector<int>> connections{};
    populateConnections(reader.getContent(), connections);

    part1(connections);    
    part2(connections);
    return 0;
}

void part1(const std::unordered_map<int, std::vector<int>>& connections) {    
    const int dimension = (int) std::sqrt(connections.size());
    const int step = (int) (dimension / 2);

    std::vector<int> corners{};
    populateCorners(connections, corners);

    std::unordered_set<int> midpoints{};
    populateMidEdgePoint(connections, corners, step, midpoints);

    const int centerCell = getCenter(connections, midpoints, step);
    std::cout << "PART 1: " << centerCell << std::endl;
}

void part2(const std::unordered_map<int, std::vector<int>>& connections) {
    const int dimension = (int) std::sqrt(connections.size());
    const std::pair<int, int> nodeOneCoords = {47, 30};
    const std::pair<int, int> nodeTwoCoords = {29, 59};
    const std::pair<int, int> nodeThreeCoords = {56, 35};
    const int selectedNode = 2026;

    std::vector<int> corners{};
    populateCorners(connections, corners);

    auto [leftCornerNode, rightCornerNode] = getAdjacentCornerPair(connections, corners);

    std::unordered_map<int, int> leftCornerDistanceMap;
    std::unordered_map<int, int> rightCornerDistanceMap;
    populateDistanceMapFromNode(connections, leftCornerNode, leftCornerDistanceMap);
    populateDistanceMapFromNode(connections, rightCornerNode, rightCornerDistanceMap);

    std::pair<int, int> nodeOnePos = getCoordPosition(dimension, leftCornerDistanceMap[1], rightCornerDistanceMap[1]);
    std::pair<int, int> nodeTwoPos = getCoordPosition(dimension, leftCornerDistanceMap[2], rightCornerDistanceMap[2]);
    std::pair<int, int> nodeThreePos = getCoordPosition(dimension, leftCornerDistanceMap[3], rightCornerDistanceMap[3]);
    std::pair<int, int> selectNodePos = getCoordPosition(dimension, leftCornerDistanceMap[selectedNode], rightCornerDistanceMap[selectedNode]);

    auto [x, y] = transformPosition(selectNodePos, nodeOneCoords, nodeTwoCoords, nodeThreeCoords, nodeOnePos, nodeTwoPos, nodeThreePos);
    std::cout << "PART 2: " << x << "," << y << std::endl;
}

void populateConnections(const std::vector<std::string>& instructions, std::unordered_map<int, std::vector<int>>& connections) {
    for (const std::string& mapping : instructions) {
        auto [host, nodes] = parseMapping(mapping);

        if (connections.find(host) != connections.end()) {
            connections[host].insert(connections[host].end(), nodes.begin(), nodes.end());
        }
        else {
            connections[host] = nodes;
        }

        for (const int& node : nodes) {
            if (connections.find(node) != connections.end()) {
                connections[node].push_back(host);
            }
            else {
                connections[node] = {host};
            }
        }
    }
}

std::pair<int, std::vector<int>> parseMapping(const std::string& mapping) {
    int host;
    std::vector<int> nodes{};

    int ind = 0;
    std::string buffer{};
    while (mapping[ind] != '-') {
        buffer.push_back(mapping[ind++]);
    }
    host = std::stoi(buffer);
    buffer = "";
    ind++;
    for (; ind < mapping.size(); ind++) {
        if (mapping[ind] == ',') {
            nodes.push_back(std::stoi(buffer));
            buffer = "";
            continue;
        }
        buffer.push_back(mapping[ind]);
    }
    nodes.push_back(std::stoi(buffer));
    return {host, nodes};
}

void populateCorners(const std::unordered_map<int, std::vector<int>>& connections, std::vector<int>& corners) {
    for (const auto [host, nodes] : connections) {
        if (nodes.size() == 2) corners.push_back(host);
    }
}

void populateMidEdgePoint(const std::unordered_map<int, std::vector<int>>& connections, const std::vector<int>& corners, const int& steps, std::unordered_set<int>& midpoints) {
    for (const int& curCorner : corners) {
        std::unordered_set<int> seen{curCorner};
        std::vector<int> next{curCorner};

        for (int i = 0; i < steps; i++) {
            next = getNextEdgePoint(connections, next, seen);
        }
        midpoints.insert(next.begin(), next.end());
    }
}

std::vector<int> getNextEdgePoint(const std::unordered_map<int, std::vector<int>>& connections, const std::vector<int>& next, std::unordered_set<int>& seen) {
    std::vector<int> newNext{};
    for (const int& n : next) {
        for (const int &candidate : connections.at(n)) {
            if (connections.at(candidate).size() == 3 && seen.find(candidate) == seen.end() ) {
                newNext.push_back(candidate);
                seen.insert(candidate);
            }
        }
    }
    return newNext;
}


int getCenter(const std::unordered_map<int, std::vector<int>>& connections, const std::unordered_set<int>& midpoints, const int& steps) {
    bool newSet = true;
    std::unordered_set<int> intersections{};
    for (const int& curStart : midpoints) {
        std::unordered_set<int> seen{curStart};
        std::vector<int> next{curStart};

        for (int i = 0; i < steps; i++) {
            next = getNextPoint(connections, next, seen);
        }
        updateIntersection(next, newSet, intersections);
    }
    return *intersections.begin();
}

std::vector<int> getNextPoint(const std::unordered_map<int, std::vector<int>>& connections, const std::vector<int>& next, std::unordered_set<int>& seen) {
    std::vector<int> newNext{};
    for (const int& n : next) {
        for (const int& candidate : connections.at(n)) {
            if (connections.at(candidate).size() == 4 && seen.find(candidate) == seen.end()) {
                newNext.push_back(candidate);
                seen.insert(candidate);
            }
        }
    }
    return newNext;
}

void updateIntersection(const std::vector<int>& elementsToAdd, bool& isNew, std::unordered_set<int>& intersection) {
    std::unordered_set<int> newSet(elementsToAdd.begin(), elementsToAdd.end());
    if (isNew) {
        isNew = false;
        intersection = std::move(newSet);
        return;
    }

    for (auto itr = intersection.begin(); itr != intersection.end();) {
        if (newSet.find(*itr) == newSet.end()) {
            itr = intersection.erase(itr);
        }
        else {
            itr++;
        }
    }
}

std::pair<int, int> getAdjacentCornerPair(const std::unordered_map<int, std::vector<int>>& connections, const std::vector<int>& corners) {
    const int dimension = (int) std::sqrt(connections.size());
    const int leftMostCorner = corners.front();
    std::unordered_set<int> seen{leftMostCorner};
    int next = leftMostCorner;

    for (int i = 0; i < dimension - 1; i++) {
        for (const int& candidate : connections.at(next)) {
            if (connections.at(candidate).size() <= 3 && seen.find(candidate) == seen.end()) {
                next = candidate;
                seen.insert(candidate);
                break;
            }
        }
    }
    return {leftMostCorner, next};
}

void populateDistanceMapFromNode(const std::unordered_map<int, std::vector<int>>& connections, const int& node, std::unordered_map<int, int>& distanceMap) {
    std::unordered_set<int> seen{node};
    std::queue<std::pair<int, int>> next({{0, node}});

    while (next.size() > 0) {
        auto [curDistance, curNode] = next.front();
        next.pop();

        distanceMap[curNode] = curDistance;

        for (const int& candidate : connections.at(curNode)) {
            if (seen.find(candidate) == seen.end()) {
                next.push({curDistance + 1, candidate});
                seen.insert(candidate);
            }
        }
    }
}

std::pair<int, int> getCoordPosition(const int& dimensionWidth, const int& distanceFromLeftCorner, const int& distanceFromRightCorner) {
    int row = (distanceFromLeftCorner + distanceFromRightCorner - dimensionWidth + 1) / 2;
    int col = (distanceFromLeftCorner - distanceFromRightCorner + dimensionWidth - 1) / 2;
    return {row, col};
}

std::pair<int, int> transformPosition(
    const std::pair<int, int>& selectNodePos,
    const std::pair<int, int>& nodeACoords,
    const std::pair<int, int>& nodeBCoords,
    const std::pair<int, int>& nodeCCoords,
    const std::pair<int, int>& nodeAPos,
    const std::pair<int, int>& nodeBPos,
    const std::pair<int, int>& nodeCPos
) {
    int dRowSelNode = selectNodePos.first - nodeAPos.first;
    int dColSelNode = selectNodePos.second - nodeAPos.second;

    int dXB = nodeBCoords.first - nodeACoords.first;
    int dYB = nodeBCoords.second - nodeACoords.second;
    int dXC = nodeCCoords.first - nodeACoords.first;
    int dYC = nodeCCoords.second - nodeACoords.second;

    int dRowB = nodeBPos.first - nodeAPos.first;
    int dColB = nodeBPos.second - nodeAPos.second;
    int dRowC = nodeCPos.first - nodeAPos.first;
    int dColC = nodeCPos.second - nodeAPos.second;

    int det = dRowB * dColC - dRowC * dColB;

    int rowStepX = (dXB * dColC - dXC * dColB) / det;
    int colStepX = (dRowB * dXC - dRowC * dXB) / det;

    int rowStepY = (dYB * dColC - dYC * dColB) / det;
    int colStepY = (dRowB * dYC - dRowC * dYB) / det;

    int xPos = nodeACoords.first + (dRowSelNode * rowStepX) + (dColSelNode * colStepX);
    int yPos = nodeACoords.second + (dRowSelNode * rowStepY) + (dColSelNode * colStepY);
    return {xPos, yPos};
}
