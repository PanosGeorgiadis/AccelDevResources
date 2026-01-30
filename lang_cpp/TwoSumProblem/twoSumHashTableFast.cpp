// Even better than twoSumHashTable, create the hash map on the fly in a single pass.
// Complexity Analysis: O(n) time complexity due to single pass through the list, O(n) space complexity for the hash table.

#include "TwoSum.h"
#include <unordered_map>

std::pair<int, int> twoSumHashTableFast(const std::vector<int>& numbers, int target)
{
    std::unordered_map<int, int> numbers_map;
    int size = numbers.size();

    for (int i = 0; i < size; i++)
    {
        int complement = target - numbers[i];
        if (numbers_map.count(complement)) {
            return { numbers_map[complement], i };
        }
        numbers_map[numbers[i]] = i;
    }
    return { -1, -1 }; // Return invalid indices if no solution is found
}