#include <iostream>
#include <map>
#include <set>
#include <sstream>
using namespace std;
//----------------------------------------------//----------------------------------------------//
struct TreeNode{
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(): val(0), left(nullptr), right(nullptr){}
    TreeNode(int val): val(val), left(nullptr), right(nullptr){}
    TreeNode(int val, TreeNode* left, TreeNode* right): val(val), left(left), right(right){}
};

//----------------------------------------------//----------------------------------------------//
// 102. Binary Tree Level Order Traversal
vector<vector<int>> levelOrder(TreeNode* root) {
    vector<vector<int>> levelOrderTraversal;
    if(root == nullptr){
        return levelOrderTraversal;
    }
    vector<int> currentLevel;
    queue<TreeNode*> todo;
    todo.push(root);
    todo.push(nullptr);
    while(!todo.empty()){
        TreeNode* front = todo.front();
        todo.pop();
        if(front == nullptr){
            levelOrderTraversal.push_back(currentLevel);
            currentLevel.clear();
            if(todo.empty()){
                break;
            }
            todo.push(nullptr);
            continue;
        }
        currentLevel.push_back(front->val);
        if(front->left != nullptr){
            todo.push(front->left);
        }
        if(front->right != nullptr){
            todo.push(front->right);
        }
    }
    return levelOrderTraversal;
}

//----------------------------------------------//
vector<vector<int>> levelOrderTuf(TreeNode* root) {
    vector<vector<int>> levelOrderTraversal;
    if(root == nullptr){
        return levelOrderTraversal;
    }
    queue<TreeNode*> todo;
    todo.push(root);
    while(!todo.empty()){
        vector<int> currentLevel;
        int queueSize = todo.size();
        for(int index = 1; index <= queueSize; index++){
            TreeNode* frontNode = todo.front();
            todo.pop();
            currentLevel.push_back(frontNode->val);
            if(frontNode->left != nullptr){
                todo.push(frontNode->left);
            }
            if(frontNode->right != nullptr){
                todo.push(frontNode->right);
            }
        }
        levelOrderTraversal.push_back(currentLevel);
    }
    return levelOrderTraversal;
}

//int main(){
//    TreeNode* root = new TreeNode(3);
//    root->left = new TreeNode(9);
//    root->right = new TreeNode(20);
//    root->right->left = new TreeNode(15);
//    root->right->right = new TreeNode(7);
//    vector<vector<int>> levelOrderTraversal = levelOrderTuf(root);
//    for(auto level : levelOrderTraversal){
//        for(auto item : level){
//            cout << item << ", ";
//        }
//        cout << endl;
//    }
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 662. Maximum Width of Binary Tree
//
// 0-based indexing:
// Left Child  = 2 * Index + 1
// Right Child = 2 * Index + 2
// Root Index  = 0
//
// 1-based indexing:
// Left Child  = 2 * Index
// Right Child = 2 * Index + 1
// Root Index  = 1
int widthOfBinaryTree(TreeNode* root)
{
    // If the tree is empty, its maximum width is 0.
    if (root == nullptr)
    {
        return 0;
    }
    // Stores the maximum width encountered across all levels.
    int maximumWidth = 0;
    // Performs level-order traversal (BFS).
    //
    // Each queue element contains:
    // 1. A pointer to the current tree node.
    // 2. The node's position in the conceptual complete binary tree.
    //
    // We maintain positions because simply counting the actual
    // nodes at a level would not account for gaps between nodes.
    queue<pair<TreeNode*, int>> nodeQueue;
    // The root node starts at position 0 (0-based indexing).
    nodeQueue.push({root, 0});
    // Process the tree level by level.
    while (!nodeQueue.empty())
    {
        // Number of nodes present at the current level.
        //
        // We store this separately because we want to process
        // only the nodes belonging to the current level.
        int levelSize = nodeQueue.size();
        // Store the position of the first node at this level.
        //
        // WHY?
        // We subtract this value from every node's original position
        // to normalize positions and prevent integer overflow.
        //
        // This makes the first node's position at every level 0.
        int minimumPositionAtLevel = nodeQueue.front().second;
        // Store the normalized positions of the first and last
        // nodes at the current level.
        int firstNodePosition, lastNodePosition;
        // Process all nodes belonging to the current level.
        for (int i = 0; i < levelSize; i++)
        {
            // Calculate the current node's normalized position.
            //
            // WHY NORMALIZE?
            //
            // Node positions can become extremely large in a
            // sparse or skewed binary tree.
            //
            // Subtracting the first node's position ensures that
            // positions start from 0 at every level.
            //
            // This keeps the position values smaller and helps
            // prevent integer overflow.
            long long currentPosition = nodeQueue.front().second - minimumPositionAtLevel;
            // Get the current node from the front of the queue.
            TreeNode* currentNode = nodeQueue.front().first;
            // Remove the current node because we are processing it.
            nodeQueue.pop();
            // The first node in this level has the smallest
            // position among the nodes at this level.
            //
            // Save its normalized position to calculate the width.
            if (i == 0)
            {
                firstNodePosition = currentPosition;
            }
            // The last node in this level has the largest
            // position among the nodes at this level.
            //
            // Save its normalized position to calculate the width.
            if (i == levelSize - 1)
            {
                lastNodePosition = currentPosition;
            }
            // If a left child exists, add it to the queue.
            //
            // Using 0-based indexing:
            // Left Child Position = 2 * Parent Position + 1
            //
            // We use currentPosition instead of the original
            // position because we have normalized the positions.
            if (currentNode->left)
            {
                nodeQueue.push({currentNode->left, 2 * currentPosition + 1});
            }

            // If a right child exists, add it to the queue.
            //
            // Using 0-based indexing:
            // Right Child Position = 2 * Parent Position + 2
            if (currentNode->right)
            {
                nodeQueue.push({currentNode->right, 2 * currentPosition + 2});
            }
        }
        // Calculate the width of the current level.
        //
        // Width = Last Node Position - First Node Position + 1
        //
        // WHY ADD 1?
        // Because positions are 0-based and both endpoints
        // are included in the width.
        //
        // IMPORTANT:
        // We calculate the width using positions rather than
        // the number of actual nodes because missing nodes
        // between two existing nodes must also be counted.
        maximumWidth = max(maximumWidth, (int)(lastNodePosition - firstNodePosition + 1));
    }
    // Return the maximum width found across all levels.
    return maximumWidth;
}

//int main(){
//    TreeNode* root = new TreeNode(1);
//    root->left = new TreeNode(3);
//    root->right = new TreeNode(2);
//    root->left->left = new TreeNode(5);
//    root->right->right = new TreeNode(9);
//    root->left->left->left = new TreeNode(6);
//    root->right->right->left = new TreeNode(7);
//    cout << widthOfBinaryTree(root) << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 199. Binary Tree Right Side View
//
// Approach: Level Order Traversal (BFS)
//
// The right-side view contains the rightmost node
// visible at every level of the binary tree.
vector<int> rightSideView(TreeNode* root)
{
    // Stores the values of nodes visible from the right side.
    vector<int> rightSideViewNodes;
    // If the tree is empty, there are no visible nodes.
    if (root == nullptr)
    {
        return rightSideViewNodes;
    }
    // Create a queue to perform level-order traversal (BFS).
    //
    // We use a queue because BFS processes nodes level by level.
    queue<TreeNode*> nodeQueue;
    // Start the traversal by inserting the root node.
    nodeQueue.push(root);
    // Continue until all levels of the tree have been processed.
    while (!nodeQueue.empty())
    {
        // Get the number of nodes present at the current level.
        //
        // WHY?
        // We need this value to identify when we have reached
        // the last node of the current level.
        //
        // Storing it separately ensures that we process only
        // the nodes belonging to the current level in this iteration.
        int levelSize = nodeQueue.size();
        // Process all nodes belonging to the current level.
        for (int nodeIndex = 0; nodeIndex < levelSize; nodeIndex++)
        {
            // Get the front node from the queue.
            TreeNode* currentNode = nodeQueue.front();
            // Remove the current node because we are processing it.
            nodeQueue.pop();
            // The last node processed at each level is the
            // rightmost node because we insert left children
            // before right children into the queue.
            //
            // Therefore, this node will be visible from the right side.
            if (nodeIndex == levelSize - 1)
            {
                rightSideViewNodes.push_back(currentNode->val);
            }
            // If the left child exists, add it to the queue.
            //
            // We process left children first so that the rightmost
            // node of the level is processed last.
            if (currentNode->left != nullptr)
            {
                nodeQueue.push(currentNode->left);
            }
            // If the right child exists, add it to the queue.
            //
            // Right children are inserted after left children,
            // ensuring that the rightmost node is processed last.
            if (currentNode->right != nullptr)
            {
                nodeQueue.push(currentNode->right);
            }
        }
    }
    // Return the values of all rightmost nodes, one from each level.
    return rightSideViewNodes;
}

//----------------------------------------------//
// 199. Binary Tree Right Side View
//
// Approach: BFS + Map + Level Indexing
//
// We perform level-order traversal and maintain a map
// where the key represents the level and the value
// represents the rightmost node's value at that level.
vector<int> rightSideViewUsingRowIndex(TreeNode* root)
{
    // Stores the values of nodes visible from the right side.
    vector<int> rightSideViewNodes;
    // If the tree is empty, there are no visible nodes.
    if (root == nullptr)
    {
        return rightSideViewNodes;
    }
    // Stores the rightmost node's value at each level.
    //
    // Key   = Level of the node.
    // Value = Value of the rightmost node at that level.
    //
    // WHY MAP?
    // A map stores keys in sorted order.
    // Therefore, when we iterate over it later, we get
    // the node values in top-to-bottom level order.
    map<int, int> rightmostNodeAtLevel;
    // Queue stores a pair containing:
    // 1. TreeNode* : Pointer to the current tree node.
    // 2. int       : Level (row index) of the current node.
    //
    // We use BFS because we need to process nodes level by level.
    queue<pair<TreeNode*, int>> nodeQueue;
    // The root node belongs to level 0.
    nodeQueue.push({root, 0});
    // Continue until all nodes have been processed.
    while (!nodeQueue.empty())
    {
        // Get the number of nodes present at the current level.
        //
        // We store this separately to ensure that we process
        // only the nodes belonging to the current level.
        int levelSize = nodeQueue.size();
        // Process all nodes at the current level.
        for (int nodeIndex = 0; nodeIndex < levelSize; nodeIndex++)
        {
            // Get the level of the front node in the queue.
            int currentLevel = nodeQueue.front().second;
            // Get the current node from the queue.
            TreeNode* currentNode = nodeQueue.front().first;
            // Remove the current node because we are processing it.
            nodeQueue.pop();
            // Update the rightmost node's value for this level.
            //
            // WHY DOES THIS WORK?
            //
            // We insert the left child first and the right child
            // second into the queue.
            //
            // Therefore, nodes at each level are processed
            // from left to right.
            //
            // Every time we encounter a node at the same level,
            // we overwrite the previous value in the map.
            //
            // Consequently, after processing the entire level,
            // the map contains the rightmost node's value.
            rightmostNodeAtLevel[currentLevel] = currentNode->val;
            // If the left child exists, insert it into the queue.
            //
            // Its level will be one greater than its parent's level.
            if (currentNode->left != nullptr)
            {
                nodeQueue.push({currentNode->left, currentLevel + 1});
            }

            // If the right child exists, insert it into the queue.
            //
            // Its level will also be one greater than its parent's level.
            if (currentNode->right != nullptr)
            {
                nodeQueue.push({currentNode->right, currentLevel + 1});
            }
        }
    }
    // Iterate through the map to collect the rightmost node
    // values in top-to-bottom level order.
    //
    // WHY?
    // The map automatically maintains keys in ascending order.
    // Since the keys represent levels (0, 1, 2, 3...),
    // the values are collected in the correct order.
    for (auto levelEntry : rightmostNodeAtLevel)
    {
        rightSideViewNodes.push_back(levelEntry.second);
    }
    // Return the right-side view of the binary tree.
    return rightSideViewNodes;
}

