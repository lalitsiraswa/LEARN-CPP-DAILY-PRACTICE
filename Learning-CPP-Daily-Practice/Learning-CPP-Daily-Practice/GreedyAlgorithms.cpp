#include <iostream>
#include <numeric>
#include <algorithm>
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
// 135. Candy
// Time Complexity: O(N^2) in the worst case
// Space Complexity: O(N)
bool candyHelper(vector<int>& ratings, int& totalChildren, vector<int>& candies) {
    // Assume that all children satisfy the candy distribution rules.
    // If we find any violation, we will update the candy count
    // and mark isDistributionComplete as false.
    bool isDistributionComplete = true;
    // Traverse through every child and check their ratings
    // against their immediate neighbors.
    for (int currentIndex = 0; currentIndex < totalChildren; currentIndex++) {
        // CASE 1: FIRST CHILD
        // The first child has only one neighbor on the right.
        if (currentIndex == 0 && currentIndex < totalChildren - 1) {
            // If the first child's rating is greater than the
            // right neighbor's rating, they must receive more candies.
            if (ratings[currentIndex] > ratings[currentIndex + 1]) {
                // Check whether the current child has more candies
                // than the right neighbor.
                if (candies[currentIndex] <= candies[currentIndex + 1]) {
                    // A violation is found, so another iteration is required.
                    isDistributionComplete = false;
                    // Give the current child one more candy than
                    // the right neighbor.
                    candies[currentIndex] = candies[currentIndex + 1] + 1;
                }
            }
        }
        // CASE 2: LAST CHILD
        // The last child has only one neighbor on the left.
        else if (currentIndex == totalChildren - 1 && currentIndex > 0) {
            // If the last child's rating is greater than the
            // left neighbor's rating, they must receive more candies.
            if (ratings[currentIndex] > ratings[currentIndex - 1]) {
                // Check whether the current child has more candies
                // than the left neighbor.
                if (candies[currentIndex] <= candies[currentIndex - 1]) {
                    // A violation is found, so another iteration is required.
                    isDistributionComplete = false;
                    // Give the current child one more candy than
                    // the left neighbor.
                    candies[currentIndex] = candies[currentIndex - 1] + 1;
                }
            }
        }
        // CASE 3: MIDDLE CHILDREN
        // Middle children have both left and right neighbors.
        else if (currentIndex > 0 && currentIndex < totalChildren - 1) {
            // CASE 3.1: CURRENT CHILD HAS A HIGHER RATING
            // THAN BOTH LEFT AND RIGHT NEIGHBORS.
            if (ratings[currentIndex] > ratings[currentIndex - 1] && ratings[currentIndex] > ratings[currentIndex + 1]) {
                // The current child must receive more candies
                // than BOTH neighbors.
                // Therefore, find the maximum candies received
                // by the left and right neighbors.
                int maximumNeighborCandies = max(candies[currentIndex - 1], candies[currentIndex + 1]);
                // If the current child does not have more candies
                // than the maximum of both neighbors, update it.
                if (candies[currentIndex] <= maximumNeighborCandies) {
                    // A violation is found, so another iteration is required.
                    isDistributionComplete = false;
                    // Give the current child one more candy than
                    // the neighbor having the maximum candy count.
                    candies[currentIndex] = maximumNeighborCandies + 1;
                }
            }
            // CASE 3.2: CURRENT CHILD HAS A HIGHER RATING
            // THAN ONLY THE LEFT NEIGHBOR.
            else if (ratings[currentIndex] > ratings[currentIndex - 1]) {
                // The current child must receive more candies
                // than the left neighbor.
                if (candies[currentIndex] <= candies[currentIndex - 1]) {
                    // A violation is found, so another iteration is required.
                    isDistributionComplete = false;
                    // Give the current child one more candy than
                    // the left neighbor.
                    candies[currentIndex] = candies[currentIndex - 1] + 1;
                }
            }
            // CASE 3.3: CURRENT CHILD HAS A HIGHER RATING
            // THAN ONLY THE RIGHT NEIGHBOR.
            else if (ratings[currentIndex] > ratings[currentIndex + 1]) {
                // The current child must receive more candies
                // than the right neighbor.
                if (candies[currentIndex] <= candies[currentIndex + 1]) {
                    // A violation is found, so another iteration is required.
                    isDistributionComplete = false;
                    // Give the current child one more candy than
                    // the right neighbor.
                    candies[currentIndex] = candies[currentIndex + 1] + 1;
                }
            }
        }
    }
    // Return true if no candy distribution violations were found.
    // Return false if at least one candy count was updated.
    return isDistributionComplete;
}

