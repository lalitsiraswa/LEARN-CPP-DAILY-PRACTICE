#include<iostream>
#include<map>
using namespace std;

//----------------------------------------------//----------------------------------------------//
// 1. Next Greater Element (NGE)
vector<int> nextGreaterElement(vector<int>& nums) {
    // Maintains elements in decreasing order.
    stack<int> decreasingStack;
    // Store the size of the input array.
    int arraySize = nums.size();
    // Initialize all positions with -1.
    // -1 means no next greater element exists.
    vector<int> nextGreaterElements(arraySize, -1);
    // Traverse from right to left to find greater elements
    // on the right side of each current element.
    for (int currentIndex = arraySize - 1; currentIndex >= 0; currentIndex--) {
        // Remove all elements smaller than or equal to
        // the current element.
        while (!decreasingStack.empty() && decreasingStack.top() <= nums[currentIndex]) {
            decreasingStack.pop();
        }
        // The stack top is the nearest greater element
        // on the right side, if the stack is not empty.
        if (!decreasingStack.empty()) {
            nextGreaterElements[currentIndex] = decreasingStack.top();
        }
        // Push the current element for future comparisons.
        decreasingStack.push(nums[currentIndex]);
    }
    return nextGreaterElements;
}

//----------------------------------------------//
// 2. Next Smaller Element (NSE)
vector<int> nextSmallerElement(vector<int>& nums) {
    // Maintains elements in increasing order.
    stack<int> increasingStack;
    // Store the size of the input array.
    int arraySize = nums.size();
    // Initialize all positions with -1.
    vector<int> nextSmallerElements(arraySize, -1);
    // Traverse from right to left to find smaller elements
    // on the right side of each current element.
    for (int currentIndex = arraySize - 1; currentIndex >= 0; currentIndex--) {
        // Remove all elements greater than or equal to
        // the current element.
        while (!increasingStack.empty() && increasingStack.top() >= nums[currentIndex]) {
            increasingStack.pop();
        }
        // The stack top is the nearest smaller element
        // on the right side, if the stack is not empty.
        if (!increasingStack.empty()) {
            nextSmallerElements[currentIndex] = increasingStack.top();
        }
        // Push the current element for future comparisons.
        increasingStack.push(nums[currentIndex]);
    }
    return nextSmallerElements;
}
//----------------------------------------------//
// 3. Previous Smaller Element (PSE)
vector<int> previousSmallerElement(vector<int>& nums) {
    // Store the size of the input array.
    int arraySize = nums.size();
    // Initialize all positions with -1.
    vector<int> previousSmallerElements(arraySize, -1);
    // Maintains elements in increasing order.
    stack<int> increasingStack;
    // Traverse from left to right to find smaller elements
    // on the left side of each current element.
    for (int currentIndex = 0; currentIndex < arraySize; currentIndex++) {
        // Remove all elements greater than or equal to
        // the current element.
        while (!increasingStack.empty() && increasingStack.top() >= nums[currentIndex]) {
            increasingStack.pop();
        }
        // The stack top is the nearest smaller element
        // on the left side, if the stack is not empty.
        if (!increasingStack.empty()) {
            previousSmallerElements[currentIndex] = increasingStack.top();
        }
        // Push the current element for future comparisons.
        increasingStack.push(nums[currentIndex]);
    }
    return previousSmallerElements;
}
//----------------------------------------------//
// 4. Previous Greater Element (PGE)
vector<int> previousGreaterElement(vector<int>& nums) {
    // Store the size of the input array.
    int arraySize = nums.size();
    // Initialize all positions with -1.
    vector<int> previousGreaterElements(arraySize, -1);
    // Maintains elements in decreasing order.
    stack<int> decreasingStack;
    // Traverse from left to right to find greater elements
    // on the left side of each current element.
    for (int currentIndex = 0; currentIndex < arraySize; currentIndex++) {
        // Remove all elements smaller than or equal to
        // the current element.
        while (!decreasingStack.empty() && decreasingStack.top() <= nums[currentIndex]) {
            decreasingStack.pop();
        }
        // The stack top is the nearest greater element
        // on the left side, if the stack is not empty.
        if (!decreasingStack.empty()) {
            previousGreaterElements[currentIndex] = decreasingStack.top();
        }
        // Push the current element for future comparisons.
        decreasingStack.push(nums[currentIndex]);
    }
    return previousGreaterElements;
}

//----------------------------------------------//----------------------------------------------//
// Monotonic-Stack: Storing elements in specific order
// Next Greater Element
// Function to find the Next Greater Element for every array element.
vector<int> nextGreaterElementMonotonicStack(vector<int>& numbers) {
    // Stack maintains elements in decreasing order from bottom to top.
    // It stores values that can potentially be the next greater element.
    stack<int> decreasingStack;
    // Store the total number of elements in the input array.
    int arraySize = numbers.size();
    // Initialize the result array to store the Next Greater Element.
    vector<int> nextGreaterElements(arraySize);
    // Traverse the array from right to left.
    // This ensures that elements to the right are processed first.
    for (int currentIndex = arraySize - 1; currentIndex >= 0; currentIndex--) {
        // Remove all elements smaller than or equal to the current element.
        // These elements cannot be the Next Greater Element
        // for the current element.
        while (!decreasingStack.empty() && decreasingStack.top() <= numbers[currentIndex]) {
            decreasingStack.pop();
        }
        // If the stack is not empty, its top contains
        // the nearest greater element on the right.
        if (!decreasingStack.empty()) {
            nextGreaterElements[currentIndex] = decreasingStack.top();
        }
        else {
            // No greater element exists on the right.
            nextGreaterElements[currentIndex] = -1;
        }
        // Push the current element into the stack.
        // It may be the Next Greater Element for an element on its left.
        decreasingStack.push(numbers[currentIndex]);
    }
    // Return the array containing the Next Greater Elements.
    return nextGreaterElements;
}

//int main() {
//    // Input array.
//    vector<int> numbers = {4, 12, 5, 3, 1, 2, 5, 3, 1, 2, 4, 6};
//    // Calculate the Next Greater Element for every array element.
//    vector<int> nextGreaterElements = nextGreaterElementMonotonicStack(numbers);
//    // Print the result.
//    for (int element : nextGreaterElements) {
//        cout << element << ", ";
//    }
//    return 0;
//}

//----------------------------------------------//
// 496. Next Greater Element I
// Brute Force Approach
vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
    // Stores the next greater element for each element in nums1.
    vector<int> nextGreaterElements;
    // Iterate through every element of nums1.
    for (int nums1Index = 0; nums1Index < nums1.size(); nums1Index++) {
        // Current element for which we need to find the next greater element.
        int targetElement = nums1[nums1Index];
        // Indicates whether the target element has been found in nums2.
        // 0 = Not found, 1 = Found.
        int targetFound = 0;
        // Search for the target element in nums2.
        for (int nums2Index = 0; nums2Index < nums2.size(); nums2Index++) {
            // Check whether the current element in nums2 matches the target.
            if (nums2[nums2Index] == targetElement) {
                // Mark the target element as found.
                targetFound = 1;
                // Skip the current iteration because we need to find
                // a greater element AFTER the target element.
                continue;
            }
            // Once the target is found, look for the first element
            // that is greater than the target element.
            if (targetFound && nums2[nums2Index] > targetElement) {
                // Store the next greater element.
                nextGreaterElements.push_back(nums2[nums2Index]);
                // Stop searching because we need the first greater element.
                break;
            }
        }
        // If no next greater element was added for the current target,
        // insert -1.
        if (nums1Index + 1 != nextGreaterElements.size()) {
            nextGreaterElements.push_back(-1);
        }
    }
    // Return the next greater elements corresponding to nums1.
    return nextGreaterElements;
}

