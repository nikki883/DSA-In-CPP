#include<iostream>
#include<vector>
#include<unordered_map>
#include<cstring>                  // for memset()
using namespace std;

// ------------------------- Problem Statement -------------------------
//
// A frog is crossing a river. The river is divided into some number of 
// units, and at each unit, there may or may not exist a stone. The frog 
// can jump on a stone, but it must not jump into the water.
//
// The frog starts at the first stone (position 0). The first jump must 
// be 1 unit. If the frog's last jump was k units, the next jump can be 
// either k - 1, k, or k + 1 units (but > 0). The frog can only jump forward.
//
// Given a sorted list of stone positions, determine if the frog can 
// reach the last stone.
//
// Example:
// Input:  [0,1,3,5,6,8,12,17]
// Output: true
// Explanation: 0 →1 →3 →5 →8 →12 →17
//
// ---------------------------------------------------------------------

// Constraints:

// 2 <= stones.length <= 2000
// 0 <= stones[i] <= 231 - 1
// stones[0] == 0
// stones is sorted in a strictly increasing order.


// Global variables
int n;                                // number of stones
unordered_map<int , int> mp;          // maps stone position -> index
int dp[2001][2001];                   // memoization table


// Recursive function to check if frog can reach the last stone
int solve(vector<int>& stones , int curr_stone_idx , int prevJump) {

    // Base case: if frog is at last stone, return true
    if(curr_stone_idx == n-1) return true;

    // If already computed, return stored result
    if(dp[curr_stone_idx][prevJump] != -1) {
        return dp[curr_stone_idx][prevJump];
    }

    bool result = false;

    // Try jumps of size prevJump-1, prevJump, prevJump+1
    for(int nextJump = prevJump - 1; nextJump <= prevJump + 1; nextJump++) {

        // Jump must be positive
        if(nextJump > 0) {
            int next_stone = stones[curr_stone_idx] + nextJump;

            // Check if a stone exists at this position
            if(mp.find(next_stone) != mp.end()) {

                // Recurse from that stone
                result = result || solve(stones, mp[next_stone], nextJump);
            }
        }
    }

    // Store result in dp table and return
    return dp[curr_stone_idx][prevJump] = result;
}


// Main function to check if frog can cross
bool canCross(vector<int>& stones) {

    // First jump must be exactly 1
    if(stones[1] != 1) return false;

    n = stones.size();

    // Build map: stone position -> index
    for(int i = 0; i < n; i++) {
        mp[stones[i]] = i;
    }

    // Initialize dp table with -1 (meaning "not computed")
    memset(dp, -1, sizeof(dp));

    // Start recursion from first stone with jump = 0
    return solve(stones, 0, 0);
}


// Driver code
int main() {

    int n;
    cout << "Enter the size of array: ";
    cin >> n;

    vector<int> stones(n);

    cout << "Insert values in array: ";
    for(int i = 0; i < n; i++) {
        cin >> stones[i];
    }

    // Call canCross and print result
    if(canCross(stones)) {
        cout << "Frog can cross the river";
    } else {
        cout << "Frog can't cross the river";
    }

    return 0;
}