int candy(vector<int>& ratings) {
    // Store the total number of children.
    int totalChildren = ratings.size();
    // Initially distribute one candy to every child,
    // because every child must receive at least one candy.
    vector<int> candies(totalChildren, 1);
    // Keep checking and updating the candy distribution
    // until every child satisfies the rating-based conditions.
    while (true) {
        // If no updates are required, the distribution is complete.
        if (candyHelper(ratings, totalChildren, candies)) {
            break;
        }
    }
    // Calculate and return the total number of candies distributed.
    return accumulate(candies.begin(), candies.end(), 0);
}

//----------------------------------------------//
// Approach: Two-Pass Greedy
// Time Complexity: O(N)
// Space Complexity: O(N)
int candyGreedy(vector<int>& ratings) {
    // Store the total number of children.
    int totalChildren = ratings.size();
    // If there is only one child, they need exactly one candy.
    if (totalChildren == 1) {
        return 1;
    }
    // Create an array to store the number of candies
    // distributed to each child.
    int candies[totalChildren];
    // Initially, give every child one candy.
    // This satisfies the minimum candy requirement.
    for (int currentIndex = 0; currentIndex < totalChildren; currentIndex++) {
        candies[currentIndex] = 1;
    }
    // --------------------------------------------------
    // PASS 1: LEFT TO RIGHT
    // --------------------------------------------------
    // Compare each child with their immediate left neighbor.
    //
    // If the current child's rating is higher than the
    // left neighbor's rating, the current child must
    // receive more candies than the left neighbor.
    //
    // This pass handles increasing rating sequences.
    for (int currentIndex = 1; currentIndex < totalChildren; currentIndex++) {
        // Check whether the current child has a higher rating
        // than the child immediately to their left.
        if (ratings[currentIndex] > ratings[currentIndex - 1] && candies[currentIndex] <= candies[currentIndex - 1]) {
            // Give the current child one more candy than
            // the left neighbor.
            candies[currentIndex] = candies[currentIndex - 1] + 1;
        }
    }
    // --------------------------------------------------
    // PASS 2: RIGHT TO LEFT
    // --------------------------------------------------
    // Compare each child with their immediate right neighbor.
    //
    // If the current child's rating is higher than the
    // right neighbor's rating, the current child must
    // receive more candies than the right neighbor.
    //
    // This pass handles decreasing rating sequences.
    //
    // We use <= instead of directly assigning because
    // the first pass might already have given the current
    // child more candies than required by the right neighbor.
    for (int currentIndex = totalChildren - 2; currentIndex >= 0; currentIndex--) {
        // Check whether the current child has a higher rating
        // than the child immediately to their right.
        if (ratings[currentIndex] > ratings[currentIndex + 1] && candies[currentIndex] <= candies[currentIndex + 1]) {
            // Give the current child one more candy than
            // the right neighbor.
            candies[currentIndex] = candies[currentIndex + 1] + 1;
        }
    }
    // --------------------------------------------------
    // CALCULATE TOTAL CANDIES
    // --------------------------------------------------
    // Add the candies distributed to every child.
    int totalCandies = 0;
    for (int currentIndex = 0; currentIndex < totalChildren; currentIndex++) {
        totalCandies += candies[currentIndex];
    }
    // Return the minimum total number of candies required.
    return totalCandies;
}

//int main(){
////    vector<int> ratings = {1, 2, 1, 4, 5};
////    vector<int> ratings = {1, 2, 87, 87, 87, 2, 1};
////    vector<int> ratings = {1, 6, 10, 8, 7, 3, 2};
//    vector<int> ratings = {0, 2, 4, 3, 2, 1, 1, 3, 5, 6, 4, 0, 0};
//    cout << candyGreedy(ratings) << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// Maximum Meetings in One Room - GFG
void maxMeetingsHelper(vector<int> &s, vector<int> &f, int currentIndex, vector<vector<int>>& allMeetings, vector<int>& currentMeeting) {
    if(currentIndex == s.size() - 1){
        allMeetings.push_back(currentMeeting);
        return;
    }
    // PICK
    if(currentMeeting.empty()){
        currentMeeting.push_back(currentIndex);
        maxMeetingsHelper(s, f, currentIndex + 1, allMeetings, currentMeeting);
        currentMeeting.pop_back();
    }
    else if(!currentMeeting.empty() && s[currentIndex] > f[currentMeeting[currentMeeting.size() - 1]]){
        currentMeeting.push_back(currentIndex);
        maxMeetingsHelper(s, f, currentIndex + 1, allMeetings, currentMeeting);
        currentMeeting.pop_back();
    }
    // NOT PICK
    maxMeetingsHelper(s, f, currentIndex + 1, allMeetings, currentMeeting);
}