//----------------------------------------------//
// 496. Next Greater Element I
vector<int> nextGreaterElement01(vector<int>& nums1, vector<int>& nums2) {
    // Stores the next greater element for each element in nums2.
    vector<int> result;
    // Maintains elements in decreasing order (from bottom to top).
    // Helps us efficiently find the next greater element.
    stack<int> decreasingStack;
    // Maps each element of nums2 to its next greater element.
    // If no greater element exists, we store -1.
    unordered_map<int, int> nextGreaterMap;
    // PHASE 1: Find the next greater element for every element in nums2.
    // Traverse nums2 from right to left because we need to find
    // the next greater element on the right side of each element.
    for (int currentIndex = nums2.size() - 1; currentIndex >= 0; currentIndex--) {
        // Remove all elements that are smaller than or equal to
        // the current element because they cannot be its next greater element.
        while (!decreasingStack.empty() && decreasingStack.top() <= nums2[currentIndex]) {
            decreasingStack.pop();
        }
        // If the stack is not empty, its top element is the
        // nearest greater element on the right side.
        if (!decreasingStack.empty()) {
            nextGreaterMap.insert(pair<int, int>{nums2[currentIndex], decreasingStack.top()});
        }
        // If the stack is empty, no greater element exists on the right.
        else {
            nextGreaterMap.insert(pair<int, int>{nums2[currentIndex], -1});
        }
        // Push the current element into the stack so that it can
        // act as a potential next greater element for elements
        // appearing before it in nums2.
        decreasingStack.push(nums2[currentIndex]);
    }
    // PHASE 2: Build the result for nums1 using the map.
    // Each element in nums1 is guaranteed to exist in nums2.
    for (int currentIndex = 0; currentIndex < nums1.size(); currentIndex++) {
        // Look up the precomputed next greater element of the
        // current nums1 element and add it to the result.
        result.push_back(nextGreaterMap[nums1[currentIndex]]);
    }
    // Return the next greater elements corresponding to nums1.
    return result;
}

//int main(){
//    vector<int> nums1 = {4, 1, 2};
//    vector<int> nums2 = {1, 3, 4, 2};
//    vector<int> result = nextGreaterElement01(nums1, nums2);
//    for(auto element : result){
//        cout << element << ", ";
//    }
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 503. Next Greater Element II
vector<int> nextGreaterElements(vector<int>& nums) {
    // Store the size of the input array.
    int arraySize = nums.size();
    // Initialize the result array with -1.
    // -1 indicates that no next greater element has been found.
    vector<int> result(arraySize, -1);
    // PHASE 1: Find the next greater element for each array element.
    // Traverse every element of the array.
    for (int currentIndex = 0; currentIndex < arraySize; currentIndex++) {
        // Start searching from the next element.
        // Continue for at most arraySize - 1 elements.
        // This allows us to circularly traverse the array.
        for (int nextIndex = currentIndex + 1; nextIndex < currentIndex + arraySize; nextIndex++) {
            // Use modulo (%) to wrap around to the beginning
            // when nextIndex reaches the end of the array.
            //
            // Example:
            // nums = {1, 2, 3}
            // If nextIndex = 3, then 3 % 3 = 0.
            // So, we access nums[0].
            int circularIndex = nextIndex % arraySize;
            // Check whether the current element is smaller
            // than the element found during circular traversal.
            if (nums[circularIndex] > nums[currentIndex]) {
                // Store the first greater element found.
                // Since we are traversing from left to right,
                // this is the next greater element.
                result[currentIndex] = nums[circularIndex];
                // Stop searching because we have found
                // the next greater element for this position.
                break;
            }
        }
    }
    // Return the next greater element for every array position.
    return result;
}

//----------------------------------------------//
vector<int> nextGreaterElements01(vector<int>& nums) {
    // Maintains elements in decreasing order (from bottom to top).
    // Helps us efficiently find the next greater element.
    stack<int> decreasingStack;
    // Store the size of the input array.
    int arraySize = nums.size();
    // Initialize the result array with -1.
    // -1 indicates that no next greater element has been found.
    vector<int> result(arraySize, -1);
    // PHASE 1: Push all array elements into the stack.
    // Traverse the array from right to left.
    //
    // This initial traversal simulates the circular nature
    // of the array by making elements from the end available
    // while searching for greater elements.
    for (int currentIndex = arraySize - 1; currentIndex >= 0; currentIndex--) {
        decreasingStack.push(nums[currentIndex]);
    }
    // PHASE 2: Find the next greater element for every position.
    // Traverse the array again from right to left.
    for (int currentIndex = arraySize - 1; currentIndex >= 0; currentIndex--) {
        // Remove all elements that are smaller than or equal to
        // the current element because they cannot be its next
        // greater element.
        while (!decreasingStack.empty() && decreasingStack.top() <= nums[currentIndex]) {
            decreasingStack.pop();
        }
        // If the stack is not empty, its top element is the
        // next greater element for the current position.
        if (!decreasingStack.empty()) {
            result[currentIndex] = decreasingStack.top();
        }
        // Push the current element into the stack so that it
        // can be considered as a potential next greater element
        // for the elements appearing before it.
        decreasingStack.push(nums[currentIndex]);
    }
    // Return the next greater element for every array position.
    return result;
}

//----------------------------------------------//
vector<int> nextGreaterElements02(vector<int>& nums) {
    // Store the size of the input array.
    int arraySize = nums.size();
    // Initialize the result array with -1.
    // -1 indicates that no next greater element has been found.
    vector<int> result(arraySize, -1);
    // Maintains potential next greater elements in a decreasing stack.
    stack<int> decreasingStack;
    // PHASE 1: Traverse the array twice from right to left.
    //
    // We traverse 2 * arraySize elements to simulate circular traversal.
    // The second traversal allows elements at the beginning of the array
    // to act as potential next greater elements for elements near the end.
    for (int currentIndex = (arraySize * 2) - 1; currentIndex >= 0; currentIndex--) {
        // Use modulo (%) to get the actual array index.
        // This ensures that indices wrap around to the beginning
        // when currentIndex exceeds the last valid array index.
        //
        // Example:
        // nums = {1, 2, 3}
        // currentIndex = 4
        // circularIndex = 4 % 3 = 1
        // Therefore, we access nums[1].
        int circularIndex = currentIndex % arraySize;
        // Remove all elements that are smaller than or equal to
        // the current element.
        //
        // These elements cannot be the next greater element because:
        // 1. They are smaller than or equal to the current element.
        // 2. The current element is closer to the elements being processed.
        while (!decreasingStack.empty() && decreasingStack.top() <= nums[circularIndex]) {
            decreasingStack.pop();
        }
        // Only update the result during the second traversal
        // of the array (currentIndex < arraySize).
        //
        // During the first traversal, we only prepare the stack
        // with potential next greater elements.
        if (currentIndex < arraySize && !decreasingStack.empty()) {
            result[circularIndex] = decreasingStack.top();
        }
        // Push the current element into the stack so that it can
        // act as a potential next greater element for elements
        // appearing before it in the circular traversal.
        decreasingStack.push(nums[circularIndex]);
    }
    // Return the next greater element for every array position.
    return result;
}

//int main(){
//    vector<int> nums = {2, 6, 9, 8, 7, 5, 3, 1, 4};
//    vector<int> result = nextGreaterElements02(nums);
//    for(auto element : result){
//        cout << element << ", ";
//    }
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 901. Online Stock Span
// previousDaysFrequency.insert(pair<int, int>{price, daysCount}); vs previousDaysFrequency[price] = daysCount;

// previousDaysFrequency.insert(pair<int, int>{price, daysCount});
// Inserts a new key-value pair if the key does not exist.
// If the key already exists, it does not update or overwrite the existing value.
// The existing value remains unchanged.

// previousDaysFrequency[price] = daysCount;
// Inserts a new key-value pair if the key does not exist.
// If the key already exists, it updates/overwrites the existing value.

// 901. Online Stock Span
class StockSpanner {
public:
    // Stores stock prices in decreasing order.
    // Each element represents a previous stock price.
    stack<int> decreasingStack;
    // Stores the stock span associated with each stock price.
    // Key   = Stock price
    // Value = Number of consecutive days for which this price
    //         is greater than or equal to previous prices.
    unordered_map<int, int> priceSpanMap;
    // Constructor
    StockSpanner() {}
    int next(int price) {
        // Every stock price has a minimum span of 1,
        // because the current day itself is always included.
        int currentSpan = 1;
        // Remove all previous stock prices that are smaller than
        // or equal to the current price.
        //
        // Their spans can be combined with the current span because
        // the current price is greater than or equal to them.
        while (!decreasingStack.empty() && decreasingStack.top() <= price) {
            // Add the span of the previous stock price.
            // This allows us to skip multiple previous days at once.
            currentSpan += priceSpanMap[decreasingStack.top()];
            // Reset the previous price's span because its contribution
            // has already been included in the current span.
            priceSpanMap[decreasingStack.top()] = 0;
            // Remove the previous stock price from the stack.
            decreasingStack.pop();
        }
        // Push the current stock price into the stack.
        // It becomes a potential previous greater price
        // for future stock prices.
        decreasingStack.push(price);
        // Store the calculated span for the current stock price.
        priceSpanMap[price] = currentSpan;
        // Return the number of consecutive days for which
        // the stock price was less than or equal to today's price.
        return currentSpan;
    }
};

