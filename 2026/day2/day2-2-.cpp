#include <map>
#include <ostream>
#include <string>
#include <iostream>

int mod(int a, int b) {          // requires b > 0
    int r = a % b;
    if (r < 0) r += b;
    return r;
}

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
    std::string available_chars = "roygbv";

    std::map<int, int> counts;

    // should go once
    while(std::cin >> input) {
        // count input chars
        for (int i = 0; i < input.length(); i++) {
            int c = colour_map[input[i]];

            if (counts.find(c) != counts.end()) {
                // exists, increment counter
                counts[c]++;
            } else {
                // first char
                counts[c] = 1;
            }
        }
        
        // loop over and take the biggest dist char greedily
        char curr = 0;
        int total_dist = 0;

        for (int i = 0; i < input.length(); i++) {
            // longest char away is itself, then the one before and so on
            int target = curr;
            
            while (true) {
                if (counts[mod(target, 6)] > 0) {
                    break;
                }
                target--;
            }
            target = mod(target, 6);
            // get dist to target
            int dist = target - curr;
            if (dist <= 0) dist += 6;
            total_dist += dist;
            
            // update current
            curr = target;

            //decrement amount of chars
            counts[curr]--;
        }

        std::cout << total_dist << std::endl;

    }

    return 0;
}