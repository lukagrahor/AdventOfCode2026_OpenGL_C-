#include <iostream>
#include <vector>
#include <map>
#include <string>

void countSteps(std::vector<char> program);
std::vector<char> optimizeProgram(std::vector<char> program);

int main() {
	std::vector<char> program;
	char input;

	std::cout << "Enter letters (r, o, y, g, b, v), or q to stop" << std::endl;

	while ((std::cin >> input) && input != 'q')
		program.push_back(input);

	countSteps(program);
	program = optimizeProgram(program);
	countSteps(program);

	return 0;
}

// array of all waypoints --> loop through and search for the letter in the program
// if the loop reaches the end of the array, go back to the start
// count the steps on the way
void countSteps(std::vector<char> program) {
	std::string waypoints = { "roygbv" };
	int count = 0;

	int j = 0;
	for (int i = 0; i < program.size(); i++) {
		bool isOnStartingPosition = true;
		while (j < waypoints.size()) {
			// if there are two same waypoints in a row it must go one whole circle
			if (waypoints[j] == program[i] && !isOnStartingPosition) {
				break;
			}
			isOnStartingPosition = false;
			count++;
			j++;
			j = j == waypoints.size() ? j = 0 : j;
		}
	}

	std::cout << "count: " << count << std::endl;
}

std::vector<char> optimizeProgram(std::vector<char> program) {
	std::string waypoints = { "roygbv" };
	std::vector<char> optimizedProgram;
	int originalSize = program.size();

	int i = 0;
	while (optimizedProgram.size() < originalSize) {
		char waypoint = waypoints[i];
		int j = 0;
		while (!program.empty()) {
			if (waypoint == program[j]) {
				optimizedProgram.push_back(waypoint);
				program.erase(program.begin() + j);
				break;
			}
			j++;

			if (j >= program.size()) {
				i--;
				if (i < 0) i = waypoints.size() - 1; // go to the last waypoint if you were on the first one before
				break;
			}
		}

	}

	return optimizedProgram;
}