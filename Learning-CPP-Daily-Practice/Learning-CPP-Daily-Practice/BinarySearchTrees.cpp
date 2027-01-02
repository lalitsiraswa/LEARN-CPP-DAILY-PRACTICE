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
// 450. Delete Node in a BST
// Helper function to find a node with the given target value in a BST.
// It also maintains a reference to the parent of the target node.
//
// Parameters:
// currentNode : Current node being visited during BST traversal.
// targetValue : Value of the node that we want to find.
// parentNode  : Stores the parent of the current node.
//
// Returns:
// Pointer to the target node if found.
// nullptr if the target node does not exist.
Tree_Node* findTreeNode(Tree_Node* currentNode, int targetValue, Tree_Node*& parentNode) {
    // BASE CASE:
    // If we reach a NULL node, it means the target value
    // does not exist in the BST.
    if(currentNode == nullptr){
        return nullptr;
    }
    // If the current node contains the target value,
    // we have found the node that needs to be deleted.
    //
    // Return the current node.
    // Do not update parentNode because it already contains
    // the parent of the current node.
    if(currentNode->val == targetValue){
        return currentNode;
    }
    // BST PROPERTY:
    // All values smaller than the current node are present
    // in its left subtree.
    //
    // Therefore, if the target value is smaller,
    // search only in the left subtree.
    if(targetValue < currentNode->val){
        // Before moving to the left child,
        // update parentNode with the current node.
        //
        // This is important because if the target is found
        // in the next recursive call, we need its parent
        // to reconnect the tree after deletion.
        parentNode = currentNode;
        return findTreeNode(currentNode->left, targetValue, parentNode);
    }
    // If the target value is greater than the current node,
    // search only in the right subtree.
    //
    // Update parentNode before moving to the right child.
    parentNode = currentNode;
    return findTreeNode(currentNode->right, targetValue, parentNode);
}

