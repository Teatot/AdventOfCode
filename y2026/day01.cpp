#include <iostream>
#include "FileReader.hpp"

int main(int argc, char* argv[]) {

    FileReader fr = FileReader("inputs/test.txt");
    fr.extractContent();
    fr.printContent();

    return 0;
}