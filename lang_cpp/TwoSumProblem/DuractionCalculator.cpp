// let's say we want to calculate the duration of execution of a function FUNC
// Include the function declaration and add the function definition source code in this project
// (assuming a single-file function for simplicity)
#include "TwoSum.h"

#include <iostream>
#include <chrono>
#include <functional>
#include <utility>


template<typename F, typename... Args>
double calculateDuration(F&& func, Args&&... args)
{
	auto start = std::chrono::high_resolution_clock::now();

	// Call the function and explicitly ignore its return value
	static_cast<void>(std::invoke(std::forward<F>(func), std::forward<Args>(args)...));

	auto end = std::chrono::high_resolution_clock::now();
	std::chrono::duration<double, std::milli> duration = end - start;

	return duration.count(); // Return duration in milliseconds
}

// execute the function N times
template<typename F>
double executeNTimes(int N, F&& func)
{
	auto totalDuration = 0.0;
	
	for (int i = 0; i < N; ++i)
	{
		// generate input for the function FUNC
		auto input = generateInput();
		totalDuration += calculateDuration(twoSumBruteForce, input.numbers, input.target);
	}
	
	return totalDuration / N; // Return average duration
}

int main()
{
	const int N = 10000; // Number of executions
	std::unordered_map<std::string,std::function<std::pair<int, int>(const std::vector<int>&, int)>>
		functionsToTest =
	{
		{"twoSumBruteForce", twoSumBruteForce},
		{"twoSumHashTable", twoSumHashTable},
		{"twoSumHashTableFast", twoSumHashTableFast},
		{"twoSumCpp17", twoSumCpp17}
	};
	for (const auto& [name, func] : functionsToTest)
	{
		auto averageDuration = executeNTimes(N, func);

		std::cout << std::format("{:20} - Avg Duration over {:6} executions:\t {} ms\n", name, N, averageDuration);
	}
	return 0;
}