// Function to delete a node with the given key from a BST.
//
// We first find the target node and its parent.
// Then we reconnect the appropriate subtrees to maintain
// the Binary Search Tree property.
//
// Finally, we delete the target node and return the updated root.
Tree_Node* deleteNode(Tree_Node* root, int key) {
    // Initially, we don't know the parent of the target node.
    //
    // If the target node itself is the root,
    // its parent will remain nullptr.
    Tree_Node* parentNode = nullptr;
    // Find the target node and simultaneously store its parent.
    //
    // targetNode : Node that needs to be deleted.
    // parentNode : Parent of the target node.
    Tree_Node* targetNode = findTreeNode(root, key, parentNode);
    // If targetNode is nullptr, the key does not exist.
    // In that case, there is nothing to delete.
    if(targetNode != nullptr){
        // --------------------------------------------------
        // CASE 1: THE TARGET NODE IS THE ROOT NODE.
        // --------------------------------------------------
        //
        // If parentNode is nullptr, it means the target node
        // is the root because the root has no parent.
        //
        // We need to update the root pointer after deletion.
        if(parentNode == nullptr){
            // CASE 1A:
            // The target node has a right subtree.
            //
            // Instead of deleting the right subtree,
            // we will make it the new root.
            //
            // However, we must first attach the target node's
            // left subtree to the appropriate position
            // in the right subtree.
            if(targetNode->right != nullptr){
                // Find the leftmost node in the target's
                // right subtree.
                //
                // This is the inorder successor position:
                // the smallest value in the right subtree.
                Tree_Node* leftmostNode = targetNode->right;
                // Keep moving left until we reach the
                // leftmost node.
                //
                // This node is the correct position where
                // we can attach the target's left subtree
                // without violating the BST property.
                while(leftmostNode->left != nullptr){
                    leftmostNode = leftmostNode->left;
                }
                // Attach the target node's entire left subtree
                // to the left side of the leftmost node.
                //
                // This preserves all the nodes from the
                // original left subtree.
                leftmostNode->left = targetNode->left;
                // The target node is the root, so update root.
                //
                // Its right subtree becomes the new root.
                root = targetNode->right;
            }
            else{
                // CASE 1B:
                // The target node does not have a right subtree.
                //
                // In this situation, its left subtree can
                // directly become the new root.
                //
                // If the left subtree is also NULL,
                // the tree becomes empty.
                root = targetNode->left;
            }
        }
        // --------------------------------------------------
        // CASE 2: THE TARGET NODE IS NOT THE ROOT NODE.
        // --------------------------------------------------
        //
        // Here, parentNode contains the parent of targetNode.
        //
        // We don't need to update the root pointer.
        // Instead, we reconnect the appropriate child pointer
        // of the parent node.
        else{
            // CASE 2A:
            // The target node has a right subtree.
            //
            // We will connect the parent's appropriate child
            // to the target node's right subtree.
            //
            // Before doing that, we must attach the target's
            // left subtree to the leftmost node of its
            // right subtree.
            if(targetNode->right != nullptr){
                // Start from the target node's right child.
                Tree_Node* leftmostNode = targetNode->right;
                // Find the leftmost node in the right subtree.
                //
                // This node is the smallest node in the
                // target's right subtree.
                while(leftmostNode->left != nullptr){
                    leftmostNode = leftmostNode->left;
                }
                // Attach the target node's left subtree
                // to the leftmost node.
                //
                // This ensures that no nodes from the
                // target's left subtree are lost.
                leftmostNode->left = targetNode->left;
                // Now reconnect the target node's parent
                // to the target node's right subtree.
                //
                // We must identify whether the target node
                // is the left or right child of its parent.
                if(targetNode->val > parentNode->val){
                    // The target node is the RIGHT child
                    // of its parent.
                    //
                    // Replace the parent's right pointer
                    // with the target node's right subtree.
                    parentNode->right = targetNode->right;
                }
                else{
                    // The target node is the LEFT child
                    // of its parent.
                    //
                    // Replace the parent's left pointer
                    // with the target node's right subtree.
                    parentNode->left = targetNode->right;
                }
            }
            // CASE 2B:
            // The target node does not have a right subtree.
            //
            // In this case, we don't need to find the
            // leftmost node or perform any additional
            // subtree attachment.
            //
            // We can directly connect the parent's child
            // pointer to the target node's left subtree.
            else{
                if(targetNode->val > parentNode->val){
                    // The target node is the RIGHT child
                    // of its parent.
                    //
                    // Connect the parent's right pointer
                    // directly to the target's left subtree.
                    parentNode->right = targetNode->left;
                }
                else{
                    // The target node is the LEFT child
                    // of its parent.
                    //
                    // Connect the parent's left pointer
                    // directly to the target's left subtree.
                    parentNode->left = targetNode->left;
                }
            }
        }
        // IMPORTANT:
        // All necessary pointers have now been reconnected.
        //
        // We can safely delete the target node.
        //
        // Deleting this node does not delete its child subtrees
        // because Tree_Node pointers are raw pointers.
        // Those subtrees remain accessible through the
        // pointers we reconnected above.
        delete targetNode;
    }
    // Return the updated root of the BST.
    //
    // The root may have changed if we deleted the original root.
    // Otherwise, it remains the same.
    return root;
}

//int main(){
//    Tree_Node* root = new Tree_Node(4);
//    root->right = new Tree_Node(7);
//    root->right->left = new Tree_Node(6);
//    root->right->left->left = new Tree_Node(5);
//    root->right->right = new Tree_Node(8);
//    root->right->right->right = new Tree_Node(9);
//    root = deleteNode(root, 7);
//    cout << root->val << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// Predecessor and Successor in BST - GFG
// Performs an inorder traversal of the BST and stores all nodes
// in a vector. Inorder traversal of a BST gives nodes in sorted order.
void storeInorderNodes(Tree_Node* root, vector<Tree_Node*>& inorderNodes) {
    // Base case: If the current node is NULL, there is nothing to process.
    if(root == nullptr){
        return;
    }
    // Step 1: Visit the left subtree first.
    storeInorderNodes(root->left, inorderNodes);
    // Step 2: Store the current node.
    // Since this is inorder traversal, nodes are stored in sorted order.
    inorderNodes.push_back(root);
    // Step 3: Visit the right subtree.
    storeInorderNodes(root->right, inorderNodes);
}