vector<int> maxMeetings(vector<int> &s, vector<int> &f) {
    vector<vector<int>> allMeetings;
    vector<int> currentMeeting;
    maxMeetingsHelper(s, f, 0, allMeetings, currentMeeting);
    int maxSizeMeeting = 0;
    vector<int> result = allMeetings[0];
    for(int i = 1; i < allMeetings.size(); i++){
        if(allMeetings[i].size() > result.size()){
            result = allMeetings[i];
        }
    }
    for(int i = 0; i < result.size(); i++){
        result[i] = result[i] + 1;
    }
    return result;
}

//int main(){
////    vector<int> s = {1, 3, 0, 5, 8, 5};
////    vector<int> f = {2, 4, 6, 7, 9, 9};
//    vector<int> s = {39, 50, 6, 15, 2};
//    vector<int> f = {62, 73, 33, 43, 9};
//    vector<int> result = maxMeetings(s, f);
//    for(auto item : result){
//        cout << item << " ";
//    }
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// Activity Selection - GFG || N Meetings in One Room - TUF
// Approach: Greedy Algorithm
// Time Complexity: O(N log N)
// Space Complexity: O(N)
bool customPairComparator(const pair<int, int>& firstMeeting, const pair<int, int>& secondMeeting) {
    // Sort meetings in ascending order of their finish times.
    // The meeting that finishes earliest should come first.
    return firstMeeting.second < secondMeeting.second;
}

int activitySelectionGreedy(vector<int>& start, vector<int>& finish) {
    // Store the total number of meetings.
    int totalMeetings = start.size();
    // Create a vector of pairs to store each meeting's
    // start time and finish time together.
    // first  = start time
    // second = finish time
    vector<pair<int, int>> meetings;
    // Combine the start and finish times of each meeting.
    for(int meetingIndex = 0; meetingIndex < totalMeetings; meetingIndex++) {
        meetings.push_back({start[meetingIndex],finish[meetingIndex]});
    }
    // Sort all meetings according to their finish times.
    // This allows us to select the earliest finishing meeting first.
    sort(meetings.begin(), meetings.end(), customPairComparator);
    // Select the first meeting because it has the earliest finish time.
    // Initially, at least one meeting can be selected (assuming N > 0).
    int maximumActivities = 1;
    // Store the finish time of the last selected meeting.
    // This helps us determine whether the next meeting overlaps
    // with the previously selected meeting.
    int lastSelectedMeetingFinishTime = meetings[0].second;
    // Start checking meetings from the second meeting,
    // because the first meeting has already been selected.
    for(int meetingIndex = 1; meetingIndex < totalMeetings; meetingIndex++) {
        // Check whether the current meeting starts after
        // the previously selected meeting finishes.
        //
        // If true, both meetings are non-overlapping,
        // so we can select the current meeting.
        if(meetings[meetingIndex].first > lastSelectedMeetingFinishTime) {
            // Increment the count of selected meetings.
            maximumActivities++;
            // Update the finish time of the last selected meeting.
            // The current meeting is now the most recently selected meeting.
            lastSelectedMeetingFinishTime = meetings[meetingIndex].second;
        }
    }
    // Return the maximum number of non-overlapping meetings.
    return maximumActivities;
}

