#include <cstring>
#include <ostream>
#include <string>
#include <iostream>



bool pattern_works(const std::string& input, const std::string pattern) {
    int p_len = pattern.length();
    std::string pattern_copy = pattern;
    for (int g = 0; g < input.length(); g++) {
        // get chars
        char i_char = input[g];
        char p_char = pattern_copy[g % p_len];
        
        // if either one is a '?' it works for this char
        if (i_char == '?') continue;
        if (p_char == '?') {
            // switch the char to match the input
            pattern_copy[g % p_len] = i_char;
            continue;
        }

        // else check if they're the same
        if (!(i_char == p_char)) return false;
    }
    return true;
}


int main() {
    std::string input;
    int result = 0;
    std::string big_input = "";

    while (std::cin >> input) {
        big_input += input;
    }

    // empty check
    int n = big_input.length();
    if (n == 0) {
        return 0;
    }
    std::string pattern = "";

    // find the first non ? char
    int i =0;
    for (; i < n; i++) {
        if (big_input[i] != '?') break;
    }
    // check for all ?
    if (i == n) {
        // result is just 1
        result += 1;
    } else {
        pattern += big_input[i];
        // iterate over all possible pattern lengths and try them
        while (pattern.length() < n-i) {
            // check if pattern works over the whole substring
            if (pattern_works(big_input.substr(i, n), pattern)) break;

            // else we need to add a char to the pattern, let it be '?' for now
            pattern += '?';
        }

        result += pattern.length();

        
    }


    std::cout << result << std::endl;
    return 0;
}