//int main(){
//    StockSpanner stockSpanner = StockSpanner();
//    vector<int> prices = {51, 35, 75, 20, 71, 38, 17, 38, 21, 47};
//    for(auto price : prices){
//        cout << stockSpanner.next(price) << " ";
//    }
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 907. Sum of Subarray Minimums
// Time Limit Exceeded
// const int MOD = 1e9 + 7;
// const int MOD = 1000000007;
// Brute Force Approach - Time Limit Exceeded
int sumSubarrayMins(vector<int>& nums) {
    // Define modulo to prevent the result from exceeding integer limits.
    const int MOD = 1000000007;
    // Store the size of the input array.
    int arraySize = nums.size();
    // Stores the sum of minimum elements of all possible subarrays.
    long long subarraysMinimumSum = 0;
    // PHASE 1: Consider every element as the starting point
    // of a subarray.
    for (int startIndex = 0; startIndex < arraySize; startIndex++) {
        // Initially, the current element itself is the minimum.
        // This represents a subarray containing only one element.
        int currentSubarrayMinimum = nums[startIndex];
        // Add the minimum of the single-element subarray.
        subarraysMinimumSum += currentSubarrayMinimum;
        // PHASE 2: Extend the subarray by moving the ending index.
        for (int endIndex = startIndex + 1; endIndex < arraySize; endIndex++) {
            // Update the minimum element of the current subarray.
            // Compare the previous minimum with the newly added element.
            currentSubarrayMinimum = min(currentSubarrayMinimum, nums[endIndex]);
            // Add the minimum of the current subarray to the total sum.
            subarraysMinimumSum += currentSubarrayMinimum;
        }
    }
    // Return the final sum modulo 10^9 + 7.
    return subarraysMinimumSum % MOD;
}

//----------------------------------------------//
// Helper function to find the index of the Next Smaller Element (NSE)
// for every element in the array.
//
// NSE[i] stores the index of the first element to the right of i
// that is smaller than nums[i].
//
// If no smaller element exists, NSE[i] stores n.
vector<int> nextSmallerElementHelper(vector<int>& nums) {
    // Monotonic increasing stack storing array indices.
    stack<int> increasingStack;
    int arraySize = nums.size();
    // Initially, assume no smaller element exists on the right.
    vector<int> nextSmallerIndices(arraySize, arraySize);
    // Traverse from right to left to find the next smaller element.
    for (int currentIndex = arraySize - 1; currentIndex >= 0; currentIndex--) {
        // Remove all elements that are greater than the current element.
        // They cannot be the next smaller element for the current index.
        while (!increasingStack.empty() && nums[increasingStack.top()] > nums[currentIndex]) {
            increasingStack.pop();
        }
        // If the stack is not empty, its top contains the index
        // of the next smaller element.
        if (!increasingStack.empty()) {
            nextSmallerIndices[currentIndex] = increasingStack.top();
        }
        // Push the current index for processing future elements.
        increasingStack.push(currentIndex);
    }
    return nextSmallerIndices;
}

// Helper function to find the index of the Previous Smaller Element (PSE)
// for every element in the array.
//
// PSE[i] stores the index of the first element to the left of i
// that is smaller than nums[i].
//
// If no smaller element exists, PSE[i] stores -1.
vector<int> previousSmallerElementHelper(vector<int>& nums) {
    int arraySize = nums.size();
    // Initially, assume no smaller element exists on the left.
    vector<int> previousSmallerIndices(arraySize, -1);
    // Monotonic increasing stack storing array indices.
    stack<int> increasingStack;
    // Traverse from left to right to find the previous smaller element.
    for (int currentIndex = 0; currentIndex < arraySize; currentIndex++) {
        // Remove elements that are greater than or equal to the current element.
        // They cannot be the previous smaller element for the current index.
        while (!increasingStack.empty() && nums[increasingStack.top()] >= nums[currentIndex]) {
            increasingStack.pop();
        }
        // If the stack is not empty, its top contains the index
        // of the previous smaller element.
        if (!increasingStack.empty()) {
            previousSmallerIndices[currentIndex] = increasingStack.top();
        }
        // Push the current index for processing future elements.
        increasingStack.push(currentIndex);
    }
    return previousSmallerIndices;
}

// Function to calculate the sum of minimum elements
// of all possible subarrays.
// left * right tells us HOW MANY subarrays have the current element as their minimum.
// nums[i] tells us WHAT VALUE that minimum contributes.
// Multiplying both gives us the TOTAL CONTRIBUTION of that element.
// Contribution = left * right * nums[i]
int sumSubarrayMins01(vector<int>& nums) {
    // Find the index of the Next Smaller Element for every element.
    vector<int> nextSmallerIndices = nextSmallerElementHelper(nums);
    for(auto item : nextSmallerIndices){
        cout << item << " ";
    }
    cout << endl;
    // Find the index of the Previous Smaller Element for every element.
    vector<int> previousSmallerIndices = previousSmallerElementHelper(nums);
    for(auto item : previousSmallerIndices){
        cout << item << " ";
    }
    cout << endl;
    int arraySize = nums.size();
    // Modulo value to prevent integer overflow in the final result.
    int mod = 1e9 + 7;
    int sumOfSubarrayMinimums = 0;
    // Calculate the contribution of every element to the final answer.
    for (int currentIndex = 0; currentIndex < arraySize; currentIndex++) {
        // Number of possible starting positions for subarrays
        // in which the current element can be the minimum.
        int leftSubarrayCount = currentIndex - previousSmallerIndices[currentIndex];
        // Number of possible ending positions for subarrays
        // in which the current element can be the minimum.
        int rightSubarrayCount = nextSmallerIndices[currentIndex] - currentIndex;
        // Total number of subarrays in which the current element
        // contributes as the minimum element.
        long long subarrayFrequency = leftSubarrayCount * rightSubarrayCount * 1LL;
        // Contribution of the current element to the final answer.
        int currentContribution = (subarrayFrequency * nums[currentIndex] * 1LL) % mod;
        // Add the current contribution to the final sum.
        sumOfSubarrayMinimums = (sumOfSubarrayMinimums + currentContribution) % mod;
    }
    return sumOfSubarrayMinimums;
}

//int main(){
//    vector<int> nums = {1, 4, 6, 7, 3, 7, 8, 1};
//    for(auto item : nums){
//        cout << item << " ";
//    }
//    cout << endl;
//    cout << sumSubarrayMins01(nums);
//    
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 2104. Sum of Subarray Ranges
long long subArrayRanges(vector<int>& nums) {
    int arraySize = nums.size();
    // Stores the sum of ranges of all possible subarrays.
    long long totalSubarrayRanges = 0;
    // Generate all possible subarrays by fixing the starting index.
    for (int startIndex = 0; startIndex < arraySize; startIndex++) {
        // Initially, the current element is both the minimum and maximum.
        int minimumElement = nums[startIndex];
        int maximumElement = nums[startIndex];
        // For a subarray containing only one element,
        // maximum - minimum = 0.
        totalSubarrayRanges += (maximumElement - minimumElement);
        // Expand the subarray by moving the ending index.
        for (int endIndex = startIndex + 1; endIndex < arraySize; endIndex++) {
            // Update the minimum element in the current subarray.
            minimumElement = min(minimumElement, nums[endIndex]);
            // Update the maximum element in the current subarray.
            maximumElement = max(maximumElement, nums[endIndex]);
            // Range of the current subarray = Maximum - Minimum.
            totalSubarrayRanges += (maximumElement - minimumElement);
        }
    }
    return totalSubarrayRanges;
}

//----------------------------------------------//
// Helper function to find the Previous Smaller Element (PSE).
// Returns the index of the nearest smaller element on the left.
// If no smaller element exists, stores -1.
vector<int> findPreviousSmallerElement(vector<int>& nums) {
    int arraySize = nums.size();
    // Stores the index of the previous smaller element for every index.
    vector<int> previousSmallerIndices(arraySize, -1);
    // Monotonic increasing stack storing array indices.
    stack<int> increasingStack;
    // Traverse from left to right.
    for (int currentIndex = 0; currentIndex < arraySize; currentIndex++) {
        // Remove elements greater than or equal to the current element.
        // They cannot be the previous strictly smaller element.
        while (!increasingStack.empty() && nums[increasingStack.top()] >= nums[currentIndex]) {
            increasingStack.pop();
        }
        // The stack top contains the index of the previous smaller element.
        if (!increasingStack.empty()) {
            previousSmallerIndices[currentIndex] = increasingStack.top();
        }
        // Push the current index for future elements.
        increasingStack.push(currentIndex);
    }
    return previousSmallerIndices;
}

