#include<iostream>
using namespace std;

//----------------------------------------------//----------------------------------------------//
// 55. Jump Game
// MEMOIZATION
bool canJumpHelper(vector<int> &nums, int n, int index, vector<int> &dp)
{
    if (index >= n - 1)
    {
        return dp[index] = true;
    }
    if (nums[index] == 0)
    {
        return dp[index] = 0;
    }
    if (dp[index] != -1)
    {
        return dp[index];
    }
    for (int i = 1; i <= nums[index]; i++)
    {
        bool answer = canJumpHelper(nums, n, index + i, dp);
        if (answer == true)
            return dp[index] = true;
    }
    return dp[index] = false;
}

bool canJump(vector<int>& nums) {
    int n = nums.size();
    vector<int> dp(n, -1);
    if (n == 0)
        return 1;
    return canJumpHelper(nums, n, 0, dp);
}

//----------------------------------------------//
// TABULATION
bool canJumpTabulation(vector<int>& nums) {
    int n = nums.size();
    vector<int> dp(n, 0);
    dp[n - 1] = 1;
    for (int index = n - 2; index >= 0; index--)
    {
        bool result = false;
        for (int i = 1; i <= nums[index]; i++)
        {
            if (index + i < n && dp[index + i] == true)
            {
                result = dp[index + i];
                break;
            }
        }
        dp[index] = result;
    }
    return dp[0];
}

//----------------------------------------------//
// Greedy – Farthest Reachable Index Approach
bool canJumpOptimize(vector<int>& nums) {
    // Store the total number of elements in the array.
    int arraySize = nums.size();
    // If the array is empty, we consider the destination reachable.
    if(arraySize == 0){
        return true;
    }
    // Store the maximum index we can reach initially.
    // From index 0, we can jump up to nums[0] positions.
    int farthestReachableIndex = nums[0];
    // If we can directly reach or cross the last index,
    // there is no need to check any further positions.
    if(farthestReachableIndex >= arraySize - 1){
        return true;
    }
    // Iterate through all the indices that are currently reachable.
    for(int currentIndex = 1; currentIndex <= farthestReachableIndex; currentIndex++){
        // Calculate the farthest index we can reach from the current index.
        // Update our maximum reachable index if this jump extends our range.
        farthestReachableIndex = max(farthestReachableIndex, currentIndex + nums[currentIndex]);
        // If the farthest reachable index reaches or crosses the last index,
        // we have successfully found a way to reach the destination.
        if(farthestReachableIndex >= arraySize - 1){
            return true;
        }
    }
    // If we finish checking all reachable indices without reaching
    // the last index, the destination is unreachable.
    return false;
}

//----------------------------------------------//
// GREEDY APPROACH - VALLEY PEAK APPROACH
bool canJumpTuf(vector<int>& nums) {
    // Store the total number of elements in the array.
    int arraySize = nums.size();
    // Maintain the farthest index that we can reach so far.
    // Initially, we are at index 0.
    int farthestReachableIndex = 0;
    // Traverse the array from left to right.
    for (int currentIndex = 0; currentIndex < arraySize; currentIndex++)
    {
        // If the current index is beyond our farthest reachable index,
        // it means we cannot reach this position.
        // Therefore, the last index is also unreachable.
        if (currentIndex > farthestReachableIndex)
        {
            return false;
        }
        // Calculate the farthest index reachable from the current position.
        // Update the maximum reachable index if the current jump
        // allows us to extend our existing reachable range.
        farthestReachableIndex = max(farthestReachableIndex, currentIndex + nums[currentIndex]);
        // If the farthest reachable index reaches or crosses
        // the last index, we have successfully reached our destination.
        if (farthestReachableIndex >= arraySize - 1)
        {
            break;
        }
    }
    // If we successfully complete the traversal without encountering
    // an unreachable index, return true.
    return true;
}

//int main(){
//    vector<int> nums = {2, 3, 1, 1, 4};
////    vector<int> nums = {3, 2, 1, 0, 3};
////    vector<int> nums = {2, 0, 0};
//    cout << canJumpOptimize(nums) << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