// Finds the predecessor and successor of the given key
// using the sorted list of BST nodes.
vector<Tree_Node*> findPredecessorAndSuccessor(Tree_Node* root, int key) {
    // Stores all BST nodes in sorted order using inorder traversal.
    vector<Tree_Node*> inorderNodes;
    storeInorderNodes(root, inorderNodes);
    // Initially, assume that predecessor and successor do not exist.
    // INT_MIN and INT_MAX act as placeholder values.
    Tree_Node* predecessorNode = new Tree_Node(INT_MIN);
    Tree_Node* successorNode = new Tree_Node(INT_MAX);
    // Traverse all nodes stored in sorted order.
    for(auto currentNode : inorderNodes){
        // Predecessor:
        // The largest value that is strictly smaller than the given key.
        // Update the predecessor whenever we find a smaller value
        // that is greater than the previously selected predecessor.
        if(currentNode->val < key && currentNode->val > predecessorNode->val){
            predecessorNode = currentNode;
        }
        // Successor:
        // The smallest value that is strictly greater than the given key.
        // Update the successor whenever we find a greater value
        // that is smaller than the previously selected successor.
        if(currentNode->val > key && currentNode->val < successorNode->val){
            successorNode = currentNode;
        }
    }
    // If predecessor still contains INT_MIN, it means
    // no node with a value smaller than the key was found.
    if(predecessorNode->val == INT_MIN){
        // Delete the temporary placeholder node to avoid memory leakage.
        delete predecessorNode;
        // Return nullptr because the predecessor does not exist.
        predecessorNode = nullptr;
    }
    // If successor still contains INT_MAX, it means
    // no node with a value greater than the key was found.
    if(successorNode->val == INT_MAX){
        // Delete the temporary placeholder node to avoid memory leakage.
        delete successorNode;
        // Return nullptr because the successor does not exist.
        successorNode = nullptr;
    }
    // Return both nodes:
    // Index 0 -> Predecessor
    // Index 1 -> Successor
    return {predecessorNode, successorNode};
}

//----------------------------------------------//
// Helper function to find the predecessor and successor
// of a given key in a Binary Search Tree.
//
// Parameters:
// root            : Current node being visited.
// key             : Target value for which we need predecessor and successor.
// predecessorNode : Stores the closest value smaller than the key.
// successorNode   : Stores the closest value greater than the key.
//
// Approach:
// Traverse the entire BST using DFS and update the predecessor
// and successor whenever we find a better candidate.
void findPreSucHelper(Tree_Node* currentNode, int key, Tree_Node*& predecessorNode, Tree_Node*& successorNode) {
    // BASE CASE:
    // If the current node is NULL, there is no node to process.
    if(currentNode == nullptr){
        return;
    }
    // FIND PREDECESSOR:
    // A predecessor must have a value smaller than the given key.
    //
    // We also check whether the current value is greater than
    // the previously stored predecessor.
    //
    // This ensures that we always keep the closest smaller value.
    //
    // Example:
    // key = 50
    // Previously stored predecessor = 30
    // Current node value = 40
    //
    // Since 40 < 50 and 40 > 30,
    // update the predecessor to 40.
    if(currentNode->val < key && currentNode->val > predecessorNode->val){
        predecessorNode->val = currentNode->val;
    }
    // FIND SUCCESSOR:
    // A successor must have a value greater than the given key.
    //
    // We also check whether the current value is smaller than
    // the previously stored successor.
    //
    // This ensures that we always keep the closest greater value.
    //
    // Example:
    // key = 50
    // Previously stored successor = 70
    // Current node value = 60
    //
    // Since 60 > 50 and 60 < 70,
    // update the successor to 60.
    if(currentNode->val > key && currentNode->val < successorNode->val){
        successorNode->val = currentNode->val;
    }
    // Recursively traverse the left subtree.
    // A better predecessor or successor might exist there.
    findPreSucHelper(currentNode->left, key, predecessorNode, successorNode);
    // Recursively traverse the right subtree.
    // Continue searching for closer predecessor and successor values.
    findPreSucHelper(currentNode->right, key, predecessorNode, successorNode);
}

