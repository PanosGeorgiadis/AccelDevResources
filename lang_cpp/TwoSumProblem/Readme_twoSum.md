## Problem Description:

Given an array of integers nums and an integer target, return indices of the two numbers such that they add up to target.

You may assume that each input would have exactly one solution, and you may not use the same element twice.

You can return the answer in any order.

**Constraints:**

* `2 <= nums.length <= 104`
* `-10^9 <= nums[i] <= 10^9`
* `-10^9 <= target <= 10^9`
* `Only one valid answer exists.`
 

**Follow-up:** Can you come up with an algorithm that is less than O(n2) time complexity?

## Project Descritpion

This projects offers 4 distinct solutions to the probelm stated above.
It also includes a generic benchmarking technique that calculates the average execution time of a function.
In this case, we compare the results of these 4 solutions.
The only problem that remains is to create an adequate test set for the problem at hand.
That would be, for instance, a large (10^6?) set of unique integers S and a target T such that there is only one pair of i,j such that S[i] + S[j] = T. To perform an honest benchmark, it should be guaranteed that no optimization is done between consecutive executions of the algorithm.
