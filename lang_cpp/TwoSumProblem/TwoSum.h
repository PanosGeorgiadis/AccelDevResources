#pragma once

#include <utility>
#include <vector>

struct TwoSumInput
{
public:
	std::vector<int> numbers;
	int target;
};

TwoSumInput generateInput();


std::pair<int, int> twoSumBruteForce(const std::vector<int>& numbers, int target);
std::pair<int, int> twoSumHashTable(const std::vector<int>& numbers, int target);
std::pair<int, int> twoSumHashTableFast(const std::vector<int>& numbers, int target);
std::pair<int, int> twoSumCpp17(const std::vector<int>& numbers, int target);