//int main(){
////    vector<int> start = {1, 3, 0, 5, 8, 5};
////    vector<int> finish = {2, 4, 6, 7, 9, 9};
////    vector<int> start = {10, 12, 20};
////    vector<int> finish = {20, 25, 30};
//    vector<int> start = {1, 3, 2, 5};
//    vector<int> finish = {2, 4, 3, 6};
//    cout << activitySelectionGreedy(start, finish) << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 57. Insert Interval
vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
    // Total number of existing intervals.
    int totalIntervals = intervals.size();
    // Stores the final intervals after inserting and merging newInterval.
    vector<vector<int>> mergedIntervals;
    // Tracks the current interval we are processing.
    int currentIndex = 0;
    // STEP 1: Add all intervals that come completely before newInterval.
    //
    // If the ending point of the current interval is smaller than
    // the starting point of newInterval, there is no overlap.
    //
    // Since intervals are sorted, we can directly add these intervals
    // to the result without any modification.
    while(currentIndex < totalIntervals && newInterval[0] > intervals[currentIndex][1]) {
        mergedIntervals.push_back(intervals[currentIndex]);
        // Move to the next existing interval.
        currentIndex += 1;
    }
    // STEP 2: Process all remaining intervals.
    //
    // At this point, we have already added all intervals that
    // completely appear before newInterval.
    for(currentIndex; currentIndex < totalIntervals; currentIndex++) {
        // CASE 1:
        // The starting point of newInterval lies inside the current interval.
        //
        // This means the current interval and newInterval overlap.
        // Merge them by taking:
        // - Minimum of both starting points.
        // - Maximum of both ending points.
        if(newInterval[0] >= intervals[currentIndex][0] && newInterval[0] <= intervals[currentIndex][1]) {
            newInterval[0] = min(intervals[currentIndex][0], newInterval[0]);
            newInterval[1] = max(intervals[currentIndex][1], newInterval[1]);
        }
        // CASE 2:
        // The starting point of the current interval lies inside newInterval.
        //
        // This also means both intervals overlap.
        // Expand newInterval to include the current interval.
        else if(intervals[currentIndex][0] >= newInterval[0] && intervals[currentIndex][0] <= newInterval[1]) {
            newInterval[0] = min(intervals[currentIndex][0], newInterval[0]);
            newInterval[1] = max(intervals[currentIndex][1], newInterval[1]);
        }
        // CASE 3:
        // There is no overlap between the current interval and newInterval.
        //
        // Add the previously merged newInterval to the result.
        // Then consider the current interval as the new interval
        // that needs to be processed.
        else {
            mergedIntervals.push_back(newInterval);
            // Update newInterval to the current existing interval.
            newInterval = intervals[currentIndex];
        }
    }
    // STEP 3:
    // Add the last pending newInterval to the result.
    //
    // We add it outside the loop because the last interval
    // might not have been pushed into the result yet.
    mergedIntervals.push_back(newInterval);
    // Return the final list of non-overlapping intervals.
    return mergedIntervals;
}

//----------------------------------------------//
vector<vector<int>> insert01(vector<vector<int>>& intervals, vector<int>& newInterval) {
    // Stores the final intervals after inserting and merging newInterval.
    vector<vector<int>> mergedIntervals;
    // Total number of existing intervals.
    int totalIntervals = intervals.size();
    // Tracks the current interval being processed.
    int currentIndex = 0;
    // STEP 1: Add all intervals that come completely before newInterval.
    //
    // If the ending point of the current interval is smaller than
    // the starting point of newInterval, there is no overlap.
    //
    // Since intervals are sorted, we can directly add these intervals
    // to the result.
    while(currentIndex < totalIntervals && newInterval[0] > intervals[currentIndex][1]) {
        mergedIntervals.push_back(intervals[currentIndex]);
        // Move to the next interval.
        currentIndex++;
    }
    // STEP 2: Merge all overlapping intervals with newInterval.
    //
    // If the starting point of the current interval is less than
    // or equal to the ending point of newInterval, both intervals overlap.
    //
    // Merge them by:
    // - Taking the minimum of their starting points.
    // - Taking the maximum of their ending points.
    while(currentIndex < totalIntervals && intervals[currentIndex][0] <= newInterval[1]) {
        // Update the starting point to include both intervals.
        newInterval[0] = min(intervals[currentIndex][0], newInterval[0]);
        // Update the ending point to include both intervals.
        newInterval[1] = max(intervals[currentIndex][1], newInterval[1]);
        // Move to the next interval.
        currentIndex++;
    }
    // STEP 3: Add the final merged newInterval to the result.
    mergedIntervals.push_back(newInterval);
    // STEP 4: Add all remaining intervals.
    //
    // These intervals come completely after newInterval,
    // so they do not overlap and can be directly added.
    while(currentIndex < totalIntervals) {
        mergedIntervals.push_back(intervals[currentIndex]);
        // Move to the next interval.
        currentIndex++;
    }
    // Return the final list of non-overlapping intervals.
    return mergedIntervals;
}