// Helper function to find the Next Smaller Element (NSE).
// Returns the index of the nearest smaller element on the right.
// If no smaller element exists, stores arraySize.
vector<int> findNextSmallerElement(vector<int>& nums) {
    // Monotonic increasing stack storing array indices.
    stack<int> increasingStack;
    int arraySize = nums.size();
    // Stores the index of the next smaller element for every index.
    vector<int> nextSmallerIndices(arraySize, arraySize);
    // Traverse from right to left.
    for (int currentIndex = arraySize - 1; currentIndex >= 0; currentIndex--) {
        // Remove elements strictly greater than the current element.
        // They cannot be the next smaller or equal element.
        while (!increasingStack.empty() && nums[increasingStack.top()] > nums[currentIndex]) {
            increasingStack.pop();
        }
        // The stack top contains the index of the next smaller or equal element.
        if (!increasingStack.empty()) {
            nextSmallerIndices[currentIndex] = increasingStack.top();
        }
        // Push the current index for future elements.
        increasingStack.push(currentIndex);
    }
    return nextSmallerIndices;
}

// Helper function to find the Previous Greater Element (PGE).
// Returns the index of the nearest greater element on the left.
// If no greater element exists, stores -1.
vector<int> findPreviousGreaterElement(vector<int>& nums) {
    int arraySize = nums.size();
    // Stores the index of the previous greater element for every index.
    vector<int> previousGreaterIndices(arraySize, -1);
    // Monotonic decreasing stack storing array indices.
    stack<int> decreasingStack;
    // Traverse from left to right.
    for (int currentIndex = 0; currentIndex < arraySize; currentIndex++) {
        // Remove elements smaller than or equal to the current element.
        // They cannot be the previous strictly greater element.
        while (!decreasingStack.empty() && nums[decreasingStack.top()] <= nums[currentIndex]) {
            decreasingStack.pop();
        }
        // The stack top contains the index of the previous greater element.
        if (!decreasingStack.empty()) {
            previousGreaterIndices[currentIndex] = decreasingStack.top();
        }
        // Push the current index for future elements.
        decreasingStack.push(currentIndex);
    }
    return previousGreaterIndices;
}

// Helper function to find the Next Greater Element (NGE).
// Returns the index of the nearest greater element on the right.
// If no greater element exists, stores arraySize.
vector<int> findNextGreaterElement(vector<int>& nums) {
    // Monotonic decreasing stack storing array indices.
    stack<int> decreasingStack;
    int arraySize = nums.size();
    // Stores the index of the next greater element for every index.
    vector<int> nextGreaterIndices(arraySize, arraySize);
    // Traverse from right to left.
    for (int currentIndex = arraySize - 1; currentIndex >= 0; currentIndex--) {
        // Remove elements strictly smaller than the current element.
        // They cannot be the next greater or equal element.
        while (!decreasingStack.empty() && nums[decreasingStack.top()] < nums[currentIndex]) {
            decreasingStack.pop();
        }
        // The stack top contains the index of the next greater or equal element.
        if (!decreasingStack.empty()) {
            nextGreaterIndices[currentIndex] = decreasingStack.top();
        }
        // Push the current index for future elements.
        decreasingStack.push(currentIndex);
    }
    return nextGreaterIndices;
}

// 2104. Sum of Subarray Ranges
//
// Sum of Subarray Ranges = Sum of Subarray Maximums - Sum of Subarray Minimums
long long subArrayRanges01(vector<int>& nums) {
    // Find the Next Smaller Element for every array element.
    vector<int> nextSmallerIndices = findNextSmallerElement(nums);
    cout << endl << "*** NSE ***" << endl;
    for(auto item : nextSmallerIndices){
        cout << item << " ";
    }
    // Find the Previous Smaller Element for every array element.
    vector<int> previousSmallerIndices = findPreviousSmallerElement(nums);
    cout << endl << "*** PSE ***" << endl;
    for(auto item : previousSmallerIndices){
        cout << item << " ";
    }
    // Find the Next Greater Element for every array element.
    vector<int> nextGreaterIndices = findNextGreaterElement(nums);
    cout << endl << "*** NGE ***" << endl;
    for(auto item : nextGreaterIndices){
        cout << item << " ";
    }
    // Find the Previous Greater Element for every array element.
    vector<int> previousGreaterIndices = findPreviousGreaterElement(nums);
    cout << endl << "*** PGE ***" << endl;
    for(auto item : previousGreaterIndices){
        cout << item << " ";
    }
    cout << endl;
    int arraySize = nums.size();
    // PHASE 1: Calculate the sum of minimum elements
    // of all possible subarrays.
    long long sumOfSubarrayMinimums = 0;
    for (int currentIndex = 0; currentIndex < arraySize; currentIndex++) {
        // Number of possible starting positions for subarrays
        // where the current element is the minimum.
        long long leftSubarrayCount = currentIndex - previousSmallerIndices[currentIndex];
        // Number of possible ending positions for subarrays
        // where the current element is the minimum.
        long long rightSubarrayCount = nextSmallerIndices[currentIndex] - currentIndex;
        // Total number of subarrays where nums[currentIndex]
        // contributes as the minimum element.
        long long subarrayFrequency = leftSubarrayCount * rightSubarrayCount;
        // Calculate the total contribution of the current element.
        // Contribution = Frequency * Element Value.
        long long currentContribution = subarrayFrequency * nums[currentIndex];
        // Add the current element's contribution to the minimum sum.
        sumOfSubarrayMinimums += currentContribution;
    }
    // PHASE 2: Calculate the sum of maximum elements
    // of all possible subarrays.
    long long sumOfSubarrayMaximums = 0;
    for (int currentIndex = 0; currentIndex < arraySize; currentIndex++) {
        // Number of possible starting positions for subarrays
        // where the current element is the maximum.
        long long leftSubarrayCount = currentIndex - previousGreaterIndices[currentIndex];
        // Number of possible ending positions for subarrays
        // where the current element is the maximum.
        long long rightSubarrayCount = nextGreaterIndices[currentIndex] - currentIndex;
        // Total number of subarrays where nums[currentIndex]
        // contributes as the maximum element.
        long long subarrayFrequency = leftSubarrayCount * rightSubarrayCount;
        // Calculate the total contribution of the current element.
        // Contribution = Frequency * Element Value.
        long long currentContribution = subarrayFrequency * nums[currentIndex];
        // Add the current element's contribution to the maximum sum.
        sumOfSubarrayMaximums += currentContribution;
    }
    // PHASE 3: Calculate the sum of all subarray ranges.
    //
    // Range of a subarray = Maximum - Minimum.
    //
    // Therefore:
    // Sum of Subarray Ranges = Sum of Maximums - Sum of Minimums.
    return sumOfSubarrayMaximums - sumOfSubarrayMinimums;
}

//int main(){
//    vector<int> nums = {1, 4, 6, 7, 3, 7, 8, 1};
//    cout << subArrayRanges01(nums) << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 402. Remove K Digits
string removeKdigits(string num, int k) {
    // Store the total number of digits in the input number.
    int numberOfDigits = num.size();
    // If we need to remove all digits, the smallest possible result is "0".
    if (numberOfDigits == k) {
        return "0";
    }
    // Monotonic increasing stack:
    // Store digits in increasing order whenever possible.
    // This helps us remove larger digits that appear before smaller digits.
    stack<int> increasingDigitsStack;
    // Traverse each digit of the input number from left to right.
    for (int currentIndex = 0; currentIndex < numberOfDigits; currentIndex++) {
        // If the current digit is smaller than the digit at the top of the stack,
        // removing the previous larger digit can help create a smaller number.
        //
        // Continue removing digits while:
        // 1. The stack is not empty.
        // 2. The top digit is greater than the current digit.
        // 3. We still have digits left to remove (k != 0).
        while (!increasingDigitsStack.empty() && increasingDigitsStack.top() > num[currentIndex] && k != 0) {
            // Remove the previous larger digit.
            increasingDigitsStack.pop();
            // Decrease the number of digits that still need to be removed.
            k -= 1;
        }
        // If the stack is empty and the current digit is '0',
        // skip it to avoid leading zeros in the resulting number.
        if (increasingDigitsStack.empty() && num[currentIndex] == '0') {
            continue;
        }
        // Add the current digit to the stack.
        increasingDigitsStack.push(num[currentIndex]);
    }
    // If we still need to remove digits after processing the entire number,
    // remove digits from the end of the stack.
    //
    // This handles cases where the digits are already in increasing order
    // and the previous loop could not remove enough digits.
    while (k != 0 && !increasingDigitsStack.empty()) {
        // Remove the last digit from the stack.
        increasingDigitsStack.pop();
        // Decrease the remaining removal count.
        k -= 1;
    }
    // This string will store the final result.
    string result;
    // Extract all remaining digits from the stack.
    // Since a stack follows LIFO order, the digits are extracted
    // in reverse order.
    while (!increasingDigitsStack.empty()) {
        // Get the digit at the top of the stack.
        char currentDigit = increasingDigitsStack.top();
        // Append the digit to the result string.
        result.push_back(currentDigit);
        // Remove the processed digit from the stack.
        increasingDigitsStack.pop();
    }
    // Reverse the extracted digits to restore their original order.
    reverse(result.begin(), result.end());
    // If no digits remain, return "0".
    // Otherwise, return the final smallest number.
    return result.empty() ? "0" : result;
}

