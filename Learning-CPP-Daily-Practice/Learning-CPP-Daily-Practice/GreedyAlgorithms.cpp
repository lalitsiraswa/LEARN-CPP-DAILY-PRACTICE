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
// 678. Valid Parenthesis String
// RECURSION - Time Limit Exceeded
bool checkValidStringHelper(string& s, int currentIndex, int parentesisBalance){
    if(currentIndex == s.size()){
        return parentesisBalance == 0;
    }
    if(parentesisBalance < 0){
        return false;
    }
    bool answer = false;
    if(s[currentIndex] == '('){
        answer = checkValidStringHelper(s, currentIndex + 1, parentesisBalance + 1);
    }
    else if(s[currentIndex] == ')'){
        answer = checkValidStringHelper(s, currentIndex + 1, parentesisBalance - 1);
    }
    else if(s[currentIndex] == '*'){
        answer = checkValidStringHelper(s, currentIndex + 1, parentesisBalance + 1) || checkValidStringHelper(s, currentIndex + 1, parentesisBalance - 1) || checkValidStringHelper(s, currentIndex + 1, parentesisBalance);
        
    }
    return answer;
}

bool checkValidString(string s) {
    return checkValidStringHelper(s, 0, 0);
}

//----------------------------------------------//
// MEMOIZATION
bool checkValidStringMemoization(string& s, int currentIndex, int parentesisBalance, vector<vector<int>>& dp){
    if(parentesisBalance < 0){
        return false;
    }
    if(currentIndex == s.size()){
        return dp[currentIndex][parentesisBalance] = parentesisBalance == 0;
    }
    if(dp[currentIndex][parentesisBalance] != -1){
        return dp[currentIndex][parentesisBalance];
    }
    bool answer = false;
    if(s[currentIndex] == '('){
        answer = checkValidStringMemoization(s, currentIndex + 1, parentesisBalance + 1, dp);
    }
    else if(s[currentIndex] == ')'){
        answer = checkValidStringMemoization(s, currentIndex + 1, parentesisBalance - 1, dp);
    }
    else if(s[currentIndex] == '*'){
        answer = checkValidStringMemoization(s, currentIndex + 1, parentesisBalance + 1, dp) || checkValidStringMemoization(s, currentIndex + 1, parentesisBalance - 1, dp) || checkValidStringMemoization(s, currentIndex + 1, parentesisBalance, dp);
        
    }
    return dp[currentIndex][parentesisBalance] = answer;
}

bool checkValidString01(string s) {
    int n = s.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, -1));
    checkValidStringMemoization(s, 0, 0, dp);
    return dp[0][0];
}

//----------------------------------------------//
// TABULATION
bool checkValidStringTabulation(string s) {
    int n = s.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, -1));
    dp[n][0] = 1;
    for(int i = 1; i <= n; i++){
        dp[n][i] = 0;
    }
    for(int currentIndex = n - 1; currentIndex >= 0; currentIndex--){
        for(int parentesisBalance = 0; parentesisBalance < n; parentesisBalance++){
            bool answer = false;
            if(s[currentIndex] == '('){
                answer = dp[currentIndex + 1][parentesisBalance + 1];
            }
            else if(s[currentIndex] == ')'){
                answer = (parentesisBalance >= 1) ? dp[currentIndex + 1][parentesisBalance - 1] : 0;
            }
            else if(s[currentIndex] == '*'){
                bool openBracket = dp[currentIndex + 1][parentesisBalance + 1];
                bool emptyString = dp[currentIndex + 1][parentesisBalance];
                bool closeBracket = (parentesisBalance >= 1) ? dp[currentIndex + 1][parentesisBalance - 1] : 0;
                answer = openBracket || emptyString || closeBracket;
                
            }
            dp[currentIndex][parentesisBalance] = answer;
        }
    }
    return dp[0][0];
}

//----------------------------------------------//
// GREEDY - RANGE OF POSSIBLE OPEN PARENTHESES APPROACH
bool checkValidStringGreedy(string s) {
    // Minimum possible number of unmatched opening parentheses.
    // This represents the smallest balance we can have
    // after considering all possible interpretations of '*'.
    int minOpenParentheses = 0;
    // Maximum possible number of unmatched opening parentheses.
    // This represents the largest balance we can have
    // after considering all possible interpretations of '*'.
    int maxOpenParentheses = 0;
    // Traverse each character of the input string.
    for (char currentCharacter : s) {
        // CASE 1: Current character is '('.
        if (currentCharacter == '(') {
            // An opening parenthesis increases the minimum balance.
            minOpenParentheses++;
            // An opening parenthesis also increases the maximum balance.
            maxOpenParentheses++;
        }
        // CASE 2: Current character is ')'.
        else if (currentCharacter == ')') {
            // A closing parenthesis decreases the minimum balance.
            minOpenParentheses--;
            // A closing parenthesis also decreases the maximum balance.
            maxOpenParentheses--;
        }
        // CASE 3: Current character is '*'.
        // '*' can represent:
        // 1. '('  -> Increase the balance.
        // 2. ')'  -> Decrease the balance.
        // 3. ''   -> Keep the balance unchanged.
        else if (currentCharacter == '*') {
            // Consider '*' as ')' to get the minimum possible balance.
            minOpenParentheses--;
            // Consider '*' as '(' to get the maximum possible balance.
            maxOpenParentheses++;
        }
        // If the maximum possible balance becomes negative,
        // even treating every '*' as '(' cannot provide enough
        // opening parentheses to match the closing parentheses.
        // Therefore, the string is invalid.
        if (maxOpenParentheses < 0) {
            return false;
        }
        // The minimum possible balance cannot be negative.
        // If it becomes negative, consider '*' as an empty string
        // (or use an alternative interpretation) to keep the
        // minimum possible balance at zero.
        if (minOpenParentheses < 0) {
            minOpenParentheses = 0;
        }
    }
    // If the minimum possible balance is zero,
    // there exists an interpretation of '*' that makes
    // the entire parenthesis string valid.
    return minOpenParentheses == 0;
}

//int main(){
////    string s = "(*)";
//    string s = "()*)*()";
//    cout << checkValidStringGreedy(s) << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
