#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

using Coord = std::pair<int,int>;
struct Instruction {
    int type;
    std::string subject;
    std::vector<std::string> refs;
    int x = 0, y = 0;
};


Coord parse_coord(const std::string scoord) {
    Coord coord;
    std::stringstream ss(scoord);
    std::vector<int> coord_container;
    std::string item;

    while(std::getline(ss, item, ',')) {
        coord_container.push_back(std::stoi(item));
    }

    // should be two items
    coord.first = coord_container[0];
    coord.second = coord_container[1];

    return coord;
}

std::vector<std::string> parse_refs(const std::string line) {
    std::vector<std::string> refs;
    std::stringstream ss(line);
    std::vector<std::string> words;

    std::string word;

    while(ss >> word) {
        words.push_back(word);
    }

    // should be three, we want first and last
    refs.push_back(words[0]);
    refs.push_back(words[2]);

    return refs;
}

void parse_diff(const std::string line, Instruction& inst) {
    std::vector<std::string> refs;
    std::stringstream ss(line);
    std::vector<std::string> words;

    std::string word;

    while(ss >> word) {
        words.push_back(word);
    }
    std::string coords = words[0];
    inst.refs = {words[2]};
    int x;
    int y;
    int i = 0;

    while (i < coords.size() && coords[i] != ',') {
        i++;
    }
    // i should be the comma
    if (coords[0] == '-') x = -std::stoi(coords.substr(1, i));
    else x = std::stoi(coords.substr(1, i));
    if (coords[i+1] == '-') y = -std::stoi(coords.substr(i+2, coords.length()));
    else y = std::stoi(coords.substr(i+2, coords.length()));

    inst.x = x;
    inst.y = y;
}


Instruction parse_instruction(const std::string line) {
    Instruction inst;

    int i = 0;
    int j = 0;
    while (isupper(line[j])) {
        j++;
    }
    // j is at the space, we have the subject
    inst.subject = line.substr(i, j);

    // skip the " is "
    j+=4;
    i = j;
    Coord coord;
    switch (line[j]) {
        case 'a':
            // instruction type 0 "is at"
            inst.type = 0;
            j = line.size();
            i += 3; // get to the first digit
            coord = parse_coord(line.substr(i, j));
            inst.x = coord.first;
            inst.y = coord.second;
            break;
        case 'b':
            // instruction type 2 "is between"
            inst.type = 2;
            j = line.size();
            i += 8; // skips between
            inst.refs = parse_refs(line.substr(i, j));
            break;
        default:
            // instruction type 1 "+x,+y from xxx"
            inst.type = 1;
            j = line.size();
            parse_diff(line.substr(i, j), inst);
            break;
    }

    return inst;
}


void complete_instruction(Instruction inst, std::map<std::string, Coord>& locations) {
    int type = inst.type;
    std::string subject = inst.subject;
    Coord ref_coord;
    Coord ref_coord_2;
    std::string ref;
    std::string ref2;
    Coord between;

    switch (type) {
        case 0:
            // write coordinates
            locations[subject] = {inst.x, inst.y};
            break;
        case 1:
            // check if ref coords are known
            ref = inst.refs[0];
            if (locations.count(ref)) {
                // perform shift
                ref_coord = locations[ref];
                locations[subject] = {ref_coord.first + inst.x, ref_coord.second + inst.y};
            }
            break;
        case 2:
            ref = inst.refs[0];
            ref2 = inst.refs[1];
            // check if the locations are known
            if(locations.count(ref) && locations.count(ref2)) {
                ref_coord = locations[ref];
                ref_coord_2 = locations[ref2];
                between = {(ref_coord.first + ref_coord_2.first)/2, (ref_coord.second + ref_coord_2.second)/2};
                locations[subject] = between;      
            }
            break;
    }
}


int main() {
    std::string input;
    Coord output;
    std::map<std::string, Coord> locations;
    std::vector<Instruction> instructions;

    // construct adjacency list
    while (std::getline(std::cin, input)) {
        instructions.push_back(parse_instruction(input));
    }

    for (Instruction inst : instructions) {
        std::cout << inst.subject << ", "
        << inst.type << ", ";
        for (std::string s : inst.refs) std::cout << s << ", ";
        std::cout << inst.x << ", " << inst.y << '\n';
    }


    // main loop
    for (int i = 0; i < instructions.size(); i++) {
        for (int j = 0; j < instructions.size(); j++) {
            complete_instruction(instructions[j], locations);

            if (locations.count("SHOVEL")) {
                Coord shovel_coords = locations["SHOVEL"];
                std::cout << shovel_coords.first << ',' << shovel_coords.second << '\n';
                return 0;
            }
        }
    }

    return 0;
}