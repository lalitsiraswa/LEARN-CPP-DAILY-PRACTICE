#include <iostream>
using namespace std;

//----------------------------------------------//----------------------------------------------//
struct Tree_Node{
    int val;
    Tree_Node* left;
    Tree_Node* right;
    Tree_Node(): val(0), left(nullptr), right(nullptr){}
    Tree_Node(int val): val(val), left(nullptr), right(nullptr){}
    Tree_Node(int val, Tree_Node* left, Tree_Node* right): val(val), left(left), right(right){}
};

//----------------------------------------------//----------------------------------------------//
// 701. Insert into a Binary Search Tree
Tree_Node* insertIntoBST(Tree_Node* root, int valueToInsert) {
    // Base case: If we reach a NULL position,
    // create a new node with the given value.
    // This is the correct position to insert the new node.
    if(root == nullptr) {
        return new Tree_Node(valueToInsert);
    }
    // If the value to insert is smaller than the current node's value,
    // it belongs in the left subtree.
    if(valueToInsert < root->val) {
        // Recursively insert the value into the left subtree.
        // Update the left pointer with the returned subtree root.
        root->left = insertIntoBST(root->left, valueToInsert);
    }
    else {
        // If the value is greater than or equal to the current node's value,
        // insert it into the right subtree.
        // Recursively insert the value into the right subtree.
        root->right = insertIntoBST(root->right, valueToInsert);
    }
    // Return the current node because it remains the root
    // of the subtree after insertion.
    return root;
}

//int main(){
//    Tree_Node* root = new Tree_Node(4);
//    root->left = new Tree_Node(2);
//    root->left->left = new Tree_Node(1);
//    root->left->right = new Tree_Node(3);
//    root->right = new Tree_Node(7);
//    root = insertIntoBST(root, 5);
//    root = insertIntoBST(root, 6);
//    root = insertIntoBST(root, 10);
//    cout << root->val << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 235. Lowest Common Ancestor of a Binary Search Tree
// Helper function to find and store the root-to-node paths for both p and q.
void lowestCommonAncestorHelper(Tree_Node* currentNode, Tree_Node* nodeP, Tree_Node* nodeQ, vector<Tree_Node*>& currentPath, unordered_map<Tree_Node*, vector<Tree_Node*>>& nodePaths) {
    // Base case: If the current node is NULL, stop traversing this branch.
    if(currentNode == nullptr){
        return;
    }
    // Add the current node to the path from the root to this node.
    currentPath.push_back(currentNode);
    // If the current node is either p or q,
    // store the complete root-to-node path in the map.
    if(currentNode == nodeP || currentNode == nodeQ){
        nodePaths[currentNode] = currentPath;
    }
    // Recursively traverse the left subtree.
    lowestCommonAncestorHelper(currentNode->left, nodeP, nodeQ, currentPath, nodePaths);
    // Recursively traverse the right subtree.
    lowestCommonAncestorHelper(currentNode->right, nodeP, nodeQ, currentPath, nodePaths);
    // Backtrack: Remove the current node before returning to its parent.
    // This ensures that currentPath represents the correct path
    // when exploring another branch of the tree.
    currentPath.pop_back();
}

Tree_Node* lowestCommonAncestor(Tree_Node* root, Tree_Node* p, Tree_Node* q) {
    // Stores the current path during DFS traversal.
    vector<Tree_Node*> currentPath;
    // Stores the root-to-node paths for p and q.
    // Key   : Target node pointer.
    // Value : Path from the root to that target node.
    unordered_map<Tree_Node*, vector<Tree_Node*>> nodePaths;
    // Perform DFS to find and store the paths of both target nodes.
    lowestCommonAncestorHelper(root, p, q, currentPath, nodePaths);
    // Retrieve the root-to-p and root-to-q paths.
    vector<Tree_Node*> pathToP = nodePaths[p];
    vector<Tree_Node*> pathToQ = nodePaths[q];
    // This pointer will store the Lowest Common Ancestor.
    Tree_Node* lowestCommonAncestorNode = nullptr;
    // Compare both paths starting from the root.
    // The last common node in both paths is the LCA.
    for(int i = 0; i < pathToP.size(); i++){
        // Ensure that the current index exists in both paths
        // and check whether both paths contain the same node.
        if(i < pathToQ.size() && pathToP[i] == pathToQ[i]){
            // Update the LCA whenever a common node is found.
            lowestCommonAncestorNode = pathToP[i];
        }
        else{
            // Stop when the paths no longer contain common nodes.
            break;
        }
    }
    // Return the deepest common node found in both paths.
    return lowestCommonAncestorNode;
}

