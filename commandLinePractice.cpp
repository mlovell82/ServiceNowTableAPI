#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "pugixml.hpp"

int main(int argc, char *argv[]){
    pugi::xml_document doc;
    //std::ifstream file("ExpectedOutcomes.csv");
    std::ifstream file(argv[1]);

// Maximum number of rows for the 2D array
const int MAX_ROWS = 100;
// Maximum number of columns for the 2D array
const int MAX_COLS = 100;

    if (!file.is_open()) {
        std::cerr << "Error opening file!" << std::endl;
        return 1;
    }

    // Define a 2D array to store the CSV data
    std::string data[MAX_ROWS][MAX_COLS];
    std::string line;
    int row = 0;
    // Store the CSV data from the CSV file to the 2D array
    while (std::getline(file, line) && row < MAX_ROWS) {
        std::stringstream ss(line);
        std::string cell;
        int col = 0;
        while (std::getline(ss, cell, ',') && col < MAX_COLS) {
            data[row][col] = cell;
            col++;
        }
        row++;
    }
    // close the file after read opeartion is complete
    file.close();

    // Print the data stored in the 2D array
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < MAX_COLS && !data[i][j].empty();
             j++) {
            std::cout << data[i][j] << " ";
        }
        std::cout << std::endl;
    }
    return 0;
}