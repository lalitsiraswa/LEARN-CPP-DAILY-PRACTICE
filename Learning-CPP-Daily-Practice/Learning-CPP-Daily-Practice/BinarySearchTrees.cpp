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
// 701. Insert into a Binary Search Tree
TreeNode* insertIntoBST(TreeNode* root, int valueToInsert) {
    // Base case: If we reach a NULL position,
    // create a new node with the given value.
    // This is the correct position to insert the new node.
    if(root == nullptr) {
        return new TreeNode(valueToInsert);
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
//    TreeNode* root = new TreeNode(4);
//    root->left = new TreeNode(2);
//    root->left->left = new TreeNode(1);
//    root->left->right = new TreeNode(3);
//    root->right = new TreeNode(7);
//    root = insertIntoBST(root, 5);
//    root = insertIntoBST(root, 6);
//    root = insertIntoBST(root, 10);
//    cout << root->val << endl;
//    return 0;
//}

//----------------------------------------------//----------------------------------------------//
