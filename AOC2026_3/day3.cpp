#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <tuple>

void findSquares(std::vector<std::tuple<int, int>> treeCoordinates);

int main() {
	std::vector<std::tuple<int, int>> treeCoordinates;
	char input;

	std::cout << "Enter a map that consists of rows of trees - # and ground - ., or q to stop" << std::endl;

	int row = 0;
	int col = 0;
	while (std::cin.get(input) && input != 'q') {
		if (input == '\n') {
			row++;
			col = 0;
			continue;
		}

		if (input == '#') {
			std::tuple<int, int> coordinate(row, col);
			treeCoordinates.push_back(coordinate);

		}
		col++;
	}

	for (auto i : treeCoordinates) {
		std::tie(row, col) = i;
		std::cout << "Row: " << row << " Col: " << col << std::endl;
	}

	findSquares(treeCoordinates);

	return 0;
}

void findSquares(std::vector<std::tuple<int, int>> treeCoordinates) {
	// identifiying a square - 2 values that match the row number (0, 3), (0, 5)
	// and 2 numbers that match a row number but also the col numbers of the other two (2, 3), (2, 5)
	// idea 1 - vector
	// izlušèi koordinate vseh dreves v 1 vector
	// vzami koordinate enega drevesa, poišèi èe je kakšen v isti vrstici,
	// èe da vzami to koordinato in skupaj išèi za 3 in 4 koordianto, ki se nahajata v isti vrstici


}