//----------------------------------------------//
// 199. Binary Tree Right Side View
//
// Approach: DFS (Depth First Search)
//
// We traverse the binary tree using DFS, visiting the RIGHT child
// before the LEFT child.
//
// This ensures that the first node we encounter at every level
// is the rightmost node visible from the right side.
void rightSideViewDFSHelper(TreeNode* currentNode, vector<int>& rightSideViewNodes,int currentDepth)
{
    // Base case:
    // If the current node is NULL, there is nothing to process.
    if (currentNode == nullptr)
    {
        return;
    }
    // Check whether we are visiting this depth for the first time.
    //
    // WHY?
    // Since we traverse the RIGHT subtree before the LEFT subtree,
    // the first node encountered at any depth is the rightmost node
    // visible from that depth.
    //
    // The vector size represents the number of levels for which
    // we have already stored a right-side view node.
    //
    // If vector size < currentDepth, it means we haven't stored
    // a node for the current depth yet.
    if (rightSideViewNodes.size() < currentDepth)
    {
        // Store the first node encountered at this depth.
        rightSideViewNodes.push_back(currentNode->val);
    }
    // FIRST: Explore the right subtree.
    //
    // We visit the right child first so that rightmost nodes
    // get the opportunity to be stored before left-side nodes.
    //
    // Move to the next depth by increasing currentDepth by 1.
    rightSideViewDFSHelper(currentNode->right, rightSideViewNodes,currentDepth + 1);
    // SECOND: Explore the left subtree.
    //
    // If no node was found at this depth through the right subtree,
    // the first available node from the left subtree will be stored.
    //
    // However, if a node has already been stored at this depth,
    // the condition above will prevent it from being overwritten.
    rightSideViewDFSHelper(currentNode->left, rightSideViewNodes, currentDepth + 1);
}

vector<int> rightSideViewDFS(TreeNode* root)
{
    // Stores the rightmost visible node at each depth.
    vector<int> rightSideViewNodes;
    // Start DFS traversal from the root at depth 1.
    //
    // We use depth 1 for the root because the first level
    // of the binary tree is considered level 1 in this approach.
    rightSideViewDFSHelper(root, rightSideViewNodes, 1);
    // Return the right-side view of the binary tree.
    return rightSideViewNodes;
}


//int main(){
//    TreeNode* root = new TreeNode(1);
//    root->left = new TreeNode(2);
//    root->right = new TreeNode(3);
//    root->left->left = new TreeNode(4);
//    root->left->left->left = new TreeNode(5);
//    root->left->left->right = new TreeNode(6);
//    vector<int> rightView = rightSideViewDFS(root);
//    for(auto item : rightView){
//        cout << item << " ";
//    }
//    cout << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// Left View of Binary Tree - GFG
//
// Approach: BFS (Level Order Traversal)
//
// The left view contains the leftmost node visible
// at every level of the binary tree.
vector<int> leftView(TreeNode* root)
{
    // Stores the values of nodes visible from the left side.
    vector<int> leftSideViewNodes;
    // If the tree is empty, there are no visible nodes.
    if (root == nullptr)
    {
        return leftSideViewNodes;
    }
    // Create a queue to perform level-order traversal (BFS).
    //
    // BFS processes all nodes at the current level
    // before moving to the next level.
    queue<TreeNode*> nodeQueue;
    // Start the traversal by inserting the root node.
    nodeQueue.push(root);
    // Continue until all levels of the tree have been processed.
    while (!nodeQueue.empty())
    {
        // Get the number of nodes present at the current level.
        //
        // WHY?
        // We need this value to identify the first node
        // belonging to the current level.
        //
        // Storing it separately ensures that we process
        // only the nodes belonging to this level.
        int levelSize = nodeQueue.size();
        // Process all nodes belonging to the current level.
        for (int nodeIndex = 0; nodeIndex < levelSize; nodeIndex++)
        {
            // Get the front node from the queue.
            TreeNode* currentNode = nodeQueue.front();
            // Remove the current node because we are processing it.
            nodeQueue.pop();
            // The first node processed at each level is the
            // leftmost node because we insert left children
            // before right children into the queue.
            //
            // Therefore, this node will be visible from the left side.
            if (nodeIndex == 0)
            {
                leftSideViewNodes.push_back(currentNode->val);
            }
            // If the left child exists, add it to the queue.
            //
            // We insert the left child first so that it gets
            // processed before the right child at the next level.
            if (currentNode->left != nullptr)
            {
                nodeQueue.push(currentNode->left);
            }
            // If the right child exists, add it to the queue.
            //
            // The right child is inserted after the left child,
            // maintaining left-to-right processing at each level.
            if (currentNode->right != nullptr)
            {
                nodeQueue.push(currentNode->right);
            }
        }
    }
    // Return the values of all leftmost nodes, one from each level.
    return leftSideViewNodes;
}

//----------------------------------------------//
// Left View of Binary Tree - GFG
//
// Approach: BFS + Map + Level Indexing
//
// We perform level-order traversal and maintain a map
// where the key represents the level and the value
// represents the leftmost node's value at that level.
vector<int> leftViewUsingRowIndex(TreeNode* root)
{
    // Stores the values of nodes visible from the left side.
    vector<int> leftSideViewNodes;
    // If the tree is empty, there are no visible nodes.
    if (root == nullptr)
    {
        return leftSideViewNodes;
    }
    // Stores the leftmost node's value at each level.
    //
    // Key   = Level of the node.
    // Value = Value of the leftmost node at that level.
    //
    // WHY MAP?
    // A map stores keys in sorted order.
    // Therefore, while iterating over it later,
    // we get node values in top-to-bottom level order.
    map<int, int> leftmostNodeAtLevel;
    // Queue stores a pair containing:
    // 1. TreeNode* : Pointer to the current tree node.
    // 2. int       : Level (row index) of the current node.
    //
    // We use BFS because we need to process nodes level by level.
    queue<pair<TreeNode*, int>> nodeQueue;
    // The root node belongs to level 0.
    nodeQueue.push({root, 0});
    // Continue until all nodes have been processed.
    while (!nodeQueue.empty())
    {
        // Get the number of nodes present at the current level.
        //
        // We store this separately to ensure that we process
        // only the nodes belonging to the current level.
        int levelSize = nodeQueue.size();
        // Process all nodes belonging to the current level.
        for (int nodeIndex = 0; nodeIndex < levelSize; nodeIndex++)
        {
            // Get the level of the front node in the queue.
            int currentLevel = nodeQueue.front().second;
            // Get the current node from the queue.
            TreeNode* currentNode = nodeQueue.front().first;
            // Remove the current node because we are processing it.
            nodeQueue.pop();
            // Check whether we have already stored a node
            // for the current level.
            //
            // WHY CHECK count()?
            //
            // Since we insert left children before right children,
            // BFS processes nodes from left to right at each level.
            //
            // Therefore, the FIRST node encountered at a level
            // is the leftmost node visible from that level.
            //
            // We insert its value only if the current level
            // does not already exist in the map.
            //
            // This prevents subsequent nodes at the same level
            // from overwriting the leftmost node's value.
            if (leftmostNodeAtLevel.count(currentLevel) == 0)
            {
                leftmostNodeAtLevel[currentLevel] = currentNode->val;
            }
            // If the left child exists, insert it into the queue.
            //
            // Its level will be one greater than its parent's level.
            if (currentNode->left != nullptr)
            {
                nodeQueue.push({currentNode->left, currentLevel + 1});
            }
            // If the right child exists, insert it into the queue.
            //
            // Its level will also be one greater than its parent's level.
            if (currentNode->right != nullptr)
            {
                nodeQueue.push({currentNode->right, currentLevel + 1});
            }
        }
    }
    // Iterate through the map to collect the leftmost node values
    // in top-to-bottom level order.
    //
    // WHY?
    // The map automatically maintains keys in ascending order.
    // Since the keys represent levels (0, 1, 2, 3...),
    // the values are collected in the correct order.
    for (auto levelEntry : leftmostNodeAtLevel)
    {
        leftSideViewNodes.push_back(levelEntry.second);
    }
    // Return the left-side view of the binary tree.
    return leftSideViewNodes;
}

//----------------------------------------------//
// Left View of Binary Tree - GFG
//
// Approach: DFS (Depth First Search)
//
// We traverse the binary tree using DFS, visiting the LEFT child
// before the RIGHT child.
//
// This ensures that the first node we encounter at every depth
// is the leftmost node visible from the left side.
void leftViewDFSHelper(TreeNode* currentNode, int currentDepth, vector<int>& leftSideViewNodes)
{
    // Base case:
    // If the current node is NULL, there is nothing to process.
    if (currentNode == nullptr)
    {
        return;
    }
    // Check whether we are visiting this depth for the first time.
    //
    // WHY?
    // Since we traverse the LEFT subtree before the RIGHT subtree,
    // the first node encountered at any depth is the leftmost node
    // visible from that depth.
    //
    // We start currentDepth from 0.
    // Therefore, vector size represents the number of depths
    // for which we have already stored a left-side view node.
    //
    // If vector size == currentDepth, it means we haven't stored
    // a node for the current depth yet.
    if (leftSideViewNodes.size() == currentDepth)
    {
        // Store the first node encountered at this depth.
        leftSideViewNodes.push_back(currentNode->val);
    }
    // FIRST: Explore the left subtree.
    //
    // We visit the left child first so that leftmost nodes
    // get the opportunity to be stored before right-side nodes.
    //
    // Move to the next depth by increasing currentDepth by 1.
    leftViewDFSHelper(currentNode->left, currentDepth + 1, leftSideViewNodes);
    // SECOND: Explore the right subtree.
    //
    // If no node was found at this depth through the left subtree,
    // the first available node from the right subtree will be stored.
    //
    // However, if a node has already been stored at this depth,
    // the condition above will prevent it from being overwritten.
    leftViewDFSHelper(currentNode->right, currentDepth + 1, leftSideViewNodes);
}

vector<int> leftViewDFS(TreeNode* root)
{
    // Stores the leftmost visible node at each depth.
    vector<int> leftSideViewNodes;
    // Start DFS traversal from the root at depth 0.
    //
    // We use 0-based indexing:
    // Root      -> Depth 0
    // Root Child -> Depth 1
    // Next Level -> Depth 2
    leftViewDFSHelper(root, 0, leftSideViewNodes);
    // Return the left-side view of the binary tree.
    return leftSideViewNodes;
}

//int main(){
//    TreeNode* root = new TreeNode(1);
//    root->left = new TreeNode(2);
//    root->right = new TreeNode(3);
//    root->left->left = new TreeNode(4);
//    root->left->left->left = new TreeNode(5);
//    root->left->left->right = new TreeNode(6);
//    vector<int> rightView = leftViewDFS(root);
//    for(auto item : rightView){
//        cout << item << " ";
//    }
//    cout << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// Top View of Binary Tree - GFG
vector<int> topView(TreeNode* root) {
    // Stores the node values visible when looking at the tree from above.
    vector<int> topViewNodes;
    // If the tree is empty, there is no top view.
    if(root == nullptr){
        return topViewNodes;
    }
    // Queue stores:
    // 1. TreeNode*  -> Current tree node.
    // 2. int        -> Horizontal distance from the root.
    //
    // Root has horizontal distance 0.
    // Left child decreases horizontal distance by 1.
    // Right child increases horizontal distance by 1.
    queue<pair<TreeNode*, int>> nodeQueue;
    nodeQueue.push({root, 0});
    // Key   -> Horizontal distance (column).
    // Value -> First node encountered at that horizontal distance.
    //
    // Since we use BFS, the first node encountered at a column
    // is the topmost node at that horizontal distance.
    map<int, int> topmostNodeAtColumn;
    // Perform level-order traversal (BFS).
    while(!nodeQueue.empty()){
        // Capture the number of nodes at the current level.
        // This ensures we process only the current level in this iteration.
        int levelSize = nodeQueue.size();
        for(int nodeIndex = 0; nodeIndex < levelSize; nodeIndex++){
            // Get the horizontal distance of the front node.
            int horizontalDistance = nodeQueue.front().second;
            // Get the current tree node.
            TreeNode* currentNode = nodeQueue.front().first;
            // Remove the processed node from the queue.
            nodeQueue.pop();
            // If this horizontal distance has not been visited before,
            // store the current node as the topmost node for this column.
            //
            // We do not overwrite existing values because BFS visits
            // nodes level by level, from top to bottom.
            if(topmostNodeAtColumn.count(horizontalDistance) == 0){
                topmostNodeAtColumn[horizontalDistance] = currentNode->val;
            }
            // Process the left child.
            // Moving left decreases the horizontal distance by 1.
            if(currentNode->left != nullptr){
                nodeQueue.push({currentNode->left, horizontalDistance - 1});
            }
            // Process the right child.
            // Moving right increases the horizontal distance by 1.
            if(currentNode->right != nullptr){
                nodeQueue.push({currentNode->right, horizontalDistance + 1});
            }
        }
    }
    // The map automatically stores columns in sorted order.
    // Therefore, iterating from beginning to end gives us
    // the top view from leftmost column to rightmost column.
    for(auto columnEntry : topmostNodeAtColumn){
        topViewNodes.push_back(columnEntry.second);
    }
    return topViewNodes;
}

