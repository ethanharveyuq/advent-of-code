#include <ostream>
#include <string>
#include <iostream>


int recursive(std::string& input, int i, int j, std::string curr_pattern) {
    int length = curr_pattern.length();
    // base case
    if (i == input.length()) {
        return length;;
    }
    char current_char = input[i];
    

    // if its a question mark or char matches, pattern doesnt need extension
    if ((current_char == '?') || (curr_pattern[(j+1)%length] == current_char)) {
        return recursive(input, i+1, (j+1)%length, curr_pattern);
    } else if (curr_pattern[(j+1)%length] != current_char) {
        // characters didnt match
        // check if we are at the end of curr pattern, can just append on
        if (j == length - 1) {
            curr_pattern+=current_char;
            return recursive(input, i+1, j+1, curr_pattern);
        } else if () {
            
        }
        
    }
    return 0; 
    
}


int main(int argc, char *argv[]) {
    std::string input;
    int result = 0;

    while (std::cin >> input) {
        int n = input.length();

        // find the first non ? char
        int i =0;
        for (; i < n; i++) {
            if (input[i] != '?') break;
        }
        // check for all ?
        if (i == n) {
            // result is just 1
            result += 1;
        } else {
            result = recursive(input, i+1, 0, input.substr(i, i+1));
        }
        
        
    }


    std::cout << result << std::endl;
    return 0;
}