//----------------------------------------------//
// Helper function to find the path from the root to a target node.
// Returns true if the target node is found; otherwise, returns false.
bool lowestCommonAncestorFindPathHelper(Tree_Node* currentNode, vector<Tree_Node*>& currentPath, Tree_Node* targetNode) {
    // Base case: If the current node is NULL, the target cannot
    // be found in this subtree.
    if(currentNode == nullptr){
        return false;
    }
    // Add the current node to the path.
    // This maintains the path from the root to the current node.
    currentPath.push_back(currentNode);
    // If the current node is the target node, we have found the path.
    // Return true without removing the node from the path.
    if(currentNode == targetNode){
        return true;
    }
    // Search for the target node in the left subtree.
    // If found, return true and preserve the current path.
    if(lowestCommonAncestorFindPathHelper(currentNode->left, currentPath, targetNode)){
        return true;
    }
    // Search for the target node in the right subtree.
    // If found, return true and preserve the current path.
    if(lowestCommonAncestorFindPathHelper(currentNode->right, currentPath, targetNode)){
        return true;
    }
    // Backtracking:
    // The target node was not found in either subtree.
    // Remove the current node before returning to the parent.
    currentPath.pop_back();
    // Return false because the target node was not found
    // in the current subtree.
    return false;
}

Tree_Node* lowestCommonAncestor01(Tree_Node* root, Tree_Node* p, Tree_Node* q) {
    // Stores the Lowest Common Ancestor.
    Tree_Node* lowestCommonAncestorNode = nullptr;
    // Stores the root-to-p path.
    vector<Tree_Node*> pathToPNode;
    // Find and store the path from the root to node p.
    lowestCommonAncestorFindPathHelper(root, pathToPNode, p);
    // Stores the root-to-q path.
    vector<Tree_Node*> pathToQNode;
    // Find and store the path from the root to node q.
    lowestCommonAncestorFindPathHelper(root, pathToQNode, q);
    // Compare both paths starting from the root.
    // The last common node in both paths is the LCA.
    for(int i = 0; i < pathToPNode.size(); i++){
        // Check whether the current index exists in both paths
        // and whether both paths contain the same node.
        if(i < pathToQNode.size() && pathToPNode[i] == pathToQNode[i]){
            // Update the LCA whenever a common node is found.
            lowestCommonAncestorNode = pathToPNode[i];
        }
        else{
            // Stop when the paths are no longer identical.
            break;
        }
    }
    // Return the last common node found in both paths.
    return lowestCommonAncestorNode;
}

//----------------------------------------------//
// Recursive function to find the Lowest Common Ancestor (LCA)
// of two target nodes in a binary tree.
Tree_Node* lowestCommonAncestorTuf(Tree_Node* currentNode, Tree_Node* targetNodeP, Tree_Node* targetNodeQ) {
    // Base case:
    // 1. If the current node is NULL, return NULL.
    // 2. If the current node matches either target node,
    //    return the current node.
    if(currentNode == nullptr || currentNode == targetNodeP || currentNode == targetNodeQ){
        return currentNode;
    }
    // Recursively search for the target nodes in the left subtree.
    Tree_Node* leftSubtreeResult = lowestCommonAncestorTuf(currentNode->left, targetNodeP, targetNodeQ);
    // Recursively search for the target nodes in the right subtree.
    Tree_Node* rightSubtreeResult = lowestCommonAncestorTuf(currentNode->right, targetNodeP, targetNodeQ);
    // If the left subtree does not contain either target node,
    // return the result obtained from the right subtree.
    if(leftSubtreeResult == nullptr){
        return rightSubtreeResult;
    }
    // If the right subtree does not contain either target node,
    // return the result obtained from the left subtree.
    if(rightSubtreeResult == nullptr){
        return leftSubtreeResult;
    }
    // If both results are non-NULL, it means:
    // One target node was found in the left subtree,
    // and the other target node was found in the right subtree.
    // Therefore, the current node is their Lowest Common Ancestor.
    return currentNode;
}

//int main(){
//    Tree_Node* root = new Tree_Node(6);
//    root->left = new Tree_Node(2);
//    root->left->left = new Tree_Node(0);
//    root->left->right = new Tree_Node(4);
//    root->left->right->left = new Tree_Node(3);
//    root->left->right->right = new Tree_Node(5);
//    root->right = new Tree_Node(8);
//    root->right->left = new Tree_Node(7);
//    root->right->right = new Tree_Node(9);
//    Tree_Node* lowestCommonAncestorNode = lowestCommonAncestorTuf(root, root->left, root->right);
//    cout << lowestCommonAncestorNode->val << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