//----------------------------------------------//
void topViewDfsHelper(TreeNode* root, int currentRow, int currentColumn, map<int, pair<int, int>>& topmostNodeAtColumn) {
    // Base case: If the current node is NULL,
    // there is nothing to process.
    if (root == nullptr) {
        return;
    }
    // Check whether we have already encountered a node
    // at the current horizontal distance (column).
    if (topmostNodeAtColumn.count(currentColumn) == 0) {
        // This is the first node encountered at this column.
        // Store its row (depth) and node value.
        //
        // Map structure:
        // column -> {row, nodeValue}
        topmostNodeAtColumn[currentColumn] = {currentRow, root->val};
    }
    // If a node already exists at this column,
    // check whether the current node is closer to the root.
    else if (topmostNodeAtColumn.count(currentColumn) != 0 && topmostNodeAtColumn[currentColumn].first > currentRow) {
        // The current node has a smaller row (depth),
        // meaning it is positioned above the previously stored node.
        // Update the map with the current node.
        topmostNodeAtColumn[currentColumn] = {currentRow, root->val};
    }
    // DFS traversal: Visit the left subtree.
    // Moving left decreases the horizontal distance by 1.
    // Moving down increases the row by 1.
    topViewDfsHelper(root->left, currentRow + 1, currentColumn - 1, topmostNodeAtColumn);
    // DFS traversal: Visit the right subtree.
    // Moving right increases the horizontal distance by 1.
    // Moving down increases the row by 1.
    topViewDfsHelper(root->right, currentRow + 1, currentColumn + 1, topmostNodeAtColumn);
}

vector<int> topViewDfs(TreeNode* root) {
    // Stores the final top view nodes from left to right.
    vector<int> topViewNodes;
    // Stores the topmost node at each horizontal distance.
    //
    // Key   : Horizontal distance (column)
    // Value : {row, nodeValue}
    //
    // We store the row along with the node value
    // because DFS does not necessarily visit nodes level by level.
    map<int, pair<int, int>> topmostNodeAtColumn;
    // Start DFS traversal from the root.
    // Root starts at row = 0 and column = 0.
    topViewDfsHelper(root, 0, 0, topmostNodeAtColumn);
    // map automatically maintains keys in sorted order.
    // Therefore, iterating over the map gives nodes
    // from the leftmost column to the rightmost column.
    for (auto columnEntry : topmostNodeAtColumn) {
        // Extract the node value from the pair.
        // columnEntry.second.first  = row
        // columnEntry.second.second = node value
        topViewNodes.push_back(columnEntry.second.second);
    }
    // Return the top view from left to right.
    return topViewNodes;
}


//int main(){
//    TreeNode* root = new TreeNode(2);
//    root->left = new TreeNode(4);
//    root->right = new TreeNode(6);
//    root->left->left = new TreeNode(8);
//    root->left->left->right = new TreeNode(10);
//    root->left->left->right->right = new TreeNode(12);
//    root->left->left->right->right->right = new TreeNode(14);
//    root->left->left->right->right->right->right = new TreeNode(16);
//    root->right->right = new TreeNode(18);
//    root->right->right->left = new TreeNode(20);
//    root->right->right->right = new TreeNode(22);
//    vector<int> topViewNodes = topViewDfs(root);
//    for(auto item : topViewNodes){
//        cout << item << " ";
//    }
//    cout << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 863. All Nodes Distance K in Binary Tree
// Step 1: Build a mapping of each node to its parent node.
// This allows us to traverse the tree in all three directions:
// 1. Left child
// 2. Right child
// 3. Parent node
void findParentNode(TreeNode* root, unordered_map<TreeNode*, TreeNode*>& parentMap) {
    // Use BFS to visit every node in the binary tree.
    queue<TreeNode*> bfsQueue;
    bfsQueue.push(root);
    while (!bfsQueue.empty()) {
        TreeNode* currentNode = bfsQueue.front();
        bfsQueue.pop();
        // If a left child exists:
        // - Add it to the BFS queue.
        // - Store its parent in the parent map.
        if (currentNode->left != nullptr) {
            bfsQueue.push(currentNode->left);
            parentMap[currentNode->left] = currentNode;
        }
        // If a right child exists:
        // - Add it to the BFS queue.
        // - Store its parent in the parent map.
        if (currentNode->right != nullptr) {
            bfsQueue.push(currentNode->right);
            parentMap[currentNode->right] = currentNode;
        }
    }
}

vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
    vector<int> nodesAtDistanceK;
    // Handle an empty tree.
    if (root == nullptr) {
        return nodesAtDistanceK;
    }
    // Step 1: Create a mapping of every node to its parent.
    unordered_map<TreeNode*, TreeNode*> parentMap;
    findParentNode(root, parentMap);
    // Step 2: Maintain a visited map to prevent revisiting nodes.
    // This is important because we can now move both upwards
    // (to the parent) and downwards (to the children).
    unordered_map<TreeNode*, bool> visited;
    // Step 3: Start BFS traversal from the target node.
    queue<TreeNode*> bfsQueue;
    bfsQueue.push(target);
    // Tracks the current distance from the target node.
    int currentDistance = 0;
    // Step 4: Perform BFS until we reach distance K.
    while (!bfsQueue.empty()) {
        // Once we reach distance K, stop expanding further.
        // All nodes currently in the queue are exactly K
        // edges away from the target node.
        if (currentDistance == k) {
            break;
        }
        // Move to the next distance level.
        currentDistance++;
        // Process only the nodes belonging to the current level.
        int levelSize = bfsQueue.size();
        for (int i = 0; i < levelSize; i++) {
            TreeNode* currentNode = bfsQueue.front();
            bfsQueue.pop();
            // Mark the current node as visited.
            visited[currentNode] = true;
            // Explore the left child if it exists and
            // has not already been visited.
            if (currentNode->left != nullptr && !visited[currentNode->left]) {
                bfsQueue.push(currentNode->left);
            }
            // Explore the right child if it exists and
            // has not already been visited.
            if (currentNode->right != nullptr && !visited[currentNode->right]) {
                bfsQueue.push(currentNode->right);
            }
            // Explore the parent node if it exists and
            // has not already been visited.
            if (parentMap.count(currentNode) != 0 && !visited[parentMap[currentNode]]) {
                bfsQueue.push(parentMap[currentNode]);
            }
        }
    }
    // Step 5: Collect the values of all nodes remaining
    // in the queue. These nodes are exactly K distance
    // away from the target node.
    while (!bfsQueue.empty()) {
        nodesAtDistanceK.push_back(bfsQueue.front()->val);
        bfsQueue.pop();
    }
    return nodesAtDistanceK;
}

//int main(){
//    TreeNode* root = new TreeNode(3);
//    root->left = new TreeNode(5);
//    root->right = new TreeNode(1);
//    root->left->left = new TreeNode(6);
//    root->left->right = new TreeNode(2);
//    root->left->right->left = new TreeNode(7);
//    root->left->right->right = new TreeNode(4);
//    root->right->left = new TreeNode(0);
//    root->right->right = new TreeNode(8);
//    vector<int> nodesAtDistanceK = distanceK(root, root->left, 2);
//    cout << endl;
//    for(auto item : nodesAtDistanceK){
//        cout << item << " ";
//    }
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// Bottom View of Binary Tree - GFG
vector<int> bottomViewBfs(TreeNode* root) {
    vector<int> bottomViewNodes;
    // Handle an empty binary tree.
    if (root == nullptr) {
        return bottomViewNodes;
    }
    // Step 1: Perform BFS traversal.
    // Each queue entry stores:
    // - TreeNode*: Pointer to the current node.
    // - int: Horizontal distance (column) from the root.
    //
    // Root has horizontal distance 0.
    // Left child has horizontal distance -1.
    // Right child has horizontal distance +1.
    queue<pair<TreeNode*, int>> bfsQueue;
    // Step 2: Store the bottommost node's value
    // for each horizontal distance.
    //
    // Key   = Horizontal distance (column).
    // Value = Node value visible from the bottom.
    //
    // Using map keeps columns sorted from left to right.
    map<int, int> bottomViewMap;
    // Start BFS traversal from the root at column 0.
    bfsQueue.push({root, 0});
    while (!bfsQueue.empty()) {
        // Get the current node and its horizontal distance.
        TreeNode* currentNode = bfsQueue.front().first;
        int currentColumn = bfsQueue.front().second;
        bfsQueue.pop();
        // Update the bottom view for this column.
        //
        // Since BFS processes nodes level by level,
        // deeper nodes are processed after shallower nodes.
        // Therefore, updating the value ensures that the
        // bottommost encountered node remains in the map.
        //
        // If multiple nodes have the same column and depth,
        // BFS traversal order determines which one remains.
        bottomViewMap[currentColumn] = currentNode->val;
        // Explore the left child.
        // Moving left decreases the horizontal distance by 1.
        if (currentNode->left != nullptr) {
            bfsQueue.push({currentNode->left, currentColumn - 1});
        }
        // Explore the right child.
        // Moving right increases the horizontal distance by 1.
        if (currentNode->right != nullptr) {
            bfsQueue.push({currentNode->right, currentColumn + 1});
        }
    }
    // Step 3: Extract node values from the map.
    //
    // Since map stores keys in sorted order,
    // iterating over it gives the bottom view
    // from the leftmost column to the rightmost column.
    for (auto entry : bottomViewMap) {
        bottomViewNodes.push_back(entry.second);
    }
    return bottomViewNodes;
}

//int main(){
//    TreeNode* root = new TreeNode(20);
//    root->left = new TreeNode(8);
//    root->right = new TreeNode(22);
//    root->left->left = new TreeNode(5);
//    root->left->right = new TreeNode(3);
//    root->left->right->left = new TreeNode(10);
//    root->left->right->right = new TreeNode(14);
//    root->right->left = new TreeNode(4);
//    root->right->right = new TreeNode(25);
//    root->right->right->left = new TreeNode(28);
//    vector<int> bottomViewNodes =  bottomViewBfs(root);
//    for(auto item : bottomViewNodes){
//        cout << item << " ";
//    }
//    return 0;
//}

//----------------------------------------------//
// Bottom View of Binary Tree - DFS Approach
// Performs DFS traversal while maintaining the horizontal distance
// and vertical depth of every node.
void bottomViewDfsHelper(TreeNode* root, map<int, pair<int, int>>& bottomViewMap, int currentRow, int currentColumn) {
    // Base case: Stop recursion when we reach a null node.
    if (root == nullptr) {
        return;
    }
    // Check whether this horizontal distance has been encountered
    // for the first time.
    if (bottomViewMap.count(currentColumn) == 0) {
        // Store the current row and node value.
        // Map key   = Horizontal distance (column).
        // Map value = {Vertical depth (row), Node value}.
        bottomViewMap[currentColumn] = {currentRow, root->val};
    }
    // If another node exists at the same horizontal distance,
    // update the map when:
    // 1. The current node is deeper than the previously stored node.
    // 2. The current node has the same depth as the stored node.
    //
    // In case of equal depth and horizontal distance, the later
    // visited node takes precedence.
    if (bottomViewMap.count(currentColumn) != 0 && bottomViewMap[currentColumn].first <= currentRow) {
        bottomViewMap[currentColumn] = {currentRow, root->val};
    }
    // Traverse the left subtree.
    // Moving left increases the row by 1 and decreases the column by 1.
    bottomViewDfsHelper(root->left, bottomViewMap, currentRow + 1, currentColumn - 1);
    // Traverse the right subtree.
    // Moving right increases the row by 1 and increases the column by 1.
    bottomViewDfsHelper( root->right, bottomViewMap, currentRow + 1, currentColumn + 1);
}

