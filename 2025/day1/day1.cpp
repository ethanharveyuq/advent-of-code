#include <string>
#include <iostream>


int main(int argc, char *argv[]) {
	
	int output = 0;
	int pointer = 50; // starts pointing at 50
	std::string movement;
	 
	// iterate over all inputs
	while (std::cin >> movement) {
		// get the direction of movement
		int direction = 1;
		if (movement[0] == 'L') {
			direction = -1;
		}
		
		// get length and apply it
		int length = std::stoi(movement.substr(1));
		
		// find number of times passes 0
		int difference;
		int needed = (direction > 0) ? 100 - pointer : pointer;
		needed = (needed == 0) ? 100 : needed;
		if (length - needed >= 0) {
			output++;
			difference = length - needed;
			output += difference / 100;
		}

		pointer = (pointer + direction * length) % 100;
		if (pointer < 0) {
			 pointer += 100;
		}
		
	}
	std::cout << output << std::endl;

	return 0;

}