// Function to find the predecessor and successor of a given key.
//
// Returns:
// A vector containing two pointers:
// Index 0 -> Predecessor
// Index 1 -> Successor
//
// If either does not exist, its corresponding pointer is nullptr.
vector<Tree_Node*> findPreSuc(Tree_Node* root, int key) {
    // Initialize predecessor with INT_MIN.
    //
    // This acts as a placeholder indicating that
    // we haven't found any predecessor yet.
    Tree_Node* predecessorNode = new Tree_Node(INT_MIN);
    // Initialize successor with INT_MAX.
    //
    // This acts as a placeholder indicating that
    // we haven't found any successor yet.
    Tree_Node* successorNode = new Tree_Node(INT_MAX);
    // Traverse the BST and find the closest smaller
    // and greater values relative to the given key.
    findPreSucHelper(root, key, predecessorNode, successorNode);
    // If predecessor is still INT_MIN,
    // it means no predecessor was found.
    if(predecessorNode->val == INT_MIN){
        // Delete the temporary placeholder node to avoid memory leakage.
        delete predecessorNode;
        // Set predecessor to nullptr because no smaller
        // value exists in the BST.
        predecessorNode = nullptr;
    }
    // If successor is still INT_MAX,
    // it means no successor was found.
    if(successorNode->val == INT_MAX){
        // Delete the temporary placeholder node to avoid memory leakage.
        delete successorNode;
        // Set successor to nullptr because no greater
        // value exists in the BST.
        successorNode = nullptr;
    }
    // Return both results:
    // First element  -> Predecessor
    // Second element -> Successor
    return {predecessorNode, successorNode};
}

//----------------------------------------------//
// Predecessor and Successor in BST - GFG
// Approach: Find predecessor and successor directly using BST properties.
vector<Tree_Node*> findPredecessorAndSuccessorTuf(Tree_Node* root, int key) {
    // Initially, assume that predecessor and successor do not exist.
    Tree_Node* predecessorNode = nullptr;
    Tree_Node* successorNode = nullptr;
    // Start searching for the given key from the root.
    Tree_Node* currentNode = root;
    // Traverse the BST until we find the key or reach a NULL node.
    while(currentNode != nullptr){
        // CASE 1: Current node's value is smaller than the key.
        if(currentNode->val < key){
            // Current node can be a potential predecessor.
            // We keep moving right to find a larger value that is
            // still smaller than the given key.
            predecessorNode = currentNode;
            // Move to the right subtree.
            currentNode = currentNode->right;
        }
        // CASE 2: Current node's value is greater than the key.
        else if(currentNode->val > key){
            // Current node can be a potential successor.
            // We keep moving left to find a smaller value that is
            // still greater than the given key.
            successorNode = currentNode;
            // Move to the left subtree.
            currentNode = currentNode->left;
        }
        // CASE 3: We found the node whose value matches the key.
        else{
            // FIND PREDECESSOR:
            // If the current node has a left subtree,
            // its predecessor will be the rightmost (maximum-valued)
            // node in that left subtree.
            if(currentNode->left){
                // Start traversing from the left child.
                Tree_Node* temp = currentNode->left;
                // Keep moving right to find the maximum-valued node
                // in the left subtree.
                while(temp->right != nullptr){
                    temp = temp->right;
                }
                // The rightmost node is the predecessor.
                predecessorNode = temp;
            }
            // FIND SUCCESSOR:
            // If the current node has a right subtree,
            // its successor will be the leftmost (minimum-valued)
            // node in that right subtree.
            if(currentNode->right){
                // Start traversing from the right child.
                Tree_Node* temp = currentNode->right;
                // Keep moving left to find the minimum-valued node
                // in the right subtree.
                while(temp->left != nullptr){
                    temp = temp->left;
                }
                // The leftmost node is the successor.
                successorNode = temp;
            }
            // Both predecessor and successor have been determined.
            // No further traversal is required.
            break;
        }
    }
    // Return both nodes:
    // Index 0 -> Predecessor
    // Index 1 -> Successor
    return {predecessorNode, successorNode};
}

//int main(){
//    Tree_Node* root = new Tree_Node(50);
//    root->left = new Tree_Node(30);
//    root->left->left = new Tree_Node(20);
//    root->left->right = new Tree_Node(40);
//    root->right = new Tree_Node(70);
//    root->right->left = new Tree_Node(60);
//    root->right->right = new Tree_Node(80);
//    vector<Tree_Node*> preSuc = findPredecessorAndSuccessorTuf(root, 45);
//    for(auto node : preSuc){
//        if(node != nullptr){
//            cout << " " <<  node->val << " ";
//        }
//        else{
//            cout << " NULL ";
//        }
//    }
//    cout << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 230. Kth Smallest Element in a BST
// Performs inorder traversal of the BST and stores node values
// in a vector. Inorder traversal of a BST produces values in
// ascending sorted order.
void storeInorderValues(Tree_Node* root, vector<int>& inorderValues) {
    // Base case: If the current node is NULL, return.
    if(root == nullptr){
        return;
    }
    // Step 1: Visit the left subtree first.
    // All values in the left subtree are smaller than the current node.
    storeInorderValues(root->left, inorderValues);
    // Step 2: Store the current node's value.
    // This ensures values are added in ascending order.
    inorderValues.push_back(root->val);
    // Step 3: Visit the right subtree.
    // All values in the right subtree are greater than the current node.
    storeInorderValues(root->right, inorderValues);
}