vector<int> bottomViewDfs(TreeNode* root) {
    vector<int> bottomViewNodes;
    // Store the bottommost node for every horizontal distance.
    map<int, pair<int, int>> bottomViewMap;
    // Start DFS traversal from the root.
    // Root has row = 0 and column = 0.
    bottomViewDfsHelper(root, bottomViewMap, 0, 0);
    // Extract node values from the map.
    // Since map maintains sorted keys, the result is
    // arranged from the leftmost column to the rightmost column.
    for (auto entry : bottomViewMap) {
        bottomViewNodes.push_back(entry.second.second);
    }
    return bottomViewNodes;
}

//int main(){
//    TreeNode* root = new TreeNode(20);
//    root->left = new TreeNode(40);
//    root->right = new TreeNode(60);
//    root->right->right = new TreeNode(70);
//    root->left->left = new TreeNode(80);
//    root->left->right = new TreeNode(100);
//    root->left->right->right = new TreeNode(120);
//    root->left->right->right->right = new TreeNode(140);
//    vector<int> bottomViewNodes =  bottomViewDfs(root);
//    for(auto item : bottomViewNodes){
//        cout << item << " ";
//    }
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 2385. Amount of Time for Binary Tree to Be Infected
// Step 1: Find the node whose value matches the infection start value.
TreeNode* findTargetNode(TreeNode* root, int targetValue) {
    // Stores the node that matches the target value.
    TreeNode* targetNode = nullptr;
    // Use BFS to search for the target node.
    queue<TreeNode*> bfsQueue;
    bfsQueue.push(root);
    while (!bfsQueue.empty()) {
        TreeNode* currentNode = bfsQueue.front();
        bfsQueue.pop();
        // If the current node matches the target value,
        // we have found the starting point of infection.
        if (targetValue == currentNode->val) {
            targetNode = currentNode;
            break;
        }
        // Add the left child to the queue if it exists.
        if (currentNode->left != nullptr) {
            bfsQueue.push(currentNode->left);
        }
        // Add the right child to the queue if it exists.
        if (currentNode->right != nullptr) {
            bfsQueue.push(currentNode->right);
        }
    }
    return targetNode;
}

// Step 2: Build a mapping of every node to its parent node.
// This allows infection to spread upwards as well as downwards.
void findParent(TreeNode* root, unordered_map<TreeNode*, TreeNode*>& parentMap) {
    // Use BFS to visit every node in the tree.
    queue<TreeNode*> bfsQueue;
    bfsQueue.push(root);
    while (!bfsQueue.empty()) {
        TreeNode* currentNode = bfsQueue.front();
        bfsQueue.pop();
        // If a left child exists:
        // - Add it to the BFS queue.
        // - Store its parent in the parent map.
        if (currentNode->left != nullptr) {
            bfsQueue.push(currentNode->left);
            parentMap[currentNode->left] = currentNode;
        }
        // If a right child exists:
        // - Add it to the BFS queue.
        // - Store its parent in the parent map.
        if (currentNode->right != nullptr) {
            bfsQueue.push(currentNode->right);
            parentMap[currentNode->right] = currentNode;
        }
    }
}

int amountOfTime(TreeNode* root, int start) {
    // Step 1: Find the node from which the infection starts.
    TreeNode* startNode = findTargetNode(root, start);
    // Step 2: Build the parent mapping.
    unordered_map<TreeNode*, TreeNode*> parentMap;
    findParent(root, parentMap);
    // Step 3: Maintain a visited map to prevent infecting
    // an already infected node again.
    unordered_map<TreeNode*, bool> visited;
    // Step 4: Start BFS from the infection starting node.
    queue<TreeNode*> bfsQueue;
    bfsQueue.push(startNode);
    // Initialize total infection time to -1.
    //
    // The first BFS level contains only the starting node,
    // which is already infected at time 0.
    // Incrementing before processing each level gives:
    // Level 0 -> Time 0
    // Level 1 -> Time 1
    // Level 2 -> Time 2, and so on.
    int totalTime = -1;
    // Step 5: Spread infection level by level until
    // every node in the tree has been visited.
    while (!bfsQueue.empty()) {
        // Each BFS level represents one unit of time.
        totalTime++;
        // Number of nodes currently waiting in this level.
        int levelSize = bfsQueue.size();
        for (int i = 0; i < levelSize; i++) {
            TreeNode* currentNode = bfsQueue.front();
            bfsQueue.pop();
            // Mark the current node as infected/visited.
            visited[currentNode] = true;
            // Spread infection to the left child if it exists
            // and has not already been visited.
            if (currentNode->left != nullptr && !visited[currentNode->left]) {
                bfsQueue.push(currentNode->left);
            }
            // Spread infection to the right child if it exists
            // and has not already been visited.
            if (currentNode->right != nullptr && !visited[currentNode->right]) {
                bfsQueue.push(currentNode->right);
            }
            // Spread infection to the parent if it exists
            // and has not already been visited.
            if (parentMap.count(currentNode) != 0 && !visited[parentMap[currentNode]]) {
                bfsQueue.push(parentMap[currentNode]);
            }
        }
    }
    // Return the time required to infect the entire tree.
    return totalTime;
}

//int main(){
//    TreeNode* root = new TreeNode(1);
//    root->left = new TreeNode(5);
//    root->right = new TreeNode(3);
//    root->left->right = new TreeNode(4);
//    root->left->right->left = new TreeNode(9);
//    root->left->right->right = new TreeNode(2);
//    root->right->left = new TreeNode(10);
//    root->right->right = new TreeNode(6);
//    cout << amountOfTime(root, 3) << endl;
//    return 0;0
//}

//----------------------------------------------//----------------------------------------------//
// 987. Vertical Order Traversal of a Binary Tree
vector<vector<int>> verticalTraversal(TreeNode* root) {
    // Step 1: Store nodes based on their column, row, and value.
    //
    // Outer map:
    // Key   = Column (horizontal distance).
    // Value = Another map containing row information.
    //
    // Inner map:
    // Key   = Row (vertical level).
    // Value = Multiset containing node values at that position.
    //
    // Multiset keeps node values sorted when multiple nodes
    // occupy the same row and column.
    map<int, map<int, multiset<int>>> verticalOrderMap;
    // Step 2: Perform BFS traversal.
    //
    // Each queue entry stores:
    // - TreeNode*: Pointer to the current node.
    // - int: Column (horizontal distance).
    // - int: Row (vertical level).
    //
    // Queue structure:
    // queue<pair<TreeNode*, pair<column, row>>>
    queue<pair<TreeNode*, pair<int, int>>> bfsQueue;
    // Start BFS from the root at column 0 and row 0.
    bfsQueue.push({root, {0, 0}});
    while (!bfsQueue.empty()) {
        // Get the current node and its position information.
        auto currentEntry = bfsQueue.front();
        bfsQueue.pop();
        TreeNode* currentNode = currentEntry.first;
        // Extract the column (horizontal distance).
        int currentColumn = currentEntry.second.first;
        // Extract the row (vertical level).
        int currentRow = currentEntry.second.second;
        // Step 3: Store the current node's value at its
        // corresponding column and row.
        //
        // If multiple nodes occupy the same position,
        // multiset automatically maintains their values in sorted order.
        verticalOrderMap[currentColumn][currentRow].insert(currentNode->val);
        // Step 4: Process the left child.
        //
        // Moving left:
        // - Column decreases by 1.
        // - Row increases by 1.
        if (currentNode->left != nullptr) {
            bfsQueue.push({currentNode->left, {currentColumn - 1, currentRow + 1}});
        }
        // Step 5: Process the right child.
        //
        // Moving right:
        // - Column increases by 1.
        // - Row increases by 1.
        if (currentNode->right != nullptr) {
            bfsQueue.push({currentNode->right, {currentColumn + 1, currentRow + 1}});
        }
    }
    // Step 6: Construct the final vertical traversal result.
    vector<vector<int>> verticalOrderNodes;
    // Iterate through columns from left to right.
    // Map automatically maintains columns in ascending order.
    for (auto& columnEntry : verticalOrderMap) {
        vector<int> currentColumnNodes;
        // Iterate through rows from top to bottom.
        // Inner map automatically maintains rows in ascending order.
        for (auto& rowEntry : columnEntry.second) {
            // Append all node values at this row and column.
            // Multiset provides values in ascending order.
            currentColumnNodes.insert(currentColumnNodes.end(), rowEntry.second.begin(), rowEntry.second.end());
        }
        // Add the current column's nodes to the final result.
        verticalOrderNodes.push_back(currentColumnNodes);
    }
    return verticalOrderNodes;
}

//----------------------------------------------//
// 987. Vertical Order Traversal of a Binary Tree - DFS Approach
// Helper function to perform DFS traversal and store nodes
// according to their column, row, and node value.
void verticalTraversalDfsHelper(TreeNode* root, int currentRow, int currentColumn, map<int, map<int, multiset<int>>>& verticalOrderMap) {
    // Base case: Stop recursion when we reach a null node.
    if (root == nullptr) {
        return;
    }
    // Store the current node's value at its corresponding position.
    //
    // Outer map:
    // Key   = Horizontal distance (column).
    //
    // Inner map:
    // Key   = Vertical level (row).
    //
    // Multiset:
    // Stores node values in ascending order when multiple nodes
    // occupy the same row and column.
    verticalOrderMap[currentColumn][currentRow].insert(root->val);
    // Traverse the left subtree.
    // Moving left:
    // - Row increases by 1.
    // - Column decreases by 1.
    verticalTraversalDfsHelper(root->left, currentRow + 1, currentColumn - 1, verticalOrderMap);
    // Traverse the right subtree.
    // Moving right:
    // - Row increases by 1.
    // - Column increases by 1.
    verticalTraversalDfsHelper(root->right, currentRow + 1, currentColumn + 1, verticalOrderMap);
}

// Main function to return the vertical order traversal.
vector<vector<int>> verticalTraversalDfs(TreeNode* root) {
    // Stores nodes based on their column, row, and values.
    map<int, map<int, multiset<int>>> verticalOrderMap;
    // Stores the final vertical traversal result.
    vector<vector<int>> verticalOrderNodes;
    // Start DFS traversal from the root.
    // Root has row = 0 and column = 0.
    verticalTraversalDfsHelper(root, 0, 0, verticalOrderMap);
    // Iterate through columns from left to right.
    // The outer map automatically maintains sorted column order.
    for (auto& columnEntry : verticalOrderMap) {
        // Stores all node values belonging to the current column.
        vector<int> currentColumnNodes;
        // Iterate through rows from top to bottom.
        // The inner map automatically maintains sorted row order.
        for (auto& rowEntry : columnEntry.second) {
            // Append all node values at the current row and column.
            // Multiset ensures these values are already sorted.
            currentColumnNodes.insert(currentColumnNodes.end(), rowEntry.second.begin(), rowEntry.second.end());
        }
        // Add the current column's nodes to the final result.
        verticalOrderNodes.push_back(currentColumnNodes);
    }
    return verticalOrderNodes;
}

//int main(){
//    TreeNode* root = new TreeNode(1);
//    root->left = new TreeNode(2);
//    root->right = new TreeNode(3);
//    root->left->left = new TreeNode(4);
//    root->left->right = new TreeNode(6);
//    root->right->left = new TreeNode(5);
//    root->right->right = new TreeNode(7);
//    vector<vector<int>> verticalOrderTerversal = verticalTraversalDfs(root);
//    for(auto row : verticalOrderTerversal){
//        for(auto item : row){
//            cout << item << ", ";
//        }
//        cout << endl;
//    }
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
//---------------------------------------------- D F S ----------------------------------------------//
// 257. Binary Tree Paths
// Recursive helper function to find all root-to-leaf paths in the binary tree.
void binaryTreePathsHelper(TreeNode* root, vector<string>& allPaths, string currentPath) {
    // Base case: If the current node is NULL, there is no path to explore.
    if(root == nullptr){
        return;
    }
    // Check if the current node is a leaf node.
    // A leaf node has neither a left child nor a right child.
    if(root->left == nullptr && root->right == nullptr){
        // Append the current leaf node's value to the existing path.
        currentPath += "->" + to_string(root->val);
        // Store the completed root-to-leaf path in the result vector.
        allPaths.push_back(currentPath);
        // Return because we have successfully found and stored a path.
        return;
    }
    // Recursively explore the left subtree.
    // Append the current node's value to the path before moving left.
    binaryTreePathsHelper(root->left, allPaths, currentPath + "->" + to_string(root->val));
    // Recursively explore the right subtree.
    // Append the current node's value to the path before moving right.
    binaryTreePathsHelper(root->right, allPaths, currentPath + "->" + to_string(root->val));
}