//int main(){
//    string num = "1432219";
//    cout << removeKdigits(num, 3) << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 155. Min Stack
// Time Limit Exceeded
class MinStackTimeLimitExceed {
public:
    stack<int> stk;
    stack<int> helper;
    MinStackTimeLimitExceed() {}
    
    void push(int value) {
        stk.push(value);
    }
    
    void pop() {
        if(!stk.empty()){
            stk.pop();
        }
    }
    
    int top() {
        return stk.top();
    }
    
    int getMin() {
        int minElement = INT_MAX;
        while(!stk.empty()){
            minElement = min(minElement, stk.top());
            helper.push(stk.top());
            stk.pop();
        }
        while(!helper.empty()){
            stk.push(helper.top());
            helper.pop();
        }
        return minElement;
    }
};

//----------------------------------------------//
class MinStackUsingTwoStack {
public:
    // Stores all the elements pushed into the stack.
    stack<int> mainStack;
    // Stores the minimum element at each corresponding stack position.
    // Each element represents the minimum value from the bottom
    // of the stack up to the current position.
    stack<int> minimumStack;
    MinStackUsingTwoStack() {}
    // Push the given value into the stack.
    void push(int value) {
        // Push the value into the main stack.
        mainStack.push(value);
        // If the minimum stack is empty, the current value
        // will be the minimum element.
        if (minimumStack.empty()) {
            minimumStack.push(value);
        }
        else {
            // Compare the current value with the previous minimum.
            // Store whichever value is smaller.
            // This ensures that minimumStack.top() always
            // contains the minimum element of the stack.
            minimumStack.push(min(minimumStack.top(), value));
        }
    }
    // Remove the top element from both stacks.
    void pop() {
        // Remove the top element from the main stack.
        mainStack.pop();
        // Remove the corresponding minimum value.
        // This maintains synchronization between both stacks.
        minimumStack.pop();
    }
    // Return the top element of the main stack.
    int top() {
        return mainStack.top();
    }
    // Return the minimum element currently present in the stack.
    int getMin() {
        return minimumStack.top();
    }
};

//----------------------------------------------//
class MinStackUsingVectorPair {
public:
    // Stores pairs of values:
    // first  -> Actual element pushed into the stack.
    // second -> Minimum element in the stack up to this position.
    vector<pair<int, int>> stackElements;
    MinStackUsingVectorPair() {}
    // Push the given value into the stack.
    void push(int value) {
        // If the vector is empty, the current value itself
        // will be the minimum element.
        if (stackElements.empty()) {
            stackElements.push_back(pair<int, int>{value, value});
        }
        else {
            // Store the current value along with the minimum
            // between the current value and the previous minimum.
            //
            // stackElements.back().second gives the minimum
            // element stored at the previous position.
            stackElements.push_back(
                pair<int, int>{value, min(value, stackElements.back().second)}
            );
        }
    }
    // Remove the top element from the stack.
    void pop() {
        stackElements.pop_back();
    }
    // Return the actual top element of the stack.
    int top() {
        return stackElements.back().first;
    }
    // Return the minimum element currently present in the stack.
    int getMin() {
        return stackElements.back().second;
    }
};

//int main(){
//    MinStackUsingVectorPair* minStack = new MinStackUsingVectorPair();
//    minStack->push(-2);
//    minStack->push(0);
//    minStack->push(-1);
//    cout << minStack->getMin() << endl;
//    cout << minStack->top() << endl;
//    minStack->pop();
//    cout << minStack->getMin() << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 735. Asteroid Collision
vector<int> asteroidCollision(vector<int>& asteroids) {
    // Stores the final remaining asteroids in their original order.
    vector<int> remainingAsteroids;
    // Stack helps us track asteroids that are still alive.
    stack<int> asteroidStack;
    int totalAsteroids = asteroids.size();
    // Traverse all the asteroids from left to right.
    for (int i = 0; i < totalAsteroids; i++) {
        // Tracks whether the current asteroid gets destroyed.
        bool isCurrentAsteroidDestroyed = false;
        // Get the current asteroid.
        // Positive value  -> Moving right.
        // Negative value  -> Moving left.
        int currentAsteroid = asteroids[i];
        // Collision is possible only when:
        // 1. The stack is not empty.
        // 2. The current asteroid is moving left (negative).
        //
        // This is because a collision happens when a previous
        // asteroid moves right and the current asteroid moves left.
        if (!asteroidStack.empty() && currentAsteroid < 0) {
            // Get the absolute size of the current asteroid.
            // abs() removes the negative sign.
            int currentAsteroidSize = abs(currentAsteroid);
            // Keep checking for collisions with previous asteroids.
            while (!asteroidStack.empty()) {
                // If the top asteroid is also moving left,
                // no collision is possible with the current asteroid.
                if (asteroidStack.top() < 0) {
                    break;
                }
                // Both asteroids have equal sizes.
                // Therefore, both asteroids get destroyed.
                if (asteroidStack.top() == currentAsteroidSize) {
                    // Remove the previous asteroid from the stack.
                    asteroidStack.pop();
                    // Mark the current asteroid as destroyed.
                    isCurrentAsteroidDestroyed = true;
                    // No further collision checks are required.
                    break;
                }
                // The previous asteroid is larger than the current asteroid.
                // Therefore, the current asteroid gets destroyed.
                if (asteroidStack.top() > currentAsteroidSize) {
                    // Mark the current asteroid as destroyed.
                    isCurrentAsteroidDestroyed = true;
                    // The current asteroid cannot destroy any more asteroids.
                    break;
                }
                // The current asteroid is larger than the previous asteroid.
                // Therefore, the previous asteroid gets destroyed.
                // Continue checking for another possible collision.
                asteroidStack.pop();
            }
        }
        // If the current asteroid survives all possible collisions,
        // push it into the stack.
        if (!isCurrentAsteroidDestroyed) {
            asteroidStack.push(currentAsteroid);
        }
    }
    // Transfer all surviving asteroids from the stack into the vector.
    // Stack follows LIFO order, so the elements will be reversed.
    while (!asteroidStack.empty()) {
        remainingAsteroids.push_back(asteroidStack.top());
        asteroidStack.pop();
    }
    // Restore the original left-to-right order of the asteroids.
    reverse(remainingAsteroids.begin(), remainingAsteroids.end());
    return remainingAsteroids;
}