// Returns the Kth smallest element in the BST.
int kthSmallest(Tree_Node* root, int k) {
    // Stores all BST node values in ascending sorted order.
    vector<int> inorderValues;
    // Generate the sorted list using inorder traversal.
    storeInorderValues(root, inorderValues);
    // Since vector indexing starts from 0,
    // the Kth smallest element is available at index (k - 1).
    return inorderValues[k - 1];
}

//----------------------------------------------//
// 230. Kth Smallest Element in a BST
// Approach: Inorder Traversal with Early Termination
// Performs inorder traversal and finds the Kth smallest element.
// Returns true if the Kth smallest element has been found,
// otherwise returns false.
bool findKthSmallestHelper(Tree_Node* root, int& remainingK, int& kthSmallestValue) {
    // Base case: If the current node is NULL,
    // there is no node to process.
    if(root == nullptr){
        return false;
    }
    // Step 1: Visit the left subtree first.
    // Inorder traversal processes nodes in ascending order.
    // If the Kth smallest element is found in the left subtree,
    // immediately stop further traversal.
    if(findKthSmallestHelper(root->left, remainingK, kthSmallestValue)){
        return true;
    }
    // Step 2: Process the current node.
    // Decrease K because we have visited one node in sorted order.
    remainingK -= 1;
    // If K becomes 0, the current node is the Kth smallest element.
    if(remainingK == 0){
        // Store the answer.
        kthSmallestValue = root->val;
        // Return true to indicate that the answer has been found.
        return true;
    }
    // Step 3: Visit the right subtree.
    // Continue searching only if the Kth smallest element
    // has not yet been found.
    if(findKthSmallestHelper(root->right, remainingK, kthSmallestValue)){
        return true;
    }
    // The Kth smallest element has not been found yet.
    return false;
}

// Returns the Kth smallest element in the BST.
int kthSmallest01(Tree_Node* root, int k) {
    // Stores the final Kth smallest element.
    int kthSmallestValue;
    // Start inorder traversal and pass K by reference
    // so its value can be updated across recursive calls.
    findKthSmallestHelper(root, k, kthSmallestValue);
    // Return the Kth smallest element.
    return kthSmallestValue;
}

//int main(){
//    Tree_Node* root = new Tree_Node(5);
//    root->left = new Tree_Node(3);
//    root->left->left = new Tree_Node(2);
//    root->left->right = new Tree_Node(4);
//    root->left->left->left = new Tree_Node(1);
//    root->right = new Tree_Node(6);
//    cout << kthSmallest01(root, 2) << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// Kth Largest in BST - GFG
// Performs reverse inorder traversal of the BST and stores node values
// in a vector. Reverse inorder traversal (Right -> Root -> Left)
// produces values in descending sorted order.
void storeReverseInorderValues(Tree_Node* root, vector<int>& reverseInorderValues) {
    // Base case: If the current node is NULL, there is nothing to process.
    if(root == nullptr){
        return;
    }
    // Step 1: Visit the right subtree first.
    // In a BST, the right subtree contains greater values.
    storeReverseInorderValues(root->right, reverseInorderValues);
    // Step 2: Store the current node's value.
    // This ensures values are stored in descending order.
    reverseInorderValues.push_back(root->val);
    // Step 3: Visit the left subtree.
    // The left subtree contains smaller values.
    storeReverseInorderValues(root->left, reverseInorderValues);
}

// Returns the Kth largest element in the BST.
int kthLargest(Tree_Node* root, int k) {
    // Stores all BST node values in descending sorted order.
    vector<int> reverseInorderValues;
    // Generate the descending sorted list using reverse inorder traversal.
    storeReverseInorderValues(root, reverseInorderValues);
    // Since vector indexing starts from 0,
    // the Kth largest element is available at index (k - 1).
    return reverseInorderValues[k - 1];
}

