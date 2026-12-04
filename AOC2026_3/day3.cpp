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

	int squareCount = 0;
	std::tuple<int, int> currentTree;
	std::tuple<int, int> partnerTree;

	// now only 1 partner per tree is counted - make it so it counts all partners

	for (int i = 0; i < treeCoordinates.size(); i++) {
		currentTree = treeCoordinates[i];
		int row, col;
		std::tie(row, col) = currentTree;
		std::cout << "Current tree - Row: " << row << " Col: " << col << std::endl;

		int partnerIndex = -1;
		// run it only for the first time for each tree
		for (int j = i + 1; j < treeCoordinates.size(); j++) {
			int nextRow = std::get<0>(treeCoordinates[j]);

			// rows are in order, so no later tree can match
			if (nextRow != row) {
				break; 
			}

			partnerTree = treeCoordinates[j];
			partnerIndex = j;
			break;
		}

		if (partnerIndex == -1) continue;
		std::cout << "Partner tree - Row: " << std::get<0>(partnerTree) << " Col: " << std::get<1>(partnerTree) << std::endl;

		// uporabi razdaljo med partnerji, da dobiš vrstico kjer poišèeš naslednji dve toèki
		// to deluje ker išèemo kvadrat
		int partnerDistance = std::get<1>(partnerTree) - col;
		int desiredRow = row + partnerDistance;

		std::cout << "DesiredRow: " << desiredRow << std::endl;
		
		int count = 0;
		for (int j = (partnerIndex + 1); j < treeCoordinates.size(); j++) {
			int nextRow, nextCol;
			std::tie(nextRow, nextCol) = treeCoordinates[j];
			if (nextRow != desiredRow) continue;
			if (nextCol == col || nextCol == std::get<1>(partnerTree)) {
				count++;
				std::cout << "Found: " << count << " suitable trees" << std::endl;
				if (count == 2) {
					squareCount++;
					break;
				}
			}
		}
	}
	std::cout << "Square count: " << squareCount << std::endl;
}