#include <map>
#include <ostream>
#include <string>
#include <iostream>

int main(int argc, char *argv[]) {
    std::string input;
    std::map<char, int> colour_map = {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5}
    };

    // should go once
    while(std::cin >> input) {
        char curr = 'r';
        int total_dist = 0;

        for (int i = 0; i < input.length(); i++) {
            char ci = input[i];
            int dist = colour_map[ci] - colour_map[curr];

            if (dist <= 0) dist += 6; // distance is 
            total_dist += dist;
            curr = ci;    
        }

        std::cout << total_dist << std::endl;
    }

    return 0;
}