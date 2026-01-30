// Brute-force approach: Check all pairs of numbers to find the two that add up to the target.
// Complexity Analysis: O(n^2) time complexity due to the nested loops, O(1) space complexity.

#include "TwoSum.h"

std::pair<int, int> twoSumBruteForce(const std::vector<int>& numbers, int target)
{
	int size = numbers.size();
	for (int i = 0; i < size - 1; ++i)
	{
		for (int j = i + 1; j < size; ++j)
		{
			if (numbers[i] + numbers[j] == target)
			{
				return { i, j };
			}
		}
	}
	return { -1, -1 }; // Return invalid indices if no solution is found
}
