// TreeExplorer.cpp
// Implements traversals, measurements, and cleanup for a linked binary tree.

#include "TreeExplorer.h"

#include <algorithm>
#include <queue>

namespace {  // helpers visible only inside this file

// Each helper appends one value per visit to a single output vector
// passed by reference, so no subtree vectors are copied or concatenated.

void preorderHelper(const TreeNode* node, std::vector<int>& out) {
    if (node == nullptr) {
        return;
    }
    out.push_back(node->value);        // node
    preorderHelper(node->left, out);   // left
    preorderHelper(node->right, out);  // right
}

void inorderHelper(const TreeNode* node, std::vector<int>& out) {
    if (node == nullptr) {
        return;
    }
    inorderHelper(node->left, out);    // left
    out.push_back(node->value);        // node
    inorderHelper(node->right, out);   // right
}

void postorderHelper(const TreeNode* node, std::vector<int>& out) {
    if (node == nullptr) {
        return;
    }
    postorderHelper(node->left, out);   // left
    postorderHelper(node->right, out);  // right
    out.push_back(node->value);         // node
}

}  // namespace

std::vector<int> preorder(const TreeNode* root) {
    std::vector<int> result;
    preorderHelper(root, result);
    return result;
}

std::vector<int> inorder(const TreeNode* root) {
    std::vector<int> result;
    inorderHelper(root, result);
    return result;
}

std::vector<int> postorder(const TreeNode* root) {
    std::vector<int> result;
    postorderHelper(root, result);
    return result;
}

std::vector<int> levelOrder(const TreeNode* root) {
    std::vector<int> result;
    if (root == nullptr) {
        return result;
    }

    std::queue<const TreeNode*> pending;  // FIFO: first in, first out
    pending.push(root);

    while (!pending.empty()) {
        const TreeNode* current = pending.front();
        pending.pop();
        result.push_back(current->value);

        // Children are added left then right, so they leave the queue
        // in that order after every node on the current level.
        if (current->left != nullptr) {
            pending.push(current->left);
        }
        if (current->right != nullptr) {
            pending.push(current->right);
        }
    }
    return result;
}

std::size_t countNodes(const TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + countNodes(root->left) + countNodes(root->right);
}

std::size_t countLeaves(const TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }
    if (root->left == nullptr && root->right == nullptr) {
        return 1;  // both children null: this is a leaf
    }
    return countLeaves(root->left) + countLeaves(root->right);
}

int treeHeight(const TreeNode* root) {
    if (root == nullptr) {
        return 0;  // empty tree has 0 levels
    }
    return 1 + std::max(treeHeight(root->left), treeHeight(root->right));
}

long long sumValues(const TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }
    return static_cast<long long>(root->value) + sumValues(root->left) +
           sumValues(root->right);
}

void destroyTree(TreeNode*& root) {
    if (root == nullptr) {
        return;  // already empty, so calling again is safe
    }
    // Postorder: delete both subtrees before the parent, because the
    // parent's child pointers must still be readable.
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
    root = nullptr;  // clears the caller's pointer
}