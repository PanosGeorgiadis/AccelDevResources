// here we will use C++17 features to implement the two-sum problem

#include "TwoSum.h"
#include <unordered_map>

std::pair<int, int> twoSumCpp17(const std::vector<int>& numbers, int target)
{
	std::unordered_map<int, int> numbers_map;
	for (int i = 0; i < static_cast<int>(numbers.size()); ++i) {
		int complement = target - numbers[i];
		if (auto it = numbers_map.find(complement); it != numbers_map.end()) {
			return { it->second, i };
		}
		numbers_map[numbers[i]] = i;
	}
	return { -1, -1 }; // Return invalid indices if no solution is found
}