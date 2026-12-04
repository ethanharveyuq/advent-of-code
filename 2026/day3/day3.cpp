#include <string>
#include <iostream>
#include <vector>

/**
* assumes i, j contains corner, checks other corners
* 
*
*
*/
int check_square(const std::vector<std::vector<bool>>& forest_map, int i, int j, int l, int n) {
    int sq_count = 0;

    for (int s = 0; s < l; s++) {
        // first corner (down s, across remainder)
        if (i+l > forest_map.size() || j+l-s > n) {
            continue; // out of bounds
        }
        bool firstc = forest_map[i+s][j+l-s];
        // second corner 
        bool secondc = forest_map[i+l][j+l-s-s];
        // third corner
        bool thirdc = forest_map[i+l-s][j-s];
        if (firstc && secondc && thirdc) sq_count++;
    }

    return sq_count;
}


int main(int argc, char *argv[]) {
    std::string input;
    std::vector<std::vector<bool>> forest_map;
    
    int I = 0; // num of rows
    // construct the square
    int n;
    while(std::cin >> input) {
        n = input.size();
        forest_map.push_back(std::vector<bool>(input.length()));

        for(int j = 0; j < input.length(); j++) {
            forest_map[I][j] = (input[j] == '#');
        }
        I++;
    }

    int num_squares = 0;
    // iterate over square sizes
    for (int l = 1; l < n; l++) {
        // for each square size iterate over array until find a tree
        for (int i = 0; i < I-l; i++) {
            for (int j = 0; j < n-1; j++) {
                // check four corners
                if (forest_map[i][j]) {
                    num_squares += check_square(forest_map, i, j, l, n);
                }
            }
        }
    }
    std::cout << num_squares << std::endl;

    return 0;
}