//----------------------------------------------//
// Kth Largest in BST - GFG
// Approach: Reverse Inorder Traversal with Early Termination
// Performs reverse inorder traversal (Right -> Root -> Left)
// and finds the Kth largest element.
//
// Returns true if the Kth largest element is found,
// otherwise returns false.
bool findKthLargestHelper(Tree_Node* root, int& remainingK, int& kthLargestValue) {
    // Base case: If the current node is NULL,
    // there is no node to process.
    if(root == nullptr){
        return false;
    }
    // Step 1: Visit the right subtree first.
    // In a BST, the right subtree contains greater values.
    // If the Kth largest element is found in the right subtree,
    // immediately stop further traversal.
    if(findKthLargestHelper(root->right, remainingK, kthLargestValue)){
        return true;
    }
    // Step 2: Process the current node.
    // Decrease K because we have visited one node
    // in descending sorted order.
    remainingK -= 1;
    // If K becomes 0, the current node is the Kth largest element.
    if(remainingK == 0){
        // Store the answer.
        kthLargestValue = root->val;
        // Return true to indicate that the answer has been found.
        return true;
    }
    // Step 3: Visit the left subtree.
    // Continue searching only if the Kth largest element
    // has not yet been found.
    if(findKthLargestHelper(root->left, remainingK, kthLargestValue)){
        return true;
    }
    // The Kth largest element has not been found yet.
    return false;
}

// Returns the Kth largest element in the BST.
int kthLargest01(Tree_Node* root, int k) {
    // Stores the final Kth largest element.
    int kthLargestValue;
    // Start reverse inorder traversal.
    // K is passed by reference so its value is updated
    // across all recursive calls.
    findKthLargestHelper(root, k, kthLargestValue);
    // Return the Kth largest element.
    return kthLargestValue;
}

//int main(){
//    Tree_Node* root = new Tree_Node(10);
//    root->left = new Tree_Node(2);
//    root->left->left = new Tree_Node(1);
//    root->left->right = new Tree_Node(5);
//    root->left->right->left = new Tree_Node(3);
//    root->left->right->right = new Tree_Node(6);
//    root->left->right->left->right = new Tree_Node(4);
//    root->right = new Tree_Node(11);
//    cout << kthLargest01(root, 7) << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
// 98. Validate Binary Search Tree
// Approach: Inorder Traversal + Sorted Order Validation
// Performs inorder traversal of the binary tree and stores
// all node values in a vector.
//
// Inorder traversal of a valid BST produces values
// in strictly increasing order.
void storeInorderValuesHelper(Tree_Node* root, vector<int>& inorderValues) {
    // Base case: If the current node is NULL,
    // there is nothing to process.
    if(root == nullptr){
        return;
    }
    // Step 1: Visit the left subtree first.
    storeInorderValuesHelper(root->left, inorderValues);
    // Step 2: Store the current node's value.
    // Inorder traversal visits nodes in Left -> Root -> Right order.
    inorderValues.push_back(root->val);
    // Step 3: Visit the right subtree.
    storeInorderValuesHelper(root->right, inorderValues);
}

// Checks whether the given binary tree is a valid BST.
bool isValidBST(Tree_Node* root) {
    // Stores all node values in inorder traversal order.
    vector<int> inorderValues;
    // Generate the inorder traversal of the binary tree.
    storeInorderValuesHelper(root, inorderValues);
    // A valid BST must have strictly increasing values
    // in its inorder traversal.
    //
    // Start from index 1 and compare each element
    // with its previous element.
    for(int i = 1; i < inorderValues.size(); i++){
        // If the previous value is greater than or equal
        // to the current value, the sequence is not strictly
        // increasing, which means the tree is not a valid BST.
        if(inorderValues[i - 1] >= inorderValues[i]){
            return false;
        }
    }
    // If all consecutive elements are in strictly increasing
    // order, the binary tree is a valid BST.
    return true;
}

//----------------------------------------------//
// 98. Validate Binary Search Tree
// Approach: Inorder Traversal + Previous Node Tracking
// Performs inorder traversal and checks whether node values
// are in strictly increasing order.
//
// Returns true if the tree satisfies BST properties,
// otherwise returns false.

