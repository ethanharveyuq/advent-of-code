
#include <ostream>
#include <string>
#include <iostream>
#include <vector>


int normal(int num, int instr) {
    return num * 10 + instr;
}

int atob(int num, int a, int b) {
    if (num == 0) return (a == 0 ? b : 0);
    int num_copy = num;
    std::vector<int> results;
    int result = 0;
    while (num_copy > 0) {
        int end_num = num_copy % 10;
        if (end_num == a) end_num = b;
        results.push_back(end_num);
        num_copy /= 10;
    }
    for (int i = results.size() - 1; i >=0; i--) {
        result *= 10;
        result += results[i];
    }

    return result;
}

int oct(int num) {
    if (num == 0) return 0;
    long long result = 0, place = 1;
    while (num > 0) {
        result += (num % 8) * place;
        place *= 10;
        num /= 8;
    }
    return (int)result;
}

int bksp(int num) {
    return num / 10;
}


std::vector<int> create_function(std::string input, int i, int j) {
    std::vector<int> func;
    if (j - i == 2) {
        char num = input[i+1];
        func = {0, num - '0'};
    } else if (input[i+1] == '*') {
        func = {1, input[j-1] - '0'};
    } else if (input[i+1] == '/') {
        func = {2, input[j-1]-'0'};
    } else if (input[i+1] == 'o') {
        func = {4};
    } else if (input[i+1] == 'b') {
        func = {5};
    } else if (input [i+2] == '-') {
        func = {3, input[i+1] - '0', input[j-1] - '0'};
    }

    return func;
}

int complete_function(std::vector<int> func, int input) {
    switch (func[0]) {
        case 0 :
            return normal(input, func[1]);
        case 1 :
            return input * func[1];
        case 2 :
            return input / func[1];
        case 3 :
            return atob(input, func[1], func[2]);
        case 4 :
            return oct(input);
        case 5 :
            return bksp(input);
    }
    return -1;
}

void recursive_check(const std::vector<std::vector<int>>& functions, int n, int val, std::vector<bool>& reachable) {
    for (int i = 0; i < n; i++) {
        int new_val = complete_function(functions[i], val);
        if (new_val > 9999) continue;
        if (reachable[new_val]) continue;
        reachable[new_val] = true;
        recursive_check(functions, n, new_val, reachable);
    }
}


int main() {
    std::string input;
    int n = 0;
    std::vector<std::vector<int>> functions;

    int ret_value = 0;

    while (std::cin >> input) {
        std::cout << input << std::endl;
        int l = input.length();
        int i = 0;
        int j = l - 1;
        functions.push_back(create_function(input, i, j));
        n++;
    }

    std::vector<bool> reachable(10000); // includes 0 
    recursive_check(functions, n, 0, reachable);

    for (int i =0; i < 10000; i++) {
        if (reachable[i]) ret_value += i;
    }


    std::cout << ret_value << '\n';
    return 0;
}