// Main function to return all root-to-leaf paths.
vector<string> binaryTreePaths(TreeNode* root) {
    // Stores all root-to-leaf paths.
    vector<string> allPaths;
    // If the tree is empty, return an empty result.
    if(root == nullptr){
        return allPaths;
    }
    // Initialize the path with the root node's value.
    string currentPath = to_string(root->val);
    // Special case: If the root itself is a leaf node,
    // it is the only root-to-leaf path.
    if(root->left == nullptr && root->right == nullptr){
        allPaths.push_back(currentPath);
        return allPaths;
    }
    // Explore the left subtree to find all root-to-leaf paths.
    binaryTreePathsHelper(root->left, allPaths, currentPath);
    // Explore the right subtree to find all root-to-leaf paths.
    binaryTreePathsHelper(root->right, allPaths, currentPath);
    // Return all the paths collected during recursion.
    return allPaths;
}


//----------------------------------------------//
void binaryTreePathsHelper01(TreeNode* root, vector<string>& binaryTreePaths, string currentPath) {
    // Base case: If the current node is NULL, there is no path to process.
    if (root == nullptr) {
        return;
    }
    // Add the current node's value to the path.
    // If this is the first node, start the path with its value.
    if (currentPath.empty()) {
        currentPath = to_string(root->val);
    }
    else {
        // Otherwise, append the current node's value using "->".
        currentPath += "->" + to_string(root->val);
    }
    // If the current node is a leaf node, we have found a complete root-to-leaf path.
    if (root->left == nullptr && root->right == nullptr) {
        binaryTreePaths.push_back(currentPath);
        return;
    }
    // Recursively explore the left subtree.
    binaryTreePathsHelper01(root->left, binaryTreePaths, currentPath);
    // Recursively explore the right subtree.
    binaryTreePathsHelper01(root->right, binaryTreePaths, currentPath);
}

vector<string> binaryTreePaths01(TreeNode* root) {
    // Stores all root-to-leaf paths.
    vector<string> binaryTreePaths;
    // Start DFS from the root with an empty path.
    binaryTreePathsHelper01(root, binaryTreePaths, "");
    return binaryTreePaths;
}

//int main(){
//    TreeNode* root = new TreeNode(1);
//    root->left = new TreeNode(2);
//    root->right = new TreeNode(3);
//    root->left->right = new TreeNode(5);
//    vector<string> btp = binaryTreePaths01(root);
//    for(auto path : btp){
//        cout << path << endl;
//    }
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 543. Diameter of Binary Tree
// Recursive helper function to calculate the height of each subtree
// and update the maximum diameter of the binary tree.
int diameterOfBinaryTreeHelper(TreeNode* root, int& diameter) {
    // Base case: An empty node has a height of 0.
    if(root == nullptr){
        return 0;
    }
    // Recursively calculate the height of the left subtree.
    int leftSubtreeHeight = diameterOfBinaryTreeHelper(root->left, diameter);
    // Recursively calculate the height of the right subtree.
    int rightSubtreeHeight = diameterOfBinaryTreeHelper(root->right, diameter);
    // Calculate the diameter passing through the current node.
    // It is the sum of the left and right subtree heights.
    // Update the maximum diameter if the current diameter is larger.
    diameter = max(diameter, leftSubtreeHeight + rightSubtreeHeight);
    // Return the height of the current subtree.
    // Height = maximum of left and right subtree heights + 1 (current node).
    return max(leftSubtreeHeight, rightSubtreeHeight) + 1;
}

// Main function to calculate the diameter of the binary tree.
int diameterOfBinaryTree(TreeNode* root) {
    // Stores the maximum diameter (number of edges) found so far.
    int diameter = 0;
    // Calculate subtree heights and update the diameter recursively.
    diameterOfBinaryTreeHelper(root, diameter);
    // Return the maximum diameter of the binary tree.
    return diameter;
}

//----------------------------------------------//
// 543. Diameter of Binary Tree
// Recursive helper function to calculate the height of the subtree
// and update the maximum diameter of the binary tree.
int diameterOfBinaryTreeHelper01(TreeNode* root, int& diameter) {
    // Initialize the heights of both subtrees to 0.
    // If a child does not exist, its subtree height remains 0.
    int leftSubtreeHeight = 0;
    int rightSubtreeHeight = 0;
    // Check if the current node has a left child.
    if(root->left != nullptr){
        // Recursively calculate the height of the left subtree.
        // Add 1 to include the current node's edge to its left child.
        leftSubtreeHeight = 1 + diameterOfBinaryTreeHelper01(root->left, diameter);
    }
    // Check if the current node has a right child.
    if(root->right != nullptr){
        // Recursively calculate the height of the right subtree.
        // Add 1 to include the current node's edge to its right child.
        rightSubtreeHeight = 1 + diameterOfBinaryTreeHelper01(root->right, diameter);
    }
    // Calculate the diameter passing through the current node.
    // It is the sum of the left and right subtree heights.
    // Update the maximum diameter if the current diameter is larger.
    diameter = max(diameter, leftSubtreeHeight + rightSubtreeHeight);
    // Return the maximum height of the current subtree.
    // This represents the longest downward path in terms of edges.
    return max(leftSubtreeHeight, rightSubtreeHeight);
}

// Main function to calculate the diameter of the binary tree.
int diameterOfBinaryTree01(TreeNode* root) {
    // Stores the maximum diameter (number of edges) found so far.
    int diameter = 0;
    // If the tree is empty, its diameter is 0.
    if(root == nullptr){
        return diameter;
    }
    // Calculate subtree heights and update the diameter recursively.
    diameterOfBinaryTreeHelper01(root, diameter);
    // Return the maximum diameter found in the binary tree.
    return diameter;
}

//int main(){
//    TreeNode* root = new TreeNode(5);
//    root->left = new TreeNode(8);
//    root->left->left = new TreeNode(3);
//    root->left->right = new TreeNode(7);
//    root->right = new TreeNode(6);
//    root->right->left = new TreeNode(9);
//    cout << diameterOfBinaryTree01(root) << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 236. Lowest Common Ancestor of a Binary Tree
// DFS helper function to store the ancestor paths of the two target nodes.
void findAllAncestors(TreeNode* root, unordered_map<TreeNode*, vector<TreeNode*>>& ancestorsMap, vector<TreeNode*>& currentAncestors, TreeNode* p, TreeNode* q){
    // Base case: If the current node is NULL, stop exploring this path.
    if(root == nullptr){
        return;
    }
    // Add the current node to the current root-to-node ancestor path.
    currentAncestors.push_back(root);
    // Check whether the current node is one of the two target nodes.
    if(root == p || root == q){
        // Store the complete root-to-target-node path in the hash map.
        // The target node is used as the key, and its ancestor path as the value.
        ancestorsMap[root] = currentAncestors;
    }
    // Recursively explore the left subtree.
    findAllAncestors(root->left, ancestorsMap, currentAncestors, p, q);
    // Recursively explore the right subtree.
    findAllAncestors(root->right, ancestorsMap, currentAncestors, p, q);
    // Backtracking: Remove the current node from the path.
    // This ensures the current path is correct when exploring another branch.
    currentAncestors.pop_back();
}

// Main function to find the Lowest Common Ancestor (LCA).
TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
    // Stores the ancestor paths of the two target nodes.
    // Key   : Target node pointer.
    // Value : Vector containing the path from root to that target node.
    unordered_map<TreeNode*, vector<TreeNode*>> ancestorsMap;
    // Temporarily maintains the current root-to-node path during DFS.
    vector<TreeNode*> currentAncestors;
    // Perform DFS to find and store the ancestor paths of p and q.
    findAllAncestors(root, ancestorsMap, currentAncestors, p, q);
    // Print the stored ancestor paths for debugging purposes.
    for(auto ancestorEntry : ancestorsMap){
        cout << ancestorEntry.first->val << " : ";
        for(auto ancestorNode : ancestorEntry.second){
            cout << ancestorNode->val << ", ";
        }
        cout << endl;
    }
    // Stores the Lowest Common Ancestor.
    TreeNode* lowestCommonAncestorNode;
    // Retrieve the ancestor path of node p.
    vector<TreeNode*> nodePAncestors = ancestorsMap[p];
    // Retrieve the ancestor path of node q.
    vector<TreeNode*> nodeQAncestors = ancestorsMap[q];
    // Flag to indicate whether a common ancestor has been found.
//    bool isCommonAncestorFound = false;
//    // Traverse the ancestor path of node p from target node towards root.
//    for(int i = nodePAncestors.size() - 1; i >= 0; i--){
//        // Traverse the ancestor path of node q from target node towards root.
//        for(int j = nodeQAncestors.size() - 1; j >= 0; j--){
//            // Check whether the current ancestors from both paths are the same.
//            if(nodePAncestors[i] == nodeQAncestors[j]){
//                // Store the common ancestor.
//                lowestCommonAncestorNode = nodePAncestors[i];
//                // Mark that a common ancestor has been found.
//                isCommonAncestorFound = true;
//                // Stop searching the ancestor path of q.
//                break;
//            }
//        }
//        // If a common ancestor is found, stop searching the ancestor path of p.
//        if(isCommonAncestorFound){
//            break;
//        }
//    }
    // OR
    for(int i = 0; i < nodePAncestors.size(); i++){
        if(i < nodeQAncestors.size() && nodePAncestors[i] == nodeQAncestors[i]){
            lowestCommonAncestorNode = nodePAncestors[i];
        }
        else{
            break;
        }
    }
    // Return the Lowest Common Ancestor.
    return lowestCommonAncestorNode;
}

//----------------------------------------------//
// 236. Lowest Common Ancestor of a Binary Tree
// Approach: DFS + Backtracking + Path Comparison
// Recursive helper function to find the path from the root to a target node.
bool lowestCommonAncestorByComparePathApproachHelper(TreeNode* root, TreeNode* targetNode, vector<TreeNode*>& currentPath) {
    // Base case: If the current node is NULL, the target cannot be found here.
    if(root == nullptr){
        return false;
    }
    // Add the current node to the path.
    // This maintains the path from the root to the current node.
    currentPath.push_back(root);
    // Check whether the current node is the target node.
    if(root == targetNode){
        return true;
    }
    // Recursively search for the target node in the left subtree.
    bool isTargetFoundInLeftSubtree = lowestCommonAncestorByComparePathApproachHelper(root->left, targetNode, currentPath);
    // If the target is found in the left subtree,
    // return true without removing nodes from the path.
    if(isTargetFoundInLeftSubtree){
        return true;
    }
    // Recursively search for the target node in the right subtree.
    bool isTargetFoundInRightSubtree = lowestCommonAncestorByComparePathApproachHelper(root->right, targetNode, currentPath);
    // If the target is found in the right subtree,
    // return true without removing nodes from the path.
    if(isTargetFoundInRightSubtree){
        return true;
    }
    // Backtracking:
    // The target was not found in either subtree.
    // Remove the current node because it is not part of the target path.
    currentPath.pop_back();
    // Return false because the target node was not found in this subtree.
    return false;
}

// Main function to find the Lowest Common Ancestor using path comparison.
TreeNode* lowestCommonAncestorByComparePathApproach(TreeNode* root, TreeNode* p, TreeNode* q) {
    // Stores the Lowest Common Ancestor.
    TreeNode* lowestCommonAncestorNode;
    // Stores the root-to-p path.
    vector<TreeNode*> pathForPNode;
    // Stores the root-to-q path.
    vector<TreeNode*> pathForQNode;
    // Find and store the path from root to node p.
    lowestCommonAncestorByComparePathApproachHelper(root, p, pathForPNode);
    // Find and store the path from root to node q.
    lowestCommonAncestorByComparePathApproachHelper(root, q, pathForQNode);
//    // Flag to indicate whether a common ancestor has been found.
//    bool isCommonAncestorFound = false;
//    // Traverse the path of node p from the target node towards the root.
//    for(int i = pathForPNode.size() - 1; i >= 0; i--){
//        // Traverse the path of node q from the target node towards the root.
//        for(int j = pathForQNode.size() - 1; j >= 0; j--){
//            // Check whether both paths contain the same node.
//            if(pathForPNode[i] == pathForQNode[j]){
//                // Store the common ancestor.
//                lowestCommonAncestorNode = pathForPNode[i];
//                // Mark that a common ancestor has been found.
//                isCommonAncestorFound = true;
//                // Stop searching the path of node q.
//                break;
//            }
//        }
//        // If a common ancestor is found, stop searching the path of node p.
//        if(isCommonAncestorFound){
//            break;
//        }
//    }
    // OR
    for(int i = 0; i < pathForPNode.size(); i++){
        if(i < pathForQNode.size() && pathForPNode[i] == pathForQNode[i]){
            lowestCommonAncestorNode = pathForPNode[i];
        }
        else{
            break;
        }
    }
    // Return the Lowest Common Ancestor.
    return lowestCommonAncestorNode;
}