//----------------------------------------------//
// 735. Asteroid Collision - Optimized
vector<int> asteroidCollisionOptimization(vector<int>& asteroids) {
    // Stores the asteroids that survive all collisions.
    stack<int> asteroidStack;
    // Total number of asteroids.
    int totalAsteroids = asteroids.size();
    // Traverse all asteroids from left to right.
    for (int i = 0; i < totalAsteroids; i++) {
        // Tracks whether the current asteroid gets destroyed.
        bool isCurrentAsteroidDestroyed = false;
        // Get the current asteroid.
        // Positive value -> Moving right.
        // Negative value -> Moving left.
        int currentAsteroid = asteroids[i];
        // A collision is possible only when:
        // 1. The stack is not empty.
        // 2. The current asteroid is moving left.
        if (!asteroidStack.empty() && currentAsteroid < 0) {
            // Get the absolute size of the current asteroid.
            int currentAsteroidSize = abs(currentAsteroid);
            // Check for collisions with previously surviving asteroids.
            while (!asteroidStack.empty()) {
                // If the top asteroid is moving left,
                // no collision is possible.
                if (asteroidStack.top() < 0) {
                    break;
                }
                // Both asteroids have equal sizes.
                // Therefore, both asteroids get destroyed.
                if (asteroidStack.top() == currentAsteroidSize) {
                    // Destroy the previous asteroid.
                    asteroidStack.pop();
                    // Mark the current asteroid as destroyed.
                    isCurrentAsteroidDestroyed = true;
                    break;
                }
                // Previous asteroid is larger.
                // Therefore, the current asteroid gets destroyed.
                if (asteroidStack.top() > currentAsteroidSize) {
                    isCurrentAsteroidDestroyed = true;
                    break;
                }
                // Current asteroid is larger.
                // Therefore, destroy the previous asteroid
                // and continue checking for further collisions.
                asteroidStack.pop();
            }
        }
        // If the current asteroid survives all collisions,
        // push it into the stack.
        if (!isCurrentAsteroidDestroyed) {
            asteroidStack.push(currentAsteroid);
        }
    }
    // Update the total number of surviving asteroids.
    totalAsteroids = asteroidStack.size();
    // Create a vector of the exact size required.
    vector<int> remainingAsteroids(totalAsteroids);
    // Transfer surviving asteroids into the vector.
    // Since stack follows LIFO order, insert elements
    // from the last index towards the first index.
    while (!asteroidStack.empty()) {
        remainingAsteroids[--totalAsteroids] = asteroidStack.top();
        asteroidStack.pop();
    }
    // Return the surviving asteroids in their original order.
    return remainingAsteroids;
}

//int main(){
////    vector<int> asteroids = {3, 5, -6, 2, -1, 4};
//    vector<int> asteroids = {-2, -1, 1, 2};
//    vector<int> remainingAsteroids = asteroidCollision(asteroids);
//    for(auto item : remainingAsteroids){
//        cout << item << " ";
//    }
//    cout << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// Celebrity Problem - GFG
int celebrity(vector<vector<int>>& matrix) {
    // Get the total number of people (rows and columns).
    int totalPeople = matrix.size();
    int totalColumns = matrix[0].size();
    // Consider each person as a potential celebrity.
    for (int potentialCelebrity = 0; potentialCelebrity < totalPeople; potentialCelebrity++) {
        // Tracks whether the current person fails to satisfy
        // any of the celebrity conditions.
        bool isNotCelebrity = false;
        // CONDITION 1:
        // A celebrity does not know any other person.
        // Check the entire row of the potential celebrity.
        for (int person = 0; person < totalColumns; person++) {
            // A person is considered to know themselves.
            // Ignore the diagonal element.
            if (potentialCelebrity == person) {
                continue;
            }
            // If the potential celebrity knows someone,
            // they cannot be a celebrity.
            if (matrix[potentialCelebrity][person] == 1) {
                isNotCelebrity = true;
                break;
            }
        }
        // Only check the second condition if the first condition
        // is satisfied.
        if (!isNotCelebrity) {
            // CONDITION 2:
            // Everyone else must know the potential celebrity.
            // Check the entire column of the potential celebrity.
            for (int person = 0; person < totalPeople; person++) {
                // If even one person does not know the potential celebrity,
                // they cannot be a celebrity.
                if (matrix[person][potentialCelebrity] == 0) {
                    isNotCelebrity = true;
                    break;
                }
            }
            // If both conditions are satisfied,
            // the current person is the celebrity.
            if (!isNotCelebrity) {
                return potentialCelebrity;
            }
        }
    }
    // No celebrity exists in the given matrix.
    return -1;
}

//----------------------------------------------//
// Celebrity Problem - GFG (Optimized Traversal)
int celebrity01(vector<vector<int>>& matrix) {
    // Get the total number of people (rows and columns).
    int totalPeople = matrix.size();
    int totalColumns = matrix[0].size();
    // Consider each person as a potential celebrity.
    int potentialCelebrity = 0;
    while (potentialCelebrity < totalPeople) {
        // Two pointers to check the potential celebrity's row
        // from both ends towards the center.
        int leftColumn = 0;
        int rightColumn = totalColumns - 1;
        // Tracks whether the current person fails
        // any of the celebrity conditions.
        bool isNotCelebrity = false;
        // CONDITION 1:
        // A celebrity must not know anybody else.
        // Check the current person's row from both ends.
        while (leftColumn <= rightColumn) {
            // Ignore the diagonal element because a person
            // does not need to be checked against themselves.
            if (potentialCelebrity == leftColumn) {
                leftColumn += 1;
                continue;
            }
            // Ignore the diagonal element from the right side.
            if (potentialCelebrity == rightColumn) {
                rightColumn -= 1;
                continue;
            }
            // If the potential celebrity knows either person
            // at the left or right position, they cannot
            // be a celebrity.
            if (matrix[potentialCelebrity][leftColumn] == 1 || matrix[potentialCelebrity][rightColumn] == 1) {
                isNotCelebrity = true;
                break;
            }
            // Move both pointers towards the center.
            leftColumn += 1;
            rightColumn -= 1;
        }
        // Only check the second condition if the first condition
        // is satisfied.
        if (!isNotCelebrity) {
            // Two pointers to check the potential celebrity's column
            // from the top and bottom towards the center.
            int topRow = 0;
            int bottomRow = totalPeople - 1;
            // CONDITION 2:
            // Everyone else must know the potential celebrity.
            while (topRow <= bottomRow) {
                // If either the top person or bottom person
                // does not know the potential celebrity,
                // they cannot be a celebrity.
                if (matrix[topRow][potentialCelebrity] == 0 || matrix[bottomRow][potentialCelebrity] == 0) {
                    isNotCelebrity = true;
                    break;
                }
                // Move both pointers towards the center.
                topRow += 1;
                bottomRow -= 1;
            }
            // If both conditions are satisfied,
            // the current person is the celebrity.
            if (!isNotCelebrity) {
                return potentialCelebrity;
            }
        }
        // Try the next person as a potential celebrity.
        potentialCelebrity += 1;
    }
    // No celebrity exists in the given matrix.
    return -1;
}

//----------------------------------------------//
// Celebrity Problem - GFG
// Optimized Approach: Two Pointer / Elimination Technique
int celebrityOptimize(vector<vector<int>>& matrix) {
    // Get the total number of people.
    int totalPeople = matrix.size();
    // Initialize two pointers.
    // startRow represents the first potential celebrity.
    // endRow represents the last potential celebrity.
    int startRow = 0;
    int endRow = totalPeople - 1;
    // PHASE 1: Eliminate people who cannot be celebrities.
    while (startRow < endRow) {
        // If startRow knows endRow,
        // startRow cannot be a celebrity.
        if (matrix[startRow][endRow] == 1) {
            // Eliminate startRow and move to the next person.
            startRow += 1;
        }
        else {
            // If startRow does not know endRow,
            // endRow cannot be a celebrity.
            endRow -= 1;
        }
    }
    // After elimination, both pointers meet at one person.
    // This person is our potential celebrity.
    // PHASE 2: Verify whether the potential celebrity
    // satisfies both celebrity conditions.
    for (int person = 0; person < totalPeople; person++) {
        // Ignore the diagonal element.
        if (person == startRow) {
            continue;
        }
        // CONDITION 1:
        // Everyone else must know the potential celebrity.
        //
        // CONDITION 2:
        // The potential celebrity must not know anyone else.
        if (matrix[person][startRow] == 0 || matrix[startRow][person] == 1) {
            // The potential celebrity fails at least one condition.
            return -1;
        }
    }
    // Both conditions are satisfied.
    return startRow;
}

//int main(){
//    vector<vector<int>> mat = {{0, 1, 1, 0}, {0, 0, 0, 0}, {0, 1, 0, 0}, {1, 1, 0, 0}};
//    cout << celebrityOptimize(mat) << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 146. LRU Cache
class DoublyLinkedListNode {
public:
    int key, value;
    // Pointer to the previous node in the doubly linked list.
    DoublyLinkedListNode* previous;
    // Pointer to the next node in the doubly linked list.
    DoublyLinkedListNode* next;
    // Default constructor.
    DoublyLinkedListNode() : key(0), value(0), previous(nullptr), next(nullptr) {}
    // Parameterized constructor to initialize key and value.
    DoublyLinkedListNode(int key, int value) : key(key), value(value), previous(nullptr), next(nullptr) {}
};

