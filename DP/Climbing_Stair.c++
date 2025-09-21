#include<iostream>
#include<vector>
using namespace std;

// problem statement
// You are climbing a staircase. It takes n steps to reach the top.
// Each time you can either climb 1 or 2 steps. In how many distinct ways can you climb to the top

// Example 1:

// Input: n = 2
// Output: 2
// Explanation: There are two ways to climb to the top.
// 1. 1 step + 1 step
// 2. 2 steps

// Constraints:

// 1 <= n <= 45


// Recursive function with memoization to calculate number of ways
// to reach the nth step
int solve(int n, vector<int>& dp) {

    // Base cases:
    // If n is 0 or 1, there is only 1 way to reach that step
    if (n <= 1) return 1;

    // If we already calculated dp[n], return it to avoid recomputation
    if (dp[n] != -1) {
        return dp[n];
    }

    // Recursive case:
    // Number of ways to reach step n = ways to reach (n-1) + ways to reach (n-2)
    // This is because from step (n-1), you can take 1 step, or from (n-2), you can take 2 steps
    return dp[n] = solve(n - 1, dp) + solve(n - 2, dp);
}

// Wrapper function to initialize dp array and call recursive function
int ClimbingStairs(int n) {

    // dp[i] will store number of ways to reach step i
    // Size = n+1 because we want dp[0] to dp[n] inclusive
    vector<int> dp(n + 1, -1);

    // Call recursive function
    return solve(n, dp);
}

int main() {
    int n;

    cout << "Enter the value of n: ";
    cin >> n;

    // Calculate number of distinct ways to climb n steps
    int possible = ClimbingStairs(n);

    // Output the result
    cout << "Number of ways to climb " << n << " steps: " << possible << endl;

    return 0;
}