//----------------------------------------------//
// 236. Lowest Common Ancestor of a Binary Tree
// Approach: Recursive DFS (Without Extra Data Structures)
TreeNode* lowestCommonAncestorWithoutExtraSpace(TreeNode* root, TreeNode* p, TreeNode* q) {
    // Base case 1: If the current node is NULL,
    // there is nothing to search in this subtree.
    //
    // Base case 2: If the current node is either p or q,
    // return the current node because we have found one of the target nodes.
    if(root == nullptr || root == p || root == q){
        return root;
    }
    // Recursively search for p or q in the left subtree.
    // Returns:
    // - The target node if found.
    // - The Lowest Common Ancestor if both targets are found below.
    // - NULL if neither target is found.
    TreeNode* leftSubtreeResult = lowestCommonAncestorWithoutExtraSpace(root->left, p, q);
    // Recursively search for p or q in the right subtree.
    TreeNode* rightSubtreeResult = lowestCommonAncestorWithoutExtraSpace(root->right, p, q);
    // If nothing is found in the left subtree,
    // return whatever was found in the right subtree.
    if(leftSubtreeResult == nullptr){
        return rightSubtreeResult;
    }
    // If nothing is found in the right subtree,
    // return whatever was found in the left subtree.
    else if(rightSubtreeResult == nullptr){
        return leftSubtreeResult;
    }
    // If both left and right subtrees return non-NULL values,
    // it means p and q were found in different subtrees.
    // Therefore, the current node is their Lowest Common Ancestor.
    else{
        return root;
    }
}

//int main(){
//    TreeNode* root = new TreeNode(3);
//    root->left = new TreeNode(5);
//    root->left->left = new TreeNode(6);
//    root->left->right = new TreeNode(2);
//    root->left->right->left = new TreeNode(7);
//    root->left->right->right = new TreeNode(4);
//    root->right = new TreeNode(1);
//    root->right->left = new TreeNode(0);
//    root->right->right = new TreeNode(8);
//    TreeNode* commonAncestor = lowestCommonAncestorWithoutExtraSpace(root, root->left, root->left->right->right);
//    cout << "COMMON ANCESTOR : " << commonAncestor->val << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// Tree Boundary Traversal - GFG
// Function to find the left boundary of the binary tree.
// Traverses from top to bottom, preferring the left child.
// If the left child does not exist, it explores the right child.
bool leftBoundaryTraversal(TreeNode* root, vector<int>& leftBoundaryNodes, int currentLevel){
    // Base case: If the current node is NULL, stop this path.
    if(root == nullptr){
        return false;
    }
    // Leaf nodes are not included in the left boundary.
    // They are collected separately by leafNodesTraversal().
    if(root->left == nullptr && root->right == nullptr){
        return true;
    }
    // Store only the first boundary node encountered at each level.
    // This ensures that we collect only one node per level.
    if(leftBoundaryNodes.size() == currentLevel){
        leftBoundaryNodes.push_back(root->val);
    }
    // Explore the left subtree first.
    // If the target boundary path is found, return true.
    // Otherwise, explore the right subtree.
    if(leftBoundaryTraversal(root->left, leftBoundaryNodes, currentLevel + 1) || leftBoundaryTraversal(root->right, leftBoundaryNodes, currentLevel + 1)){
        return true;
    }
    // Return false if neither subtree contains a leaf.
    return false;
}

// ALTERNATIVE / OPTIONAL
void leftBoundary(TreeNode* root, vector<int> &result)
{
    if (root == nullptr)
        return;
    if (root->left == nullptr && root->right == nullptr)
        return;
    result.push_back(root->val);
    if (root->left)
        leftBoundary(root->left, result);
    else if (root->right)
        leftBoundary(root->right, result);
}

// Function to find the right boundary of the binary tree.
// Traverses from top to bottom, preferring the right child.
// If the right child does not exist, it explores the left child.
bool rightBoundaryTraversal(TreeNode* root, vector<int>& rightBoundaryNodes, int currentLevel){
    // Base case: If the current node is NULL, stop this path.
    if(root == nullptr){
        return false;
    }
    // Leaf nodes are not included in the right boundary.
    // They are collected separately by leafNodesTraversal().
    if(root->left == nullptr && root->right == nullptr){
        return true;
    }
    // Store only the first boundary node encountered at each level.
    // This ensures that we collect only one node per level.
    if(rightBoundaryNodes.size() == currentLevel){
        rightBoundaryNodes.push_back(root->val);
    }
    // Explore the right subtree first.
    // If the target boundary path is found, return true.
    // Otherwise, explore the left subtree.
    if(rightBoundaryTraversal(root->right, rightBoundaryNodes, currentLevel + 1) || rightBoundaryTraversal(root->left, rightBoundaryNodes, currentLevel + 1)){
        return true;
    }
    // Return false if neither subtree contains a leaf.
    return false;
}

// ALTERNATIVE / OPTIONAL
void rightBoundary(TreeNode* root, vector<int> &result)
{
    if (root == nullptr)
        return;
    if (root->left == nullptr && root->right == nullptr)
        return;
    result.push_back(root->val);
    if (root->right)
        rightBoundary(root->right, result);
    else if (root->left)
        rightBoundary(root->left, result);
}

// Function to collect all leaf nodes from left to right.
void leafNodesTraversal(TreeNode* root, vector<int>& leafNodes){
    // Base case: If the current node is NULL, stop recursion.
    if(root == nullptr){
        return;
    }
    // Check whether the current node is a leaf node.
    if(root->left == nullptr && root->right == nullptr){
        // Add the leaf node's value to the result.
        leafNodes.push_back(root->val);
        // Return because a leaf node has no children to explore.
        return;
    }
    // Recursively collect leaf nodes from the left subtree.
    leafNodesTraversal(root->left, leafNodes);
    // Recursively collect leaf nodes from the right subtree.
    leafNodesTraversal(root->right, leafNodes);
}

// Main function to perform boundary traversal of the binary tree.
vector<int> boundaryTraversal(TreeNode* root) {
    // Stores the final boundary traversal in anti-clockwise order.
    vector<int> boundaryTraversalResult;
    // If the tree is empty, return an empty result.
    if(root == nullptr){
        return boundaryTraversalResult;
    }
    // -------------------- ROOT --------------------
    // The root node is always the first node in boundary traversal.
    vector<int> rootNode = {root->val};
    // If the root itself is a leaf node, it is the complete boundary.
    if(root->left == nullptr && root->right == nullptr){
        return rootNode;
    }
    // -------------------- LEFT BOUNDARY --------------------
    // Stores the left boundary nodes from top to bottom.
    vector<int> leftBoundaryNodes;
    // Start collecting the left boundary from the root's left child.
    // The root is already included separately.
    leftBoundaryTraversal(root->left, leftBoundaryNodes, 0);
    // Print the collected left boundary nodes for debugging.
    cout << "LEFT BOUNDARY : ";
    for(auto nodeValue : leftBoundaryNodes){
        cout << nodeValue << ", ";
    }
    // -------------------- RIGHT BOUNDARY --------------------
    // Stores the right boundary nodes from top to bottom.
    vector<int> rightBoundaryNodes;
    // Start collecting the right boundary from the root's right child.
    // The root is already included separately.
    rightBoundaryTraversal(root->right, rightBoundaryNodes, 0);
    // Print the collected right boundary nodes for debugging.
    cout << endl << "RIGHT BOUNDARY : ";
    for(auto nodeValue : rightBoundaryNodes){
        cout << nodeValue << ", ";
    }
    // -------------------- LEAF NODES --------------------
    // Stores all leaf nodes from left to right.
    vector<int> leafNodes;
    // Collect leaf nodes from the entire binary tree.
    leafNodesTraversal(root, leafNodes);
    // Print the collected leaf nodes for debugging.
    cout << endl << "LEAF NODES : ";
    for(auto nodeValue : leafNodes){
        cout << nodeValue << ", ";
    }
    // -------------------- FINAL BOUNDARY TRAVERSAL --------------------
    // Step 1: Add the root node.
    boundaryTraversalResult.insert( boundaryTraversalResult.end(), rootNode.begin(), rootNode.end());
    // Step 2: Add the left boundary from top to bottom.
    boundaryTraversalResult.insert( boundaryTraversalResult.end(), leftBoundaryNodes.begin(), leftBoundaryNodes.end());
    // Step 3: Add all leaf nodes from left to right.
    boundaryTraversalResult.insert(boundaryTraversalResult.end(), leafNodes.begin(), leafNodes.end());
    // Step 4: Reverse the right boundary to get bottom-to-top order.
    reverse(rightBoundaryNodes.begin(), rightBoundaryNodes.end());
    // Step 5: Add the reversed right boundary.
    boundaryTraversalResult.insert( boundaryTraversalResult.end(), rightBoundaryNodes.begin(), rightBoundaryNodes.end());
    // Return the complete anti-clockwise boundary traversal.
    return boundaryTraversalResult;
}

//int main(){
//    TreeNode* root = new TreeNode(1);
//    root->left = new TreeNode(2);
//    root->left->left = new TreeNode(4);
//    root->left->right = new TreeNode(5);
//    root->left->right->left = new TreeNode(8);
//    root->left->right->right = new TreeNode(9);
//    root->right = new TreeNode(3);
//    root->right->left = new TreeNode(6);
//    root->right->right = new TreeNode(7);
//    vector<int> boundaryOrderTraversal = boundaryTraversal(root);
//    cout << endl << "BOUNDARY ORDER TRAVERSAL : ";
//    for(auto node : boundaryOrderTraversal){
//        cout << node << ", ";
//    }
//    cout << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 103. Binary Tree Zigzag Level Order Traversal - BFS
vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
    // Stores the final zigzag level order traversal.
    // Each inner vector represents the nodes at a particular level.
    vector<vector<int>> zigzagTraversal;
    // If the tree is empty, return an empty result.
    if(root == nullptr){
        return zigzagTraversal;
    }
    // Queue is used to perform Breadth-First Search (BFS).
    // It helps us process nodes level by level.
    queue<TreeNode*> todo;
    // Start BFS by inserting the root node into the queue.
    todo.push(root);
    // Tracks the current level.
    // Even levels are traversed from left to right.
    // Odd levels are traversed from right to left.
    int currentLevel = 0;
    // Continue BFS until there are no nodes left to process.
    while(!todo.empty()){
        // Capture the number of nodes present at the current level.
        // This ensures that we process only the current level's nodes
        // before moving to the next level.
        int currentLevelSize = todo.size();
        // Create a vector to store all node values at the current level.
        // Initialize its size with the number of nodes at this level.
        vector<int> currentLevelNodes(currentLevelSize);
        // Process all nodes belonging to the current level.
        for(int i = 0; i < currentLevelSize; i++){
            // Get the front node from the queue.
            TreeNode* currentNode = todo.front();
            // Remove the processed node from the queue.
            todo.pop();
            // Store the current node's value at its corresponding index.
            currentLevelNodes[i] = currentNode->val;
            // If the current node has a left child,
            // add it to the queue for processing at the next level.
            if(currentNode->left != nullptr){
                todo.push(currentNode->left);
            }
            // If the current node has a right child,
            // add it to the queue for processing at the next level.
            if(currentNode->right != nullptr){
                todo.push(currentNode->right);
            }
        }
        // Reverse the current level's nodes if the level is odd.
        // This gives us right-to-left traversal on odd levels.
        if(currentLevel % 2 != 0){
            reverse(currentLevelNodes.begin(), currentLevelNodes.end());
        }
        // Add the current level's nodes to the final zigzag traversal.
        zigzagTraversal.push_back(currentLevelNodes);
        // Move to the next level.
        currentLevel += 1;
    }
    // Return the complete zigzag level order traversal.
    return zigzagTraversal;
}

