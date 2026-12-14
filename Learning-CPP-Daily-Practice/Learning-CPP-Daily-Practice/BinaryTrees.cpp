#include <iostream>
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
