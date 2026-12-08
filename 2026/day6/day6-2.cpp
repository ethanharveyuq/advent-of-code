#include <cstdlib>
#include <map>
#include <ostream>
#include <string>
#include <iostream>
#include <utility>
#include <vector>
#include <set>

using Coord = std::pair<int,int>;
const int DX[4] = {1, -1, 0, 0};
const int DY[4] = {0, 0, 1, -1};

void display_adjacency_list(const std::map<int, std::vector<int>>& adjacency_list, int limit) {
    int i = 0;
    for (auto pair : adjacency_list) {
        if (i >= limit) break;
        std::cout << pair.first << ": ";
        for (auto other : pair.second) {
            std::cout << other << ", ";
        }
        std::cout << '\n';
        i++;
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
  


std::map<int,int> sssp_bfs(const std::map<int, std::vector<int>>& adjacency_list, int start) {
    std::map<int,int> output;
    int infinity = std::numeric_limits<int>::max();

    for (auto& node_list : adjacency_list) {
        int node = node_list.first;
        std::vector<int> neighbours = node_list.second;
        output[node] = infinity;
        for (int v : neighbours) output[v] = infinity;
    }
    output[start] = 0;

    std::queue<int> queue;
    queue.push(start);

    while (!queue.empty()) {
        int node = queue.front();
        queue.pop();

        auto node_it = adjacency_list.find(node);

        for (int neighbour : node_it->second) {
            int curr_dist = output[neighbour];
            // if curr_dist < infinity, has been added to queue before
            if (curr_dist == infinity) queue.push(neighbour);
            int new_dist = output[node] + 1;
            if (new_dist < curr_dist) {
                output[neighbour] = new_dist;
            }
        }
    }

    return output;
}


bool dfs(const std::map<int, std::vector<int>>& adjacency_list, std::map<int, Coord>& coord, std::set<Coord>& used) {

    // find an unplaced neighbour of a placed coord
    int u = -1;
    int best = -1;
    for (auto& entry : adjacency_list) {
        int node = entry.first;
        std::vector<int> neighbours = entry.second;
        if (coord.count(node)) continue; // already used

        int placed = 0;
        for (int nb : neighbours) {
            if (coord.count(nb)) {
                u = node;
                placed++;
            }
        }

        if (placed > best) { best = placed; u = node; }
    }
    if (u == -1) return true;


    std::set<Coord> candidates;
    bool first = true;
    
    for (int v : adjacency_list.at(u)) {
        if (!coord.count(v)) continue;
        Coord vc = coord.at(v);
        // needs to be a placed coord
        // find the ring of coords
        std::set<Coord> ring;
        for (int i = 0; i < 4; i++) {
            ring.insert({vc.first + DX[i], vc.second + DY[i]});
        }

        if (first) {
            candidates = ring;
            first = false;
        } else {
            // set intersect
            std::set<Coord> valid;
            for (Coord c : candidates) {
                if (ring.count(c)) {
                    valid.insert(c);
                }
            }
            candidates = valid;
        }
    }

    // remove if already used
    for (auto it = candidates.begin(); it != candidates.end(); ) {
        if (used.count(*it)) it = candidates.erase(it);
        else                 ++it;
    }

    // recurse on all the options
    for (Coord c : candidates) {
        coord[u] = c;
        used.insert(c);

        if (dfs(adjacency_list, coord, used)) return true;
        used.erase(c);
        coord.erase(u);
    }

    return false;

}

int main() {
    std::string input;
    std::pair<int, int> output;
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
    Coord one = {47, 30};
    Coord two = {29, 59};
    Coord three = {56, 35};
    int target_node = 2026;

    // adjacency list should be constructed
    std::map<int,int> distances_1 = sssp_bfs(adjacency_list, 1);
    std::map<int,int> distances_2 = sssp_bfs(adjacency_list, 2);
    std::map<int,int> distances_3 = sssp_bfs(adjacency_list, 3);

    // find a point which resolves
    int fourth;
    Coord fourth_coord;
    for (auto& point : adjacency_list) {
        int node = point.first;
        if (node <= 3) continue;

        std::vector<int> distances(3);
        distances[0] = distances_1[node];
        distances[1] = distances_2[node];
        distances[2] = distances_3[node];

        std::vector<Coord> possible_points;
        int x = one.first;
        int y = one.second;
        for (int i = 0; i < distances[0]; i++) {
            // quadrant 2
            possible_points.push_back({x - distances[0] + i, y + i});
            // quadrant 1
            possible_points.push_back({x+i, y + distances[0] - i});
            // quad 4
            possible_points.push_back({x + distances[0] - i, y - i});
            // quad 3
            possible_points.push_back({x - i, y - distances[0]});
        }

        // for each point, check if its distances match that from point 2 and 3
        std::vector<Coord> valid_points;
        for (Coord p : possible_points) {
            int dist_to_2 = abs(two.first - p.first) + abs(two.second - p.second);
            int dist_to_3 = abs(three.first - p.first) + abs(three.second - p.second);

            if (dist_to_2 == distances[1] && dist_to_3 == distances[2]) {
                valid_points.push_back(p);
            }
        }

        if (valid_points.size() == 1) {
            // found our point
            fourth = node;
            fourth_coord = valid_points[0];
            break;
        }
    }

    std::map<int,int> distances_4 = sssp_bfs(adjacency_list, fourth);

    // dist for each edge is 1, can find 3 distances for target node
    int dist_from_1 = distances_1[target_node];
    int dist_from_2 = distances_2[target_node];
    int dist_from_3 = distances_3[target_node];
    int dist_from_4 = distances_4[target_node];

    // find all points which have a dist of dist_from_1 from point 1
    std::vector<std::pair<int, int>> possible_points;
    int x = one.first;
    int y = one.second;
    for (int i = 0; i < dist_from_1; i++) {
        // quadrant 2
        possible_points.push_back({x - dist_from_1 + i, y + i});
        // quadrant 1
        possible_points.push_back({x+i, y + dist_from_1 - i});
        // quad 4
        possible_points.push_back({x + dist_from_1 - i, y - i});
        // quad 3
        possible_points.push_back({x - i, y - dist_from_1});
    }

    // for each point, check if its distances match that from point 2 and 3
    for (std::pair<int, int> point : possible_points) {
        int dist_to_2 = abs(two.first - point.first) + abs(two.second - point.second);
        int dist_to_3 = abs(three.first - point.first) + abs(three.second - point.second);
        int dist_to_4 = abs(fourth_coord.first - point.first) + abs(fourth_coord.second - point.second);

        if (dist_to_2 == dist_from_2 && dist_to_3 == dist_from_3 && dist_to_4 == dist_from_4) {
            output = point;
            break;
        }
    }
    

    std::cout << output.first << "," << output.second << '\n';
    return 0;

    return 0;
}