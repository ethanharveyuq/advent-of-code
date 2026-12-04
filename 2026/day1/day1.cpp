#include <ostream>
#include <queue>
#include <string>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>



int main(int argc, char *argv[]) {
    std::string input;
    std::unordered_map<int, int> map;
    std::priority_queue<std::pair<int, int>> max_heap;

    // count occurrences
    while (std::cin >> input) {
        int id = std::stoi(input);

        if (map.find(id) != map.end()) {
            // exists inside
            map[id]++;
        } else {
            // doesnt exist yet
            map.insert({id, 1});
        }
    }

    for (auto kv = map.begin(); kv != map.end(); ++kv) {
        int id = kv->first;
        int count = kv->second;
        max_heap.push({-count, id});
    }

    int first = max_heap.top().second;
    max_heap.pop();
    int second = max_heap.top().second;
    max_heap.pop();
    int third = max_heap.top().second;
    std::cout << first * second * third << std::endl;
    std::cout << first << " " << second << " " << third << std::endl;

    return 0;
}