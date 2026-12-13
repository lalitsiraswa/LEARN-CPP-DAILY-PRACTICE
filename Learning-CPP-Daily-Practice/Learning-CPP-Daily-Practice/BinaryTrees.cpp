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
