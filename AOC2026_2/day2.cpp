#include <iostream>
#include <vector>
#include <map>

// array all of the options --> loop through and search for the letter in the program
// if the loop reaches the end of the array, go back to the start
// count the steps on the way

void countSteps(std::vector<char> program);

int main() {
	std::vector<char> program;
	int input;

	std::cout << "Enter -1 to stop the input" << std::endl;

	while ((std::cin >> input) && input != -1)
		program.push_back(input);

	for (int i = 0; i < sizeof(program); i++) {
		std::cout << program[i] << std::endl;
	}

	//countSteps(program);

	return 0;
}

void countSteps(std::vector<char> program) {
	char waypoints[] = { "roygbv" };
	int count = 0;

	int j = 0;
	for (int i = 0; i < sizeof(program); i++) {
		while (j < sizeof(waypoints)) {

			if (waypoints[j] == program[i]) {
				break;
			}
			count++;
			j++;
			if (j == sizeof(waypoints)) {
				j = 0;
			}
		}
	}

	std::cout << "count: " << count << std::endl;
}