// Helper function to print all values in the doubly linked list.
void printDoublyLinkedList(DoublyLinkedListNode* head) {
    // Start traversal from the head node.
    DoublyLinkedListNode* currentNode = head;
    cout << endl;
    // Traverse the linked list until the end.
    while (currentNode != nullptr) {
        // Print the value stored in the current node.
        cout << currentNode->value << " -> ";
        // Move to the next node.
        currentNode = currentNode->next;
    }
    cout << endl;
}

class LRUCache {
public:
    // Maximum number of key-value pairs the cache can store.
    int capacity = 0;
    // Head points to the most recently used node.
    DoublyLinkedListNode* head = nullptr;
    // Tail points to the least recently used node.
    DoublyLinkedListNode* tail = nullptr;
    // Hash Map stores:
    // Key   -> Cache key.
    // Value -> Address of the corresponding doubly linked list node.
    //
    // This allows us to find any node in O(1) average time.
    unordered_map<int, DoublyLinkedListNode*> cacheMap;
    // Tracks the current number of nodes present in the cache.
    int currentSize = 0;
    // Constructor to initialize the cache capacity.
    LRUCache(int capacity) {
        this->capacity = capacity;
    }
    // Retrieve the value associated with the given key.
    int get(int key) {
        // Check whether the requested key exists in the cache.
        if (cacheMap.count(key)) {
            // Get the address of the node associated with the key.
            DoublyLinkedListNode* currentNode = cacheMap[key];
            // Store the next and previous nodes of the current node.
            DoublyLinkedListNode* nextNode = currentNode->next;
            DoublyLinkedListNode* previousNode = currentNode->previous;
            // CASE 1: Current node is already the HEAD.
            if (previousNode == nullptr) {
                // The node is already the most recently used node.
                // No rearrangement is required.
                return currentNode->value;
            }
            // CASE 2: Current node is in the MIDDLE.
            //
            // Both previous and next nodes exist.
            // Disconnect the current node from its existing position.
            else if (nextNode != nullptr && previousNode != nullptr) {
                // Connect the previous node directly to the next node.
                previousNode->next = nextNode;
                // Update the previous pointer of the next node.
                nextNode->previous = previousNode;
                // Move the current node to the beginning of the list.
                currentNode->next = head;
                // Make the old head point back to the current node.
                head->previous = currentNode;
                // Since this node becomes the new head,
                // its previous pointer must be nullptr.
                currentNode->previous = nullptr;
                // Update the head pointer.
                head = currentNode;
            }
            // CASE 3: Current node is the TAIL.
            //
            // The next pointer is nullptr, which means
            // this node is the least recently used node.
            else if (nextNode == nullptr) {
                // Move the tail pointer to the previous node.
                tail = previousNode;
                // Disconnect the previous node from the current node.
                previousNode->next = nullptr;
                // Move the current node to the beginning of the list.
                currentNode->next = head;
                // Make the old head point back to the current node.
                head->previous = currentNode;
                // The new head should not have a previous node.
                currentNode->previous = nullptr;
                // Update the head pointer.
                head = currentNode;
            }
            // Return the value stored in the requested node.
            return currentNode->value;
        }
        // If the key does not exist in the cache, return -1.
        return -1;
    }
    // Insert a new key-value pair or update an existing key.
    void put(int key, int value) {
        // CASE 1: Key already exists in the cache.
        if (cacheMap.count(key)) {
            // Update the value of the existing node.
            cacheMap[key]->value = value;
            // Get the address of the existing node.
            DoublyLinkedListNode* currentNode = cacheMap[key];
            // Store the next and previous nodes.
            DoublyLinkedListNode* nextNode = currentNode->next;
            DoublyLinkedListNode* previousNode = currentNode->previous;
            // CASE 1.1: Current node is already the HEAD.
            if (previousNode == nullptr) {
                // It is already the most recently used node.
                // No rearrangement is required.
                return;
            }
            // CASE 1.2: Current node is in the MIDDLE.
            else if (nextNode != nullptr && previousNode != nullptr) {
                // Disconnect the current node from its existing position.
                previousNode->next = nextNode;
                nextNode->previous = previousNode;
                // Move the current node to the beginning of the list.
                currentNode->next = head;
                head->previous = currentNode;
                // Update the previous pointer of the current node.
                currentNode->previous = nullptr;
                // Update the head pointer.
                head = currentNode;
            }
            // CASE 1.3: Current node is the TAIL.
            else if (nextNode == nullptr) {
                // Update the tail pointer to the previous node.
                tail = previousNode;
                // Disconnect the current node from the tail position.
                previousNode->next = nullptr;
                // Move the current node to the beginning of the list.
                currentNode->next = head;
                head->previous = currentNode;
                // The new head should have no previous node.
                currentNode->previous = nullptr;
                // Update the head pointer.
                head = currentNode;
            }
        }
        // CASE 2: Key does not exist in the cache.
        else {
            // Create a new doubly linked list node
            // containing the given key and value.
            DoublyLinkedListNode* newNode = new DoublyLinkedListNode(key, value);
            // Store the new node's address in the Hash Map.
            cacheMap[key] = newNode;
            // If the linked list is empty,
            // the new node becomes both head and tail.
            if (head == nullptr) {
                head = newNode;
                tail = newNode;
            }
            else {
                // Insert the new node at the beginning of the list.
                // The new node becomes the most recently used node.
                newNode->next = head;
                // Make the previous head point back to the new node.
                head->previous = newNode;
                // Update the head pointer.
                head = newNode;
            }
            // Increase the current number of nodes in the cache.
            currentSize += 1;
            // Check whether the cache has exceeded its capacity.
            if (currentSize > capacity) {
                // Reduce the current size because one node will be removed.
                currentSize -= 1;
                // Get the address of the least recently used node.
                DoublyLinkedListNode* leastRecentlyUsedNode = tail;
                // Move the tail pointer to the previous node.
                tail = leastRecentlyUsedNode->previous;
                // The new tail node should not point to any next node.
                tail->next = nullptr;
                // Disconnect the old tail node from the linked list.
                leastRecentlyUsedNode->previous = nullptr;
                // Remove the evicted node's key from the Hash Map.
                cacheMap.erase(leastRecentlyUsedNode->key);
                // Free the memory occupied by the evicted node.
                delete leastRecentlyUsedNode;
            }
        }
    }
};

//int main(){
//    LRUCache* lruCache = new LRUCache(2);
//    lruCache->put(1, 1);
//    lruCache->put(2, 2);
////    lruCache->put(3, 3);
////    lruCache->put(4, 4);
////    lruCache->put(5, 5);
//    printDoublyLinkedList(lruCache->head);
//    cout << lruCache->get(1);
//    printDoublyLinkedList(lruCache->head);
////    cout << lruCache->get(2);
//    printDoublyLinkedList(lruCache->head);
//    lruCache->put(3, 3);
//    printDoublyLinkedList(lruCache->head);
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// LeetCode 460. LFU (Least Frequently Used) Cache
// Stores key-value pairs and evicts the entry with the lowest access frequency.
// Ties in frequency are broken by evicting the least recently used entry.
class CacheNode {
public:
    int key;
    int value;
    int frequency;          // Number of times this entry has been accessed
    CacheNode* nextNode;    // Pointer to the next node in the doubly linked list
    CacheNode* previousNode;// Pointer to the previous node in the doubly linked list
    // Default constructor
    CacheNode() : key(0), value(0), frequency(0), nextNode(nullptr), previousNode(nullptr) {}
    // Constructor for a newly inserted node (starts with frequency = 1)
    CacheNode(int key, int value) : key(key), value(value), frequency(1), nextNode(nullptr), previousNode(nullptr) {}
};

class FrequencyList {
public:
    CacheNode* headNode; // Front of the list: most recently used node at this frequency
    CacheNode* tailNode; // Back of the list: least recently used node at this frequency
    FrequencyList() : headNode(nullptr), tailNode(nullptr) {}
    FrequencyList(CacheNode* headNode, CacheNode* tailNode): headNode(headNode), tailNode(tailNode) {}
};

// Prints node values starting from a given list head pointer
void printList(CacheNode* headNode) {
    CacheNode* currentNode = headNode;
    cout << endl;
    while (currentNode != nullptr) {
        cout << currentNode->value << " -> ";
        currentNode = currentNode->nextNode;
    }
    cout << endl;
}