//----------------------------------------------//
vector<vector<int>> zigzagLevelOrder01(TreeNode* root) {
    // Stores the final zigzag level-order traversal.
    vector<vector<int>> zigzagTraversal;
    // If the tree is empty, return an empty result.
    if(root == nullptr){
        return zigzagTraversal;
    }
    // Queue is used to perform level-order traversal (BFS).
    queue<TreeNode*> todo;
    todo.push(root);
    // Tracks the current level, starting from level 0.
    int currentLevel = 0;
    while(!todo.empty()){
        // Capture the number of nodes present at the current level.
        int currentLevelSize = todo.size();
        // Create a vector to store all node values at this level.
        vector<int> currentLevelNodes(currentLevelSize);
        // Process all nodes belonging to the current level.
        for(int i = 0; i < currentLevelSize; i++){
            // Get and remove the front node from the queue.
            TreeNode* currentNode = todo.front();
            todo.pop();
            // For even levels, store values from left to right.
            if(currentLevel % 2 == 0){
                currentLevelNodes[i] = currentNode->val;
            }
            // For odd levels, store values from right to left.
            else{
                currentLevelNodes[(currentLevelSize - 1) - i] = currentNode->val;
            }
            // Add the left child to the queue for the next level.
            if(currentNode->left != nullptr){
                todo.push(currentNode->left);
            }
            // Add the right child to the queue for the next level.
            if(currentNode->right != nullptr){
                todo.push(currentNode->right);
            }
        }
        // Add the completed level to the final traversal.
        zigzagTraversal.push_back(currentLevelNodes);
        // Move to the next level.
        currentLevel += 1;
    }
    return zigzagTraversal;
}

//int main(){
//    TreeNode* root = new TreeNode(2);
//    root->left = new TreeNode(4);
//    root->left->left = new TreeNode(8);
//    root->left->left->left = new TreeNode(16);
//    root->left->left->right = new TreeNode(18);
//    root->left->right = new TreeNode(10);
//    root->left->right->left = new TreeNode(20);
//    root->left->right->right = new TreeNode(22);
//    root->right = new TreeNode(6);
//    root->right->left = new TreeNode(12);
//    root->right->left->left = new TreeNode(24);
//    root->right->left->right = new TreeNode(26);
//    root->right->right = new TreeNode(14);
//    root->right->right->left = new TreeNode(28);
//    root->right->right->right = new TreeNode(30);
//    vector<vector<int>> zigzagTraversal = zigzagLevelOrder01(root);
//    for(auto row : zigzagTraversal){
//        for(auto node : row){
//            cout << node << ", ";
//        }
//        cout << endl;
//    }
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 105. Construct Binary Tree from Preorder and Inorder Traversal
TreeNode* buildTreeHelper(vector<int>& preorder, vector<int>& inorder, int preorderIndex, int leftBoundary, int rightBoundary) {
    // Base case:
    // If the current inorder range is invalid,
    // there are no elements available to construct a subtree.
    if (leftBoundary > rightBoundary) {
        return nullptr;
    }
    // Initialize the current node as nullptr.
    // It will be created once the root element is found
    // in the current inorder range.
    TreeNode* currentNode = nullptr;
    // Flag to check whether the current preorder element
    // is found in the current inorder range.
    bool isRootFoundInInorder = false;
    // Search for the current preorder element in the
    // specified inorder range to find its position.
    for (int inorderIndex = leftBoundary; inorderIndex <= rightBoundary; inorderIndex++) {
        if (preorder[preorderIndex] == inorder[inorderIndex]) {
            // The current preorder element is found in inorder.
            // This element represents the root of the current subtree.
            currentNode = new TreeNode(preorder[preorderIndex]);
            isRootFoundInInorder = true;
            // Construct the left subtree.
            // All elements before the root's position in inorder
            // belong to the left subtree.
            //
            // Move to the next preorder index to process
            // the next element.
            currentNode->left = buildTreeHelper(preorder, inorder, preorderIndex + 1, leftBoundary, inorderIndex - 1);
            // Construct the right subtree.
            // All elements after the root's position in inorder
            // belong to the right subtree.
            //
            // Continue with the next preorder index.
            currentNode->right = buildTreeHelper(preorder, inorder, preorderIndex + 1, inorderIndex + 1, rightBoundary);
        }
    }
    // If the current preorder element is not found
    // in the current inorder range, skip this element
    // and try the next preorder element.
    if (!isRootFoundInInorder) {
        return buildTreeHelper(preorder, inorder, preorderIndex + 1, leftBoundary, rightBoundary);
    }
    // Return the constructed node along with its subtrees.
    return currentNode;
}

// Wrapper function to construct a binary tree
// using preorder and inorder traversals.
TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
    // Pointer to store the root of the constructed tree.
    TreeNode* root;
    // Start processing preorder elements from index 0.
    int preorderIndex = 0;
    // Initially, the entire inorder range is available
    // for constructing the binary tree.
    root = buildTreeHelper(preorder, inorder, preorderIndex, 0, inorder.size() - 1);
    // Return the root of the constructed binary tree.
    return root;
}

//----------------------------------------------//
TreeNode* buildTreeHelper01(vector<int>& preorder, vector<int>& inorder, int& preorderIndex, int leftBoundary, int rightBoundary) {
    // Base case 1:
    // If the current inorder range is invalid,
    // there are no elements available to construct a subtree.
    if (leftBoundary > rightBoundary) {
        return nullptr;
    }
    // Base case 2:
    // If all preorder elements have been processed,
    // there are no more nodes available to construct.
    if (preorderIndex == preorder.size()) {
        return nullptr;
    }
    // Initialize the current node as nullptr.
    // It will be created once the root element is found
    // in the current inorder range.
    TreeNode* currentNode = nullptr;
    // Search for the current preorder element in the
    // specified inorder range to identify its position.
    for (int inorderIndex = leftBoundary; inorderIndex <= rightBoundary;  inorderIndex++) {
        if (preorder[preorderIndex] == inorder[inorderIndex]) {
            // The current preorder element is found in inorder.
            // This element represents the root of the current subtree.
            currentNode = new TreeNode(preorder[preorderIndex]);
            // Move to the next preorder element because
            // the current root element has been processed.
            //
            // preorderIndex is passed by reference, so this
            // update is shared across recursive function calls.
            preorderIndex++;
            // Construct the left subtree.
            // All elements before the root's position in inorder
            // belong to the left subtree.
            //
            // The updated preorderIndex is used to process
            // the next available preorder element.
            currentNode->left = buildTreeHelper01(preorder, inorder, preorderIndex, leftBoundary, inorderIndex - 1);
            // Construct the right subtree.
            // All elements after the root's position in inorder
            // belong to the right subtree.
            //
            // Continue using the shared preorderIndex after
            // the left subtree has been completely constructed.
            currentNode->right = buildTreeHelper01(preorder, inorder, preorderIndex, inorderIndex + 1, rightBoundary);
            // The root position has been found and both
            // subtrees have been constructed.
            // No need to continue searching the inorder range.
            break;
        }
    }
    // Return the constructed node.
    // If no matching element was found, currentNode remains nullptr.
    return currentNode;
}

// Wrapper function to construct a binary tree
// using preorder and inorder traversals.
TreeNode* buildTree01(vector<int>& preorder, vector<int>& inorder) {
    // Pointer to store the root of the constructed binary tree.
    TreeNode* root;
    // Initialize the preorder index to 0.
    // This indicates that we start processing from
    // the first element of the preorder traversal.
    int preorderIndex = 0;
    // Construct the binary tree recursively.
    //
    // Initially, the entire inorder range is available
    // for constructing the binary tree.
    root = buildTreeHelper01(preorder, inorder, preorderIndex, 0, inorder.size() - 1);
    // Return the root of the constructed binary tree.
    return root;
}

//----------------------------------------------//
TreeNode* buildTreeHelper02(vector<int>& preorder, vector<int>& inorder, int& preorderIndex, int leftBoundary, int rightBoundary, unordered_map<int, int>& inorderIndexMap) {
    // Base case 1:
    // If the current inorder range is invalid,
    // there are no elements available to construct a subtree.
    if (leftBoundary > rightBoundary) {
        return nullptr;
    }
    // Base case 2:
    // If all preorder elements have been processed,
    // there are no more nodes available to construct.
    if (preorderIndex == preorder.size()) {
        return nullptr;
    }
    // The current preorder element represents the root
    // of the current subtree.
    TreeNode* currentNode = new TreeNode(preorder[preorderIndex]);
    
    // No explicit boundary check is required for inorderIndex because
    // preorder and inorder are assumed to represent the same valid binary tree
    // with unique node values. The preorder traversal selects the root of the
    // current subtree, and the inorder boundaries guarantee that its position
    // lies within the current subtree's range.

    // Find the position of the current root element
    // in the inorder traversal using the hashmap.
    //
    // This avoids searching the inorder array repeatedly.
    int inorderIndex = inorderIndexMap[preorder[preorderIndex]];
    // Move to the next preorder element because
    // the current root element has been processed.
    //
    // preorderIndex is passed by reference, so its updated
    // value is shared across all recursive calls.
    preorderIndex++;
    // Construct the left subtree.
    // All elements before the root's position in inorder
    // belong to the left subtree.
    currentNode->left = buildTreeHelper02(preorder, inorder, preorderIndex, leftBoundary, inorderIndex - 1, inorderIndexMap);
    // Construct the right subtree.
    // All elements after the root's position in inorder
    // belong to the right subtree.
    //
    // Continue using the updated preorderIndex after
    // the left subtree has been completely constructed.
    currentNode->right = buildTreeHelper02(preorder, inorder, preorderIndex, inorderIndex + 1, rightBoundary, inorderIndexMap);
    // Return the constructed node along with its subtrees.
    return currentNode;
}

// Wrapper function to construct a binary tree
// using preorder and inorder traversals.
TreeNode* buildTree02(vector<int>& preorder, vector<int>& inorder) {
    // Store each inorder element as the key
    // and its corresponding index as the value.
    //
    // This allows us to find the root's position
    // in O(1) average time.
    unordered_map<int, int> inorderIndexMap;
    for (int index = 0; index < inorder.size(); index++) {
        inorderIndexMap[inorder[index]] = index;
    }
    // Start processing preorder elements from index 0.
    int preorderIndex = 0;
    // Initially, the entire inorder range is available
    // for constructing the binary tree.
    return buildTreeHelper02(preorder, inorder, preorderIndex, 0, inorder.size() - 1, inorderIndexMap);
}

//int main(){
//    vector<int> inorder = {3, 1, 4, 0, 5, 2};
//    vector<int> preorder = {0, 1, 3, 4, 2, 5};
//    TreeNode* root = buildTree02(preorder, inorder);
//    cout << root->val << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// Morris traversal for Inorder - GFG / 94. Binary Tree Inorder Traversal - LeetCode
vector<int> inorderTraversal(TreeNode* root) {
    vector<int> inorderTraversal;
    // Start traversal from the root node.
    TreeNode* currentNode = root;
    while(currentNode != nullptr) {
        // Case 1: If the current node does not have a left child,
        // visit the current node and move to its right child.
        if(currentNode->left == nullptr) {
            inorderTraversal.push_back(currentNode->val);
            currentNode = currentNode->right;
        }
        else {
            // Find the inorder predecessor of the current node.
            // It is the rightmost node in the current node's left subtree.
            TreeNode* inorderPredecessor = currentNode->left;
            // Keep moving right until we reach the rightmost node
            // or find an existing temporary thread pointing to currentNode.
            while(inorderPredecessor->right != nullptr && inorderPredecessor->right != currentNode) {
                inorderPredecessor = inorderPredecessor->right;
            }
            // Case 2A: If the inorder predecessor's right pointer is NULL,
            // create a temporary thread pointing back to the current node.
            // Then move to the left subtree to process its nodes first.
            if(inorderPredecessor->right == nullptr) {
                inorderPredecessor->right = currentNode;
                currentNode = currentNode->left;
            }
            else {
                // Case 2B: If the predecessor's right pointer already
                // points to the current node, we have finished processing
                // the left subtree.
                // Remove the temporary thread to restore the original tree.
                inorderPredecessor->right = nullptr;
                // Visit the current node because inorder follows Left -> Root -> Right.
                inorderTraversal.push_back(currentNode->val);
                // Move to the right subtree.
                currentNode = currentNode->right;
            }
        }
    }
    // Return the nodes in inorder traversal sequence.
    return inorderTraversal;
}

