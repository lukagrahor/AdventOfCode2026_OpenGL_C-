#include <iostream>
#include <vector>
#include <map>

void multiplyThreeMostCommonIds(std::vector<int> idList);

int main() {
	std::vector<int> idList;
	int input;
	while ((std::cin >> input) && input != -1)
		idList.push_back(input);
	multiplyThreeMostCommonIds(idList);
	return 0;
}

void multiplyThreeMostCommonIds(std::vector<int> idList)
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
		std::cout << "id: "  << i.first << " count: " << i.second << std::endl;
		countIds.insert({ i.second, i.first });
	}

	std::cout << "-------------------------------" << std::endl;

	for (auto i : countIds) {
		std::cout << "id: " << i.first << " count: " << i.second << std::endl;
	}

	auto it = countIds.begin();
	int result = it->second * std::next(it, 1)-> second * std::next(it, 2)->second;

	std::cout << "1: " << it->second << " 2: " << (it++->second) << " 3: " << (it++->second) << std::endl;
	std::cout << result << std::endl;
}