#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "pugixml.hpp"
#include <assert.h>

int main(int argc, char *argv[]){
    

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

    pugi::xml_document doc;
    if (!doc.load_file(argv[2])) return -1;
    pugi::xml_node target = doc.child("unload").child("sc_cat_item");

    for(int i = 0; i < MAX_COLS; i++){
        std::string actual_test_data = target.child(data[0][i]).child_value();
        std::string expected_test_data = data[1][i];
        assert(actual_test_data == expected_test_data);
    }

    std::cout << "All test data matched!" << std::endl;

    return 0;
}