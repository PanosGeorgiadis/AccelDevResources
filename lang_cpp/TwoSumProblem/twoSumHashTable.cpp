// Since we are searchinc for x[i] + y[j] == target, when inspecting x[i]
// the other value should be y such that y = target - x[i]
// We can achieve that easier by using a hash table
// Complexity Analysis: O(n) time complexity due to single pass through the list, O(n) space complexity for the hash table.
// NOTE: benchmark shows that this approach is slower than the two-pointer approach for this problem due to hash table overhead.

#include "TwoSum.h"
#include <unordered_map>

std::pair<int, int> twoSumHashTable(const std::vector<int>& numbers, int target)
{
	std::unordered_map<int, int> numbers_map;
	int size = numbers.size();

	// build the hash table
	for (int i = 0; i < size; i++)
	{
		numbers_map[numbers[i]] = i;
	}

	// find the complement
	for (int i = 0; i < size; i++)
	{
		int complement = target - numbers[i];
		if (numbers_map.count(complement) && numbers_map[complement] != i)
			return { i, numbers_map[complement] };
	}

	return { -1, -1 }; // Return invalid indices if no solution is found
}