#include <map>
#include <ostream>
#include <string>
#include <iostream>
#include <vector>

void display_adjacency_list(const std::map<int, std::vector<int>>& adjacency_list) {
    for (auto pair : adjacency_list) {
        std::cout << pair.first << ": ";
        for (auto other : pair.second) {
            std::cout << other << ", ";
        }
        std::cout << '\n';
    }
}

// add the subject and others to the adjacency list with no duplicates
void add_to_list(std::map<int, std::vector<int>>& adjacency_list, int subject, std::vector<int> others) {
    // check if subject is already inside
    if (adjacency_list.find(subject) != adjacency_list.end()) {
        // if already in, ensure no duplicates
        std::vector<int>& s_list = adjacency_list[subject];
        for (int i = 0; i < others.size(); i++) {
            // check if its already in s_list
            int node = others[i];
            bool inside = false;
            for (int j = 0; j < s_list.size(); j++) {
                if (s_list[j] == node) {
                    inside = true;
                    break;
                }
            }


            if (inside) continue;

            adjacency_list[subject].push_back(node);
        }
    } else {
        // doesnt exist, can add all to new 
        adjacency_list[subject] = std::vector<int>();
        for (int node : others) {
            adjacency_list[subject].push_back(node);
        }
    }

    // add subject to others list 
    for (int node : others) {

        // check if the subject is inside the others list
        if (adjacency_list.find(node) != adjacency_list.end()) {
           // exists, check for duplicates
           std::vector<int> o_list = adjacency_list[node];
           bool inside_o = false;
           for (int k = 0; k < o_list.size(); k++) {
               if (o_list[k] == subject) {
                   inside_o = true;
                   break;
               }
           }
           if (!inside_o) adjacency_list[node].push_back(subject);
       } else {
           adjacency_list[node] = std::vector<int>{subject};
       }
    }
}


void remove_node(std::map<int, std::vector<int>>& adjacency_list, int node) {
    // remove the nodes list
    auto node_it = adjacency_list.find(node);
    if (node_it != adjacency_list.end()) {
        adjacency_list.erase(node_it);
    }

    // remove the list from the other nodes
    for (auto& node_list : adjacency_list) {
        std::vector<int>& list = node_list.second;
        int i = 0;
        bool is_in = false;
        for (; i < list.size(); i++) {
            if (list[i] == node) {
                is_in = true;
                break;
            }
        }
        // i is the index of the node we want to remove
        if (is_in) list.erase(list.begin() + i);
    }
}


int find_centre_of_line(std::map<int, std::vector<int>>& adjacency_list) {
    if (adjacency_list.empty()) return -1;

    std::vector<int> two_degrees;
    std::vector<int> other_degrees;
    std::vector<int> to_remove;

    for (auto& node_list : adjacency_list) {
        int node = node_list.first;
        int degree = node_list.second.size();
        if (degree == 2) {
            two_degrees.push_back(node);
        } else if (degree == 0) {
            // erase it
            to_remove.push_back(node); 
            
        } else {
            other_degrees.push_back(node);
        }
    }

    for (int n : to_remove) remove_node(adjacency_list, n);


    if (two_degrees.size() == 1) {
        return two_degrees[0];
    }
    if (other_degrees.empty()) return -1; 

    // else remove all the other ones from the map and recursively call
    for (int node : other_degrees) {
        remove_node(adjacency_list, node);
    }

    return find_centre_of_line(adjacency_list);

    return 0;
}


int recursively_find_centre(std::map<int, std::vector<int>>& adjacency_list) {
    if (adjacency_list.empty()) return -1;
    std::vector<int> four_degrees;
    std::vector<int> other_degrees;
    std::vector<int> to_remove;
    
    int is_four_degree = false;
    // find all the degrees and populate the vectors
    for (auto& node_list : adjacency_list) {
        int node = node_list.first;
        int degree = node_list.second.size();
        if (degree == 4) {
            four_degrees.push_back(node);
            is_four_degree = true;
        } else if (degree == 0) {
            // erase it
            to_remove.push_back(node); 
        } else {
            other_degrees.push_back(node);
        }
    }

    for (int n : to_remove) remove_node(adjacency_list, n);

    // there exists at least one four degree
    if (is_four_degree) {
        // base case, only one four degree, hence it is the centre
        if (four_degrees.size() == 1) {
            return four_degrees[0];
        }
        if (other_degrees.empty()) return -1; 
        // else remove all the other ones from the map and recursively call
        for (int node : other_degrees) {
            remove_node(adjacency_list, node);
        }


        return recursively_find_centre(adjacency_list);
    } else {
        // no longer a rectangle or square, is a line
        return find_centre_of_line(adjacency_list);
    }
    

    return 0;
}


int main() {
    std::string input;
    int output;
    std::map<int, std::vector<int>> adjacency_list;

    // construct adjacency list
    while (std::cin >> input) {
        int i = 0;
        while (i < input.size() && input[i] != '-') {
            i++;
        }
        int subject = std::stoi(input.substr(0,i));
        std::vector<int> others;

        // get integer values for others
        int j = i;
        while (i < input.length() && j < input.length()) {
            char ic = input[i];
            char jc = input[j];

            // get i to the first integer
            while ((ic - '0' < 0 || ic - '0' > 9) && i < input.length()) {
                ic = input[++i];
            }

            // get j to the comma or \n char
            while ((jc != ',' && jc != '\n') && j < input.length()) {
                jc = input[++j];
            }

            // i should now be at first int, and j at the comma
            int other = std::stoi(input.substr(i, j));
            others.push_back(other);

            // i is now j, j increments (either int or out of range)
            i = j;
            j++;
        }

        add_to_list(adjacency_list, subject, others);
        
    }

    // adjacency list should be constructed
    output = recursively_find_centre(adjacency_list);
    


    std::cout << output << '\n';
    return 0;
}