class LFUCache {
public:
    int maxCapacity;                      // Maximum number of entries allowed in the cache
    int minFrequency;                     // Lowest frequency currently present in the cache
    int currentSize;                      // Current number of entries stored in the cache
    map<int, CacheNode*> keyNodeMap;      // Maps key -> corresponding CacheNode pointer
    map<int, FrequencyList*> freqListMap; // Maps frequency -> doubly linked list of nodes with that frequency
    // Initializes LFUCache with a given capacity
    LFUCache(int capacity) {
        this->maxCapacity = capacity;
        currentSize = 0;
        minFrequency = 0;
    }
    // Returns the value for `key` if present (and increments its frequency), else -1
    int get(int key) {
        // Nothing can be retrieved if capacity is non-positive
        if (maxCapacity <= 0) {
            return -1;
        }
        // Check if the key exists in the cache
        if (keyNodeMap.count(key)) {
            CacheNode* currentNode = keyNodeMap[key];
            int oldFrequency = currentNode->frequency;
            FrequencyList* oldFrequencyList = freqListMap[oldFrequency];
            CacheNode* previousNode = currentNode->previousNode;
            CacheNode* nextNode = currentNode->nextNode;
            // Case 1: currentNode is at the head of its frequency list
            if (previousNode == nullptr) {
                oldFrequencyList->headNode = nextNode;
                if (nextNode != nullptr) {
                    // Promote nextNode to become the new head
                    nextNode->previousNode = nullptr;
                } else {
                    // currentNode was the only node in this list; clear tailNode and erase the empty bucket
                    oldFrequencyList->tailNode = nullptr;
                    freqListMap.erase(oldFrequency);
                    // If this was the minimum frequency bucket, increment minFrequency
                    if (minFrequency == oldFrequency) {
                        minFrequency += 1;
                    }
                }
            }
            // Case 2: currentNode is in the middle between two nodes
            else if (nextNode != nullptr && previousNode != nullptr) {
                previousNode->nextNode = nextNode;
                nextNode->previousNode = previousNode;
            }
            // Case 3: currentNode is at the tail of its frequency list
            else if (nextNode == nullptr) {
                previousNode->nextNode = nullptr;
                oldFrequencyList->tailNode = previousNode;
            }
            // Detach links and increment currentNode's frequency
            currentNode->previousNode = nullptr;
            currentNode->nextNode = nullptr;
            currentNode->frequency += 1;
            // Insert currentNode at the head of the (oldFrequency + 1) list
            FrequencyList* nextFrequencyList = freqListMap[currentNode->frequency];
            if (nextFrequencyList == nullptr) {
                // Create a new frequency list with currentNode as both head and tail
                freqListMap[currentNode->frequency] = new FrequencyList(currentNode, currentNode);
            } else {
                // Link currentNode before the current headNode
                currentNode->nextNode = nextFrequencyList->headNode;
                nextFrequencyList->headNode->previousNode = currentNode;
                nextFrequencyList->headNode = currentNode;
            }
            return currentNode->value;
        }
        // Key not found
        return -1;
    }
    // Inserts a new key-value pair or updates an existing key's value
    void put(int key, int value) {
        // Ignore operations if capacity is non-positive
        if (maxCapacity <= 0) {
            return;
        }
        // Branch 1: Key already exists — update value and move node to frequency + 1
        if (keyNodeMap.count(key)) {
            CacheNode* currentNode = keyNodeMap[key];
            int oldFrequency = currentNode->frequency;
            FrequencyList* oldFrequencyList = freqListMap[oldFrequency];
            // Update value in place
            currentNode->value = value;
            CacheNode* previousNode = currentNode->previousNode;
            CacheNode* nextNode = currentNode->nextNode;
            // Unlink currentNode when it is at the head
            if (previousNode == nullptr) {
                oldFrequencyList->headNode = nextNode;
                if (nextNode != nullptr) {
                    nextNode->previousNode = nullptr;
                } else {
                    oldFrequencyList->tailNode = nullptr;
                    freqListMap.erase(oldFrequency);
                    if (minFrequency == oldFrequency) {
                        minFrequency += 1;
                    }
                }
            }
            // Unlink currentNode when it is in the middle
            else if (nextNode != nullptr && previousNode != nullptr) {
                previousNode->nextNode = nextNode;
                nextNode->previousNode = previousNode;
            }
            // Unlink currentNode when it is at the tail
            else if (nextNode == nullptr) {
                previousNode->nextNode = nullptr;
                oldFrequencyList->tailNode = previousNode;
            }
            // Reset pointers and increment frequency
            currentNode->previousNode = nullptr;
            currentNode->nextNode = nullptr;
            currentNode->frequency += 1;
            // Insert into the new frequency list at the head
            FrequencyList* nextFrequencyList = freqListMap[currentNode->frequency];
            if (nextFrequencyList == nullptr) {
                freqListMap[currentNode->frequency] = new FrequencyList(currentNode, currentNode);
            } else {
                currentNode->nextNode = nextFrequencyList->headNode;
                nextFrequencyList->headNode->previousNode = currentNode;
                nextFrequencyList->headNode = currentNode;
            }
        }
        // Branch 2: New key — evict if full, then insert with frequency = 1
        else {
            // Evict the least recently used node from the minFrequency list if at capacity
            if (currentSize == maxCapacity) {
                FrequencyList* minFrequencyList = freqListMap[minFrequency];
                CacheNode* nodeToEvict = minFrequencyList->tailNode;
                CacheNode* previousNode = nodeToEvict->previousNode;
                if (previousNode != nullptr) {
                    // Update tailNode to the preceding node
                    previousNode->nextNode = nullptr;
                    minFrequencyList->tailNode = previousNode;
                } else {
                    // nodeToEvict was the only node in minFrequency; clear pointers and remove bucket
                    minFrequencyList->headNode = nullptr;
                    minFrequencyList->tailNode = nullptr;
                    freqListMap.erase(minFrequency);
                }
                // Clean up node pointers, erase map entry, free memory, and update size
                nodeToEvict->previousNode = nullptr;
                nodeToEvict->nextNode = nullptr;
                keyNodeMap.erase(nodeToEvict->key);
                delete nodeToEvict;
                currentSize -= 1;
            }
            // Allocate new node with frequency = 1 and reset minFrequency to 1
            CacheNode* newNode = new CacheNode(key, value);
            minFrequency = 1;
            keyNodeMap[key] = newNode;
            currentSize += 1;
            // Insert newNode at the head of the frequency-1 list
            FrequencyList* freqOneList = freqListMap[1];
            if (freqOneList == nullptr) {
                freqListMap[1] = new FrequencyList(newNode, newNode);
            } else {
                newNode->nextNode = freqOneList->headNode;
                freqOneList->headNode->previousNode = newNode;
                freqOneList->headNode = newNode;
            }
        }
    }
};

// Safely prints the list for a given frequency if that bucket exists
void printFreqBucket(LFUCache* lfuCache, int frequency) {
    if (lfuCache->freqListMap.count(frequency) && lfuCache->freqListMap[frequency] != nullptr) {
        printList(lfuCache->freqListMap[frequency]->headNode);
    } else {
        cout << endl << "[Frequency " << frequency << " list is empty]" << endl;
    }
}

//int main() {
//    LFUCache* lfuCache = new LFUCache(2);
//    // Insert keys 1 and 2; both start at frequency 1 (2 is headNode, 1 is tailNode)
//    lfuCache->put(1, 1);
//    lfuCache->put(2, 2);
//    printFreqBucket(lfuCache, 1);
//    // Access key 1 -> returns 1 and moves key 1 from frequency 1 to frequency 2
//    cout << lfuCache->get(1) << endl;
//    printFreqBucket(lfuCache, 1);
//    printFreqBucket(lfuCache, 2);
//    // Cache is at capacity 2 -> evicts tailNode at minFrequency (key 2), then inserts key 3 at freq 1
//    lfuCache->put(3, 3);
//    printFreqBucket(lfuCache, 1);
//    printFreqBucket(lfuCache, 2);
//    // Key 2 was evicted -> returns -1
//    cout << lfuCache->get(2) << endl;
//    printFreqBucket(lfuCache, 1);
//    printFreqBucket(lfuCache, 2);
//    // Access key 3 -> returns 3 and moves key 3 from frequency 1 to frequency 2
//    cout << lfuCache->get(3) << endl;
//    // printFreqBucket(lfuCache, 1);
//    printFreqBucket(lfuCache, 2);
//    // lfuCache->put(4, 4);
//    // printFreqBucket(lfuCache, 1);
//    // printFreqBucket(lfuCache, 2);
//    delete lfuCache;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