//int main(){
//    TreeNode* root = new TreeNode(1);
//    root->left = new TreeNode(2);
//    root->left->left = new TreeNode(4);
//    root->left->right = new TreeNode(5);
//    root->left->right->right = new TreeNode(6);
//    root->right = new TreeNode(3);
//    vector<int> inorder = inorderTraversal(root);
//    for(auto node : inorder){
//        cout << node << ", ";
//    }
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// Morris Traversal for Preorder - GFG / 144. Binary Tree Preorder Traversal - LeetCode
vector<int> preorderTraversal(TreeNode* root) {
    vector<int> preorderTraversal;
    // Start traversal from the root node.
    TreeNode* currentNode = root;
    while(currentNode != nullptr) {
        // Case 1: If the current node does not have a left child,
        // visit the current node and move to its right child.
        if(currentNode->left == nullptr) {
            preorderTraversal.push_back(currentNode->val);
            currentNode = currentNode->right;
        }
        else {
            // Find the inorder predecessor of the current node.
            // It is the rightmost node in the current node's left subtree.
            TreeNode* inorderPredecessor = currentNode->left;
            // Move to the rightmost node of the left subtree.
            // Stop if we reach NULL or find an existing thread
            // pointing back to the current node.
            while(inorderPredecessor->right != nullptr && inorderPredecessor->right != currentNode) {
                inorderPredecessor = inorderPredecessor->right;
            }
            // Case 2A: If the predecessor's right pointer is NULL,
            // this is our first visit to the current node.
            if(inorderPredecessor->right == nullptr) {
                // Create a temporary thread to return to currentNode
                // after completing the left subtree.
                inorderPredecessor->right = currentNode;
                // Visit the current node BEFORE moving to its left subtree.
                // This follows preorder: Root -> Left -> Right.
                preorderTraversal.push_back(currentNode->val);
                // Move to the left subtree.
                currentNode = currentNode->left;
            }
            else {
                // Case 2B: If the predecessor's right pointer already
                // points to currentNode, the left subtree is completed.
                // Remove the temporary thread to restore the original tree.
                inorderPredecessor->right = nullptr;
                // Move to the right subtree.
                currentNode = currentNode->right;
            }
        }
    }
    // Return the nodes in preorder traversal sequence.
    return preorderTraversal;
}

//int main(){
//    TreeNode* root = new TreeNode(1);
//    root->left = new TreeNode(2);
//    root->left->left = new TreeNode(4);
//    root->left->right = new TreeNode(5);
//    root->left->right->right = new TreeNode(6);
//    root->right = new TreeNode(3);
//    vector<int> inorder = preorderTraversal(root);
//    for(auto node : inorder){
//        cout << node << ", ";
//    }
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 124. Binary Tree Maximum Path Sum
// DRY-RUN
// Test Case
//    (1)
//(-2)   (3)
int maxPathSumHelper(TreeNode* root, int& maximumPathSum) {
    // Base case: If the current node is NULL,
    // it contributes 0 to the path sum.
    if(root == nullptr) {
        return 0;
    }
    // Recursively calculate the maximum path sum
    // that can be extended from the left subtree.
    int leftMaxPathSum = maxPathSumHelper(root->left, maximumPathSum);
    // Recursively calculate the maximum path sum
    // that can be extended from the right subtree.
    int rightMaxPathSum = maxPathSumHelper(root->right, maximumPathSum);
    // Case 1: The maximum path passes through the current node
    // and includes contributions from both left and right subtrees.
    // Path: Left Subtree -> Root -> Right Subtree.
    maximumPathSum = max(maximumPathSum, leftMaxPathSum + rightMaxPathSum + root->val);
    // Case 2: The maximum path includes only the left subtree
    // and the current node.
    maximumPathSum = max(maximumPathSum, leftMaxPathSum + root->val);
    // Case 3: The maximum path includes only the right subtree
    // and the current node.
    maximumPathSum = max(maximumPathSum, rightMaxPathSum + root->val);
    // Case 4: The maximum path consists of the current node alone.
    maximumPathSum = max(maximumPathSum, root->val);
    // Return the maximum path sum that can be extended
    // to the parent node.
    //
    // We can return either:
    // 1. Current node + maximum path from the left subtree.
    // 2. Current node + maximum path from the right subtree.
    // 3. Current node alone.
    //
    // We cannot return a path containing both left and right
    // subtrees because that would create two branches, which
    // cannot be extended as a single path by the parent.
    return max(max(leftMaxPathSum, rightMaxPathSum) + root->val, root->val);
}

int maxPathSum(TreeNode* root) {
    // Initialize the global maximum path sum with INT_MIN
    // because the tree can contain negative values.
    int maximumPathSum = INT_MIN;
    // Calculate the maximum path sum using recursion.
    maxPathSumHelper(root, maximumPathSum);
    // Return the maximum path sum found in the entire tree.
    return maximumPathSum;
}

//int main(){
//    TreeNode* root = new TreeNode(-10);
//    root->left = new TreeNode(9);
//    root->right = new TreeNode(20);
//    root->right->left = new TreeNode(15);
//    root->right->right = new TreeNode(7);
//    cout << maxPathSum(root) << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 297. Serialize and Deserialize Binary Tree
class Codec {
    // Helper function to extract a node value from the serialized string.
    // It also handles NULL markers (#) and updates the index accordingly.
    TreeNode* getNodeFromDataString(string& serializedData, int& index) {
        string nodeValue = "";
        // Read the node value until we encounter a NULL marker (#)
        // or a delimiter (,).
        while(serializedData[index] != '#' && serializedData[index] != ',') {
            nodeValue.push_back(serializedData[index++]);
        }
        // Move the index forward:
        // If we encounter '#', skip both '#' and ','.
        // Otherwise, skip only the ',' delimiter.
        index += index < serializedData.size() && serializedData[index] == '#' ? 2 : 1;
        // If the extracted value is empty, it represents a NULL node.
        // Otherwise, convert the string value into an integer
        // and create a new TreeNode.
        return nodeValue.empty() ? nullptr : new TreeNode(stoi(nodeValue));
    }

public:
    // Encodes a binary tree into a single string using level-order traversal.
    string serialize(TreeNode* root) {
        string serializedData = "";
        // If the tree is empty, return an empty string.
        if(root == nullptr) {
            return serializedData;
        }
        // Use a queue to perform level-order traversal (BFS).
        queue<TreeNode*> todo;
        todo.push(root);
        // Store the root node's value in the serialized string.
        serializedData += to_string(todo.front()->val) + ",";
        while(!todo.empty()) {
            // Get the number of nodes currently present at this level.
            int levelSize = todo.size();
            for(int i = 0; i < levelSize; i++) {
                // Get the front node and remove it from the queue.
                TreeNode* currentNode = todo.front();
                todo.pop();
                // Process the left child.
                if(currentNode->left != nullptr) {
                    // Store the left child's value.
                    serializedData += to_string(currentNode->left->val) + ",";
                    // Add the left child to the queue for further processing.
                    todo.push(currentNode->left);
                }
                else {
                    // Store '#' to represent a NULL left child.
                    serializedData.append("#,");
                }
                // Process the right child.
                if(currentNode->right != nullptr) {
                    // Store the right child's value.
                    serializedData += to_string(currentNode->right->val) + ",";
                    // Add the right child to the queue for further processing.
                    todo.push(currentNode->right);
                }
                else {
                    // Store '#' to represent a NULL right child.
                    serializedData.append("#,");
                }
            }
        }
        // Return the serialized representation of the binary tree.
        return serializedData;
    }


    // Decodes the serialized string and reconstructs the original binary tree.
    TreeNode* deserialize(string serializedData) {
        TreeNode* root = nullptr;
        // If the serialized string is empty, the original tree was empty.
        if(serializedData.empty()) {
            return nullptr;
        }
        // Index keeps track of our current position in the serialized string.
        int index = 0;
        // Use a queue to reconstruct the tree level by level.
        queue<TreeNode*> todo;
        // Extract the root node from the serialized string.
        root = getNodeFromDataString(serializedData, index);
        // Add the root node to the queue for child reconstruction.
        todo.push(root);
        while(!todo.empty()) {
            // Get the number of nodes currently waiting for their children.
            int levelSize = todo.size();
            for(int i = 0; i < levelSize; i++) {
                // Get the front node whose children need to be reconstructed.
                TreeNode* currentNode = todo.front();
                todo.pop();
                // Extract the left and right children from the serialized string.
                TreeNode* leftChild = getNodeFromDataString(serializedData, index);
                TreeNode* rightChild = getNodeFromDataString(serializedData, index);
                // If the left child is not NULL, attach it to the current node
                // and add it to the queue for further processing.
                if(leftChild != nullptr) {
                    currentNode->left = leftChild;
                    todo.push(leftChild);
                }
                // If the right child is not NULL, attach it to the current node
                // and add it to the queue for further processing.
                if(rightChild != nullptr) {
                    currentNode->right = rightChild;
                    todo.push(rightChild);
                }
            }
        }
        // Return the reconstructed binary tree.
        return root;
    }
};

//----------------------------------------------//
class CodecTuf {
public:
    // Encodes a binary tree into a single string using level-order traversal.
    string serialize(TreeNode* root) {
        // If the tree is empty, return an empty string.
        if(root == nullptr) {
            return "";
        }
        // Stringstream is used to build the serialized string efficiently.
        stringstream serializedData;
        // Use a queue to perform level-order traversal (BFS).
        queue<TreeNode*> todo;
        todo.push(root);
        while(!todo.empty()) {
            // Get the front node from the queue and remove it.
            TreeNode* currentNode = todo.front();
            todo.pop();
            // If the current node is NULL, store '#' as a NULL marker.
            if(currentNode == nullptr) {
                serializedData << "#,";
            }
            else {

                // Store the current node's value followed by a comma.
                serializedData << currentNode->val << ",";
                // Add both children to the queue.
                // NULL children are also added so that the original
                // tree structure can be reconstructed during deserialization.
                todo.push(currentNode->left);
                todo.push(currentNode->right);
            }
        }
        // Convert the stringstream into a string and return it.
        return serializedData.str();
    }

    // Decodes the serialized string and reconstructs the original binary tree.
    TreeNode* deserialize(string serializedData) {
        // If the serialized string is empty, return an empty tree.
        if(serializedData.empty()) {
            return nullptr;
        }
        // Create a stringstream to read the serialized data token by token.
        stringstream dataStream(serializedData);
        // Temporary string to store each extracted value or NULL marker.
        string nodeValue;
        // Extract the first value, which represents the root node.
        getline(dataStream, nodeValue, ',');
        // Create the root node using the extracted integer value.
        TreeNode* root = new TreeNode(stoi(nodeValue));
        // Use a queue to reconstruct the tree level by level.
        queue<TreeNode*> todo;
        todo.push(root);
        while(!todo.empty()) {
            // Get the front node whose children need to be reconstructed.
            TreeNode* currentNode = todo.front();
            todo.pop();
            // Extract the next token, which represents the left child.
            getline(dataStream, nodeValue, ',');
            // If the extracted value is not '#', create the left child.
            if(nodeValue != "#") {
                TreeNode* leftChild = new TreeNode(stoi(nodeValue));
                // Attach the newly created node to the current node.
                currentNode->left = leftChild;
                // Add the left child to the queue for further processing.
                todo.push(leftChild);
            }
            // Extract the next token, which represents the right child.
            getline(dataStream, nodeValue, ',');
            // If the extracted value is not '#', create the right child.
            if(nodeValue != "#") {
                TreeNode* rightChild = new TreeNode(stoi(nodeValue));
                // Attach the newly created node to the current node.
                currentNode->right = rightChild;
                // Add the right child to the queue for further processing.
                todo.push(rightChild);
            }
        }
        // Return the reconstructed binary tree.
        return root;
    }
};

//int main(){
//    TreeNode* root = new TreeNode(1);
//    root->left = new TreeNode(2);
//    root->left->left = new TreeNode(4);
//    root->left->left->left = new TreeNode(5);
//    root->left->left->right = new TreeNode(6);
//    root->right = new TreeNode(3);
////    Codec* codec = new Codec();
//    CodecTuf* codec = new CodecTuf();
//    string serializeTree = codec->serialize(root);
//    cout << serializeTree << endl;
//    root = codec->deserialize(serializeTree);
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
