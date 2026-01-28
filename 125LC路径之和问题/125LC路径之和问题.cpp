//题目:给定一颗二叉树和一个目标值，判断在该二叉树中是否存在一条从根节点到叶子节点的路径，使得路径上节点值的和等于目标值。
//
//示例:
// 输入:root=[5,4,8,11,null,13,4,7,2,null,null,null,1]  targetSum=22
// 输出:true
// 
//针对上述问题一般采用深度优先或者广度优先
//
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <queue>
using namespace std;

//二叉树节点结构体
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() :val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) :val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* left, TreeNode* right) :val(x), left(left), right(right) {}
};

class Solution {
public:
    bool hasPathSum(TreeNode* root, int targetSum) {
        if (!root) return false;
        if (!root->left && !root->right)
            return targetSum == root->val;
        return (hasPathSum(root->left, targetSum - root->val) || hasPathSum(root->right, targetSum - root->val));
    }
};

// 根据层序遍历数组构建二叉树（-1 表示空节点）
TreeNode* buildTree(const vector<int>& nodes) {
    if (nodes.empty() || nodes[0] == -1) return nullptr;
    queue<TreeNode*> q;
    TreeNode* root = new TreeNode(nodes[0]);
    q.push(root);
    int i = 1;
    while (!q.empty() && i < nodes.size()) {
        TreeNode* curr = q.front();
        q.pop();
        // 处理左孩子
        if (i < nodes.size() && nodes[i] != -1) {
            curr->left = new TreeNode(nodes[i]);
            q.push(curr->left);
        }
        i++;
        // 处理右孩子
        if (i < nodes.size() && nodes[i] != -1) {
            curr->right = new TreeNode(nodes[i]);
            q.push(curr->right);
        }
        i++;
    }
    return root;
}

// 打印二叉树（层序遍历）
void printTree(TreeNode* root) {
    if (!root) {
        cout << "Empty tree!" << endl;
        return;
    }
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        int levelSize = q.size();
        for (int i = 0; i < levelSize; i++) {
            TreeNode* curr = q.front();
            q.pop();
            if (curr) {
                cout << curr->val << " ";
                q.push(curr->left);
                q.push(curr->right);
            }
            else {
                cout << "null ";
            }
        }
        cout << endl;
    }
}

// 释放二叉树内存（防止内存泄漏）
void deleteTree(TreeNode* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    // 示例输入：层序遍历数组（-1 表示空节点）
    vector<int> nodes = { 5, 4, 8, 11, -1, 13, 4, 7, 2, -1, -1, -1, 1 };
    // 构建二叉树
    TreeNode* root = buildTree(nodes);
    // 打印二叉树
    cout << "层序遍历结果：" << endl;
    printTree(root);
    // 测试路径和
    Solution sol;
    int targetSum = 22;
    bool hasPath = sol.hasPathSum(root, targetSum);
    cout << "是否存在路径和" << targetSum << "？" << (hasPath ? " 是 " : " 否 ") << endl;
    // 释放内存
    deleteTree(root);
    return 0;
}