//int main(){
////    vector<vector<int>> intervals = {{1, 2},{3, 5},{6, 7},{8, 10},{12, 16}};
////    vector<int> newInterval = {4, 8};
//    vector<vector<int>> intervals = {{1, 5}};
//    vector<int> newInterval = {6, 8};
//    vector<vector<int>> result = insert01(intervals, newInterval);
//    for(auto interval : result){
//        cout << interval[0] << " : " << interval[1] << endl;
//    }
//    cout << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 56. Merge Intervals
vector<vector<int>> merge(vector<vector<int>>& intervals) {
    // Total number of intervals.
    int totalIntervals = intervals.size();
    // Stores the final merged intervals.
    vector<vector<int>> mergedIntervals;
    // STEP 1: Sort all intervals based on their starting points.
    //
    // Sorting ensures that intervals with smaller starting points
    // appear before intervals with larger starting points.
    //
    // This helps us identify overlapping intervals efficiently.
    sort(intervals.begin(), intervals.end());
    // STEP 2: Add the first interval to the result.
    //
    // We use this interval as the starting point for merging
    // subsequent intervals.
    mergedIntervals.push_back(intervals[0]);
    // STEP 3: Traverse the remaining intervals.
    //
    // Start from index 1 because the first interval is
    // already present in mergedIntervals.
    for(int currentIndex = 1; currentIndex < totalIntervals; currentIndex++) {
        // Get the index of the last interval present in the result.
        //
        // We only need to compare the current interval with
        // the last merged interval.
        int lastMergedIndex = mergedIntervals.size() - 1;
        // CASE 1:
        // The starting point of the last merged interval lies
        // inside the current interval.
        //
        // This means both intervals overlap.
        //
        // Merge them by taking:
        // - Minimum of both starting points.
        // - Maximum of both ending points.
        if(mergedIntervals[lastMergedIndex][0] >= intervals[currentIndex][0] && mergedIntervals[lastMergedIndex][0] <= intervals[currentIndex][1]) {
            // Update the starting point of the last merged interval.
            mergedIntervals[lastMergedIndex][0] = min(intervals[currentIndex][0], mergedIntervals[lastMergedIndex][0]);
            // Update the ending point of the last merged interval.
            mergedIntervals[lastMergedIndex][1] = max(intervals[currentIndex][1], mergedIntervals[lastMergedIndex][1]);
        }
        // CASE 2:
        // The starting point of the current interval lies
        // inside the last merged interval.
        //
        // This also means both intervals overlap.
        //
        // Expand the last merged interval to include
        // the current interval.
        else if(intervals[currentIndex][0] >= mergedIntervals[lastMergedIndex][0] && intervals[currentIndex][0] <= mergedIntervals[lastMergedIndex][1]) {
            // Update the starting point of the last merged interval.
            mergedIntervals[lastMergedIndex][0] = min(intervals[currentIndex][0], mergedIntervals[lastMergedIndex][0]);
            // Update the ending point of the last merged interval.
            mergedIntervals[lastMergedIndex][1] = max(intervals[currentIndex][1], mergedIntervals[lastMergedIndex][1]);
        }
        // CASE 3:
        // No overlap exists between the current interval
        // and the last merged interval.
        //
        // Therefore, add the current interval as a new
        // independent interval in the result.
        else {
            mergedIntervals.push_back(intervals[currentIndex]);
        }
    }
    // STEP 4: Return all merged intervals.
    return mergedIntervals;
}

//----------------------------------------------//
vector<vector<int>> merge01(vector<vector<int>>& intervals) {
    // Total number of intervals.
    int totalIntervals = intervals.size();
    // Stores the final merged intervals.
    vector<vector<int>> mergedIntervals;
    // STEP 1: Sort intervals based on their starting points.
    //
    // This ensures that intervals with smaller starting points
    // appear before intervals with larger starting points.
    sort(intervals.begin(), intervals.end());
    // STEP 2: Initialize a temporary interval.
    //
    // We start by considering the first interval as the
    // current interval that needs to be merged with others.
    vector<int> currentInterval = intervals[0];
    // STEP 3: Traverse all remaining intervals.
    //
    // Start from index 1 because the first interval is
    // already stored in currentInterval.
    for(int currentIndex = 1; currentIndex < totalIntervals; currentIndex++) {
        // CASE 1: Overlapping intervals.
        //
        // If the starting point of the current input interval
        // is less than or equal to the ending point of currentInterval,
        // both intervals overlap.
        //
        // Merge them by:
        // - Taking the minimum of both starting points.
        // - Taking the maximum of both ending points.
        if(intervals[currentIndex][0] <= currentInterval[1]) {
            // Update the starting point of currentInterval.
            currentInterval[0] = min(intervals[currentIndex][0], currentInterval[0]);
            // Update the ending point of currentInterval.
            currentInterval[1] = max(intervals[currentIndex][1], currentInterval[1]);
        }
        // CASE 2: Non-overlapping intervals.
        //
        // If the current input interval starts after
        // currentInterval ends, there is no overlap.
        //
        // Therefore:
        // 1. Add the previous merged interval to the result.
        // 2. Start processing the current input interval
        //    as the new interval to be merged.
        else {
            mergedIntervals.push_back(currentInterval);
            // Update currentInterval with the current input interval.
            currentInterval = intervals[currentIndex];
        }
    }
    // STEP 4: Add the last pending merged interval.
    //
    // We add it outside the loop because the last interval
    // might not have been pushed into the result yet.
    mergedIntervals.push_back(currentInterval);
    // Return the final list of merged intervals.
    return mergedIntervals;
}

