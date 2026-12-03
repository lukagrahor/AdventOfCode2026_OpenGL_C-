#include <iostream>
#include <vector>
#include <map>

void multiplyIds(std::vector<int> idList);

int main() {
	std::vector<int> idList;
	int input;

	std::cout << "Enter -1 to stop the input" << std::endl;

	while ((std::cin >> input) && input != -1)
		idList.push_back(input);

	multiplyIds(idList);
	return 0;
}

void multiplyIds(std::vector<int> idList)
{
	std::map<int, int> idCounts;
	// count all of the ids
	for (auto i : idList) {
		idCounts[i]++;
	}

	// switch the keys and values - multimap allows for duplicate ids
	// std::greater<int> - sort descending
	std::multimap<int, int, std::greater<int>> countIds;
	for (auto i : idCounts) {
		countIds.insert({ i.second, i.first });
	}

	auto it = countIds.begin();
	int resultMostCommon = it->second * std::next(it, 1)-> second * std::next(it, 2)->second;

	it = --countIds.end();
	int resultLeastCommon = it->second * std::prev(it, 1)->second * std::prev(it, 2)->second;

	std::cout << "Most common: " << resultMostCommon << std::endl;
	std::cout << "Least common: " << resultLeastCommon << std::endl;
}