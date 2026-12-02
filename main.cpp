// main.cpp
// Builds Tree A and Tree B with explicit pointer links, prints their
// traversals and measurements, then destroys both trees.

#include "TreeExplorer.h"

#include <iostream>
#include <string>
#include <vector>

/*
 Tree A: the lesson's binary search tree
         50
        /  \
      30    70
     /  \  /  \
    20  40 60  80
*/
TreeNode* buildTreeA() {
    TreeNode* root = new TreeNode{50};
    root->left = new TreeNode{30};
    root->right = new TreeNode{70};
    root->left->left = new TreeNode{20};
    root->left->right = new TreeNode{40};
    root->right->left = new TreeNode{60};
    root->right->right = new TreeNode{80};
    return root;
}

/*
 Tree B: a binary tree without BST ordering
        10
       /  \
     30    20
       \     \
        5     15
*/
TreeNode* buildTreeB() {
    TreeNode* root = new TreeNode{10};
    root->left = new TreeNode{30};
    root->right = new TreeNode{20};
    root->left->right = new TreeNode{5};
    root->right->right = new TreeNode{15};
    return root;
}

void printSequence(const std::string& label, const std::vector<int>& values) {
    std::cout << "  " << label << ": ";
    for (int value : values) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}

void printReport(const std::string& name, const TreeNode* root) {
    std::cout << name << '\n';
    printSequence("Preorder   ", preorder(root));
    printSequence("Inorder    ", inorder(root));
    printSequence("Postorder  ", postorder(root));
    printSequence("Level order", levelOrder(root));
    std::cout << "  Nodes      : " << countNodes(root) << '\n';
    std::cout << "  Leaves     : " << countLeaves(root) << '\n';
    std::cout << "  Height     : " << treeHeight(root) << '\n';
    std::cout << "  Sum        : " << sumValues(root) << "\n\n";
}

int main() {
    TreeNode* treeA = buildTreeA();
    TreeNode* treeB = buildTreeB();

    printReport("Tree A (binary search tree)", treeA);
    printReport("Tree B (binary tree, not a BST)", treeB);

    destroyTree(treeA);
    destroyTree(treeB);

    std::cout << "After destroyTree:\n";
    std::cout << "  Tree A root is " << (treeA == nullptr ? "nullptr" : "NOT nullptr") << '\n';
    std::cout << "  Tree B root is " << (treeB == nullptr ? "nullptr" : "NOT nullptr") << '\n';
    return 0;
}