//int main(){
//    vector<vector<int>> intervals = {{1, 3},{2, 6},{8, 10},{15, 18}};
//    sort(intervals.begin(), intervals.end());
//    vector<vector<int>> result = merge01(intervals);
//    for(auto interval : result){
//        cout << interval[0] << " : " << interval[1] << endl;
//    }
//    cout << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 435. Non-overlapping Intervals
int eraseOverlapIntervals(vector<vector<int>>& intervals) {
    // Total number of intervals.
    int totalIntervals = intervals.size();
    // Sort intervals based on their starting points.
    sort(intervals.begin(), intervals.end());
    // Consider the first interval as the current interval.
    vector<int> currentInterval = intervals[0];
    // Tracks the minimum number of intervals to remove.
    int minimumRemovals = 0;
    // Traverse all remaining intervals.
    for(int currentIndex = 1; currentIndex < totalIntervals; currentIndex++) {
        // CASE 1:
        // Check whether the starting point of the current interval
        // lies inside the previous currentInterval.
        //
        // If yes, both intervals overlap.
        if(intervals[currentIndex][0] >= currentInterval[0] && intervals[currentIndex][0] < currentInterval[1]) {
            // One interval must be removed to eliminate the overlap.
            minimumRemovals += 1;
            // Keep the interval that ends earlier.
            //
            // Keeping the interval with the smaller ending point
            // gives more room for upcoming intervals.
            currentInterval = currentInterval[1] < intervals[currentIndex][1] ? currentInterval : intervals[currentIndex];
        }
        // CASE 2:
        // Check whether the starting point of currentInterval
        // lies inside the current input interval.
        //
        // If yes, both intervals overlap.
        else if(currentInterval[0] >= intervals[currentIndex][0] && currentInterval[0] < intervals[currentIndex][1]) {
            // One interval must be removed.
            minimumRemovals += 1;
            // Keep currentInterval.
            // No update is required because it is already
            // the interval with the smaller starting point.
        }
        // CASE 3:
        // No overlap exists between the two intervals.
        else {
            // Update currentInterval to the current input interval.
            currentInterval = intervals[currentIndex];
            // Compare ending points and retain the interval
            // that ends earlier.
            currentInterval = currentInterval[1] < intervals[currentIndex][1] ? currentInterval : intervals[currentIndex];
        }
    }
    // Return the minimum number of intervals to remove.
    return minimumRemovals;
}

//----------------------------------------------//
int eraseOverlapIntervals01(vector<vector<int>>& intervals) {
    // Total number of intervals.
    int totalIntervals = intervals.size();
    // Tracks the minimum number of intervals to remove
    // to make the remaining intervals non-overlapping.
    int minimumRemovals = 0;
    // STEP 1: Sort intervals based on their starting points.
    //
    // This allows us to process intervals in chronological order.
    sort(intervals.begin(), intervals.end());
    // STEP 2: Initialize currentInterval with the first interval.
    //
    // This represents the interval we currently decide to keep.
    vector<int> currentInterval = intervals[0];
    // STEP 3: Traverse all remaining intervals.
    //
    // Start from index 1 because the first interval is
    // already considered as currentInterval.
    for(int currentIndex = 1; currentIndex < totalIntervals; currentIndex++) {
        // CASE 1: Overlapping intervals.
        //
        // If the starting point of the current input interval
        // is smaller than the ending point of currentInterval,
        // both intervals overlap.
        //
        // We need to remove one of these two intervals.
        if(intervals[currentIndex][0] < currentInterval[1]) {
            // Increment the number of intervals to remove.
            minimumRemovals += 1;
            // GREEDY APPROACH:
            //
            // Keep the interval that has the smaller ending point.
            //
            // Why?
            // An interval that ends earlier leaves more room
            // for upcoming intervals, allowing us to keep
            // as many intervals as possible.
            currentInterval = currentInterval[1] < intervals[currentIndex][1] ? currentInterval : intervals[currentIndex];
        }
        // CASE 2: Non-overlapping intervals.
        //
        // If the starting point of the current input interval
        // is greater than or equal to the ending point of
        // currentInterval, there is no overlap.
        //
        // Therefore, we can keep both intervals.
        else {
            // Update currentInterval to the current input interval
            // because it is the latest interval we have decided to keep.
            currentInterval = intervals[currentIndex];
        }
    }
    // STEP 4: Return the minimum number of intervals to remove.
    return minimumRemovals;
}

//int main(){
//    vector<vector<int>> intervals = {{1, 2},{2, 3},{3, 4},{1, 3}};
////    vector<vector<int>> intervals = {{1, 100},{11, 22},{1, 11},{2, 12}};
//    cout << eraseOverlapIntervals01(intervals) << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// Minimum Platforms - GFG
// Brute Force Approach - O(N^2)
int minPlatform(vector<int>& arr, vector<int>& dep) {
    // Total number of trains.
    int totalTrains = arr.size();
    // Stores the maximum number of platforms required
    // at any point in time.
    int maximumPlatformsRequired = 1;
    // STEP 1: Consider the arrival time of every train
    // as a reference point in time.
    //
    // We want to calculate how many trains are occupying
    // platforms when each train arrives.
    for(int currentTrainIndex = 0; currentTrainIndex < totalTrains; currentTrainIndex++) {
        // Counts the number of trains occupying platforms
        // at the arrival time of the current train.
        int occupiedPlatforms = 0;
        // STEP 2: Check every train to determine whether
        // it is present at the arrival time of the current train.
        //
        // We compare every train's arrival and departure times
        // with the arrival time of the current train.
        for(int otherTrainIndex = 0; otherTrainIndex < totalTrains; otherTrainIndex++) {
            // A train occupies a platform at the reference time if:
            //
            // 1. It has already arrived.
            //    arr[otherTrainIndex] <= arr[currentTrainIndex]
            //
            // 2. It has not departed yet.
            //    dep[otherTrainIndex] >= arr[currentTrainIndex]
            //
            // If both conditions are satisfied, this train
            // is occupying a platform at the reference time.
            if(arr[otherTrainIndex] <= arr[currentTrainIndex] && dep[otherTrainIndex] >= arr[currentTrainIndex]) {
                // Increment the count of occupied platforms.
                occupiedPlatforms++;
            }
        }
        // STEP 3: Update the maximum number of platforms required.
        //
        // Compare the number of platforms occupied at the
        // current reference time with the maximum found so far.
        maximumPlatformsRequired = max(maximumPlatformsRequired, occupiedPlatforms);
    }
    // STEP 4: Return the maximum number of platforms required.
    return maximumPlatformsRequired;
}

//----------------------------------------------//
// Minimum Platforms - GFG
// Optimized Approach - Sorting + Two Pointers
int minPlatformTuf(vector<int>& arr, vector<int>& dep) {
    // Total number of trains.
    int totalTrains = arr.size();
    // STEP 1: Sort arrival and departure times independently.
    //
    // Sorting both arrays allows us to process train events
    // in chronological order.
    //
    // We don't need to maintain the arrival-departure pairing
    // because we only care about the number of trains arriving
    // and departing at each point in time.
    sort(arr.begin(), arr.end());
    sort(dep.begin(), dep.end());
    // Stores the maximum number of platforms occupied
    // simultaneously.
    int maximumPlatformsRequired = INT_MIN;
    // Tracks the number of currently occupied platforms.
    int occupiedPlatforms = 0;
    // Pointer to track the next train arrival.
    int arrivalIndex = 0;
    // Pointer to track the next train departure.
    int departureIndex = 0;
    // STEP 2: Process arrival and departure events.
    //
    // Continue until all arrival and departure events
    // have been processed or one pointer reaches the end.
    while(arrivalIndex < totalTrains && departureIndex < totalTrains) {
        // CASE 1: A train arrives before or at the departure
        // time of the earliest departing train.
        //
        // We need one additional platform for this arriving train.
        if(arr[arrivalIndex] <= dep[departureIndex]) {
            // Increment the number of occupied platforms.
            occupiedPlatforms += 1;
            // Move to the next train arrival.
            arrivalIndex += 1;
        }
        // CASE 2: A train departs before the next train arrives.
        //
        // Its platform becomes available, so we can reduce
        // the number of currently occupied platforms.
        else {
            // Decrement the number of occupied platforms.
            occupiedPlatforms -= 1;
            // Move to the next train departure.
            departureIndex += 1;
        }
        // STEP 3: Update the maximum number of platforms required.
        //
        // At every event, check whether the current number of
        // occupied platforms is greater than the maximum found so far.
        maximumPlatformsRequired = max(maximumPlatformsRequired, occupiedPlatforms);
    }
    // STEP 4: Return the maximum number of platforms required.
    return maximumPlatformsRequired;
}

//int main(){
////    vector<int> arr = {900, 940, 950, 1100, 1500, 1800};
////    vector<int> dep = {910, 1200, 1120, 1130, 1900, 2000};
////    vector<int> arr = {1114, 825, 357, 1415, 54};
////    vector<int> dep = {1740, 1110, 2238, 1535, 2323};
//    vector<int> arr = {900, 945, 955, 1100, 1500, 1800};
//    vector<int> dep = {920, 1200, 1130, 1150, 1900, 2000};
//    cout << minPlatformTuf(arr, dep) << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// Job Sequencing Problem - GFG
// Time Limit Exceeded
// Custom comparator to sort jobs in descending order of profit.
// Jobs with higher profit will be considered first.
bool sortJobsByProfit(const pair<int, int>& jobA, const pair<int, int>& jobB) {
    return jobA.second > jobB.second;
}

vector<int> jobSequencing(vector<int>& deadline, vector<int>& profit) {
    // Total number of jobs.
    int totalJobs = deadline.size();
    // Store each job as a pair:
    // first  -> Deadline of the job
    // second -> Profit of the job
    vector<pair<int, int>> jobs;
    // Find the maximum deadline to determine
    // the maximum number of available time slots.
    int maxDeadline = INT_MIN;
    for (int i = 0; i < totalJobs; i++) {
        // Combine the deadline and profit of each job.
        jobs.push_back({deadline[i], profit[i]});
        // Keep track of the maximum deadline.
        maxDeadline = max(maxDeadline, deadline[i]);
    }
    // Sort jobs in descending order of profit.
    // This ensures that we consider the most profitable
    // jobs before considering less profitable jobs.
    sort(jobs.begin(), jobs.end(), sortJobsByProfit);
    // Create a vector to track occupied time slots.
    // Index 0 is unused because we use 1-based indexing.
    //
    // 0 -> Time slot is available.
    // 1 -> Time slot is already occupied.
    vector<int> slotOccupied(maxDeadline + 1, 0);
    // Track the total profit earned from scheduled jobs.
    int totalProfit = 0;
    // Track the total number of successfully scheduled jobs.
    int totalJobsScheduled = 0;
    // Process jobs in descending order of profit.
    for (int i = 0; i < totalJobs; i++) {
        // Get the deadline and profit of the current job.
        int currentDeadline = jobs[i].first;
        int currentProfit = jobs[i].second;
        // Start checking from the job's deadline and move backwards.
        // We want to schedule the job in the latest available
        // time slot that does not exceed its deadline.
        while (currentDeadline >= 1) {
            // Check whether the current time slot is available.
            if (slotOccupied[currentDeadline] == 0) {
                // Mark this time slot as occupied.
                slotOccupied[currentDeadline] = 1;
                // Add the current job's profit to the total profit.
                totalProfit += currentProfit;
                // Increment the number of successfully scheduled jobs.
                totalJobsScheduled += 1;
                // Job successfully scheduled.
                // No need to check any earlier time slots.
                break;
            }
            // Current slot is occupied.
            // Move to the previous time slot and check again.
            currentDeadline -= 1;
        }
    }
    // Return the number of scheduled jobs and the maximum profit.
    return {totalJobsScheduled, totalProfit};
}

//int main(){
//    vector<int> deadline = {4, 1, 1, 1};
//    vector<int> profit = {20, 10, 40, 30};
//    vector<int> result = jobSequencing(deadline, profit);
//    cout << result[0] << " " << result[1] << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