// DRY - RUN
//    5
//     \
//      10
//     /
//    8
//     \
//      9
//       \
//        12
bool validateBSTHelper(Tree_Node* root, Tree_Node*& previousInorderNode) {
    // Base case: An empty subtree is considered a valid BST.
    if(root == nullptr){
        return true;
    }
    // Step 1: Validate the left subtree first.
    // Inorder traversal follows Left -> Root -> Right.
    // If the left subtree is invalid, the entire tree is invalid.
    if(!validateBSTHelper(root->left, previousInorderNode)){
        return false;
    }
    // Step 2: Validate the current node against the previously
    // visited node in inorder traversal.
    //
    // In a valid BST, inorder traversal must produce values
    // in strictly increasing order.
    //
    // If the previous node's value is greater than or equal
    // to the current node's value, the BST is invalid.
    if(previousInorderNode != nullptr && previousInorderNode->val >= root->val){
        return false;
    }
    // Update the previous inorder node to the current nod e.
    // This node will be compared with the next visited node.
    previousInorderNode = root;
    // Step 3: Validate the right subtree.
    // If the right subtree is invalid, the entire tree is invalid.
    if(!validateBSTHelper(root->right, previousInorderNode)){
        return false;
    }
    // Both left and right subtrees are valid,
    // and the current node maintains the required ordering.
    return true;
}

// Checks whether the given binary tree is a valid BST.
bool isValidBST01(Tree_Node* root) {
    // Initially, no node has been visited during inorder traversal.
    Tree_Node* previousInorderNode = nullptr;
    // Start validation using inorder traversal.
    return validateBSTHelper(root, previousInorderNode);
}

//int main(){
//    Tree_Node* root = new Tree_Node(5);
//    root->right = new Tree_Node(10);
//    root->right->left = new Tree_Node(8);
//    root->right->left->right = new Tree_Node(9);
//    root->right->left->right->right = new Tree_Node(12);
//    cout << isValidBST01(root) << endl;
//    return 0;
//}

//----------------------------------------------//
// DRY-RUN
/*
                  13
                /    \
              10      15
             /  \    /  \
            7   12  14   17
             \             /
              9           16
             /
            8
*/
// Helper function to validate whether a binary tree follows BST properties.
// minAllowedNode represents the lower boundary (exclusive).
// maxAllowedNode represents the upper boundary (exclusive).
bool isValidBSTHelper(Tree_Node* root, Tree_Node* minAllowedNode, Tree_Node* maxAllowedNode) {
    // An empty tree is always a valid Binary Search Tree.
    if (root == nullptr) {
        return true;
    }
    // Check whether the current node violates the allowed value range.
    //
    // If minAllowedNode exists, the current node's value
    // must be strictly greater than minAllowedNode->val.
    //
    // If maxAllowedNode exists, the current node's value
    // must be strictly smaller than maxAllowedNode->val.
    //
    // If either condition is violated, the tree is not a valid BST.
    if ((minAllowedNode != nullptr && root->val <= minAllowedNode->val) ||
        (maxAllowedNode != nullptr && root->val >= maxAllowedNode->val)) {
        return false;
    }
    // Validate the left subtree.
    //
    // Every node in the left subtree must be:
    // 1. Greater than the existing lower boundary.
    // 2. Smaller than the current root node.
    //
    // Therefore, we keep minAllowedNode unchanged
    // and update maxAllowedNode to the current root.
    if (!isValidBSTHelper(root->left, minAllowedNode, root)) {
        return false;
    }
    // Validate the right subtree.
    //
    // Every node in the right subtree must be:
    // 1. Greater than the current root node.
    // 2. Smaller than the existing upper boundary.
    //
    // Therefore, we update minAllowedNode to the current root
    // and keep maxAllowedNode unchanged.
    if (!isValidBSTHelper(root->right, root, maxAllowedNode)) {
        return false;
    }
    // If the current node and both its subtrees satisfy
    // their respective value ranges, the tree is a valid BST.
    return true;
}

// Main function to check whether the given binary tree is a valid BST.
bool isValidBSTByMaintainRange(Tree_Node* root) {
    // Initially, there are no lower or upper boundaries.
    // The root node can have any integer value.
    return isValidBSTHelper(root, nullptr, nullptr);
}

//int main(){
//    Tree_Node* root = new Tree_Node(13);
//    root->left = new Tree_Node(10);
//    root->left->right = new Tree_Node(12);
//    root->left->left = new Tree_Node(7);
//    root->left->left->right = new Tree_Node(9);
//    root->left->left->right->left = new Tree_Node(8);
//    root->right = new Tree_Node(15);
//    root->right->left = new Tree_Node(14);
//    root->right->right = new Tree_Node(17);
//    root->right->right->left = new Tree_Node(16);
//    cout << isValidBSTByMaintainRange(root) << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
