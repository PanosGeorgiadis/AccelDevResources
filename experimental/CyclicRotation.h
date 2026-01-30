//
// CyclicRotation
//
// An array A consisting of N integers is given.
// Rotation of the array means that each element is shifted right by one index, and the last element of the array is moved to the first place.
// For example, the rotation of array A = [3, 8, 9, 7, 6] is[6, 3, 8, 9, 7](elements are shifted right by one index and 6 is moved to the first place).
//
// The goal is to rotate array A K times; that is, each element of A will be shifted to the right K times.
//
// Write a function :
//
//		vector<int> solution(vector<int> &A, int K);
//
// that, given an array A consisting of N integersand an integer K, returns the array A rotated K times.

// For example, given
//		A = [3, 8, 9, 7, 6]
//		K = 3
// 
// the function should return[9, 7, 6, 3, 8].Three rotations were made :
//		[3, 8, 9, 7, 6] ->[6, 3, 8, 9, 7]
//		[6, 3, 8, 9, 7] ->[7, 6, 3, 8, 9]
//		[7, 6, 3, 8, 9] ->[9, 7, 6, 3, 8]

#include <iostream>
#include <vector>
#include <algorithm>

std::vector<int> solution(std::vector<int>& A, int K)
{
    int N = static_cast<int>(A.size());
    if (N == 0) return A;

    K %= N;
    if (K == 0) return A;

    // rotating right by K is equivalent to rotating left by N - K
    std::rotate(A.begin(), A.begin() + (N - K), A.end());
    return A;
}

// demonstration
int main()
{
    std::vector<int> A = { 3, 8, 9, 7, 6 };
    int K = 3;
    std::vector<int> result = solution(A, K);
    // result should be {9, 7, 6, 3, 8}
	std::cout << "Rotated array: " << "{ ";
    for (auto d : result)
    {
        std::cout << d << " ";
    }
    std::cout << "}\n";
    return 0;

}