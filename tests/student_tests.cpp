// tests/student_tests.cpp
// Independent tests for TreeExplorer. Has its own main.

#include "TreeExplorer.h"

#include <iostream>
#include <string>
#include <vector>

namespace {

int passed = 0;
int failed = 0;

void check(const std::string& name, bool condition) {
    if (condition) {
        ++passed;
        std::cout << "  PASS: " << name << '\n';
    } else {
        ++failed;
        std::cout << "  FAIL: " << name << '\n';
    }
}

using Seq = std::vector<int>;

// Checks all four traversals and all four measurements for one tree.
void checkTree(const std::string& name, const TreeNode* root, const Seq& pre,
               const Seq& in, const Seq& post, const Seq& level,
               std::size_t nodes, std::size_t leaves, int height, long long sum) {
    check(name + " preorder", preorder(root) == pre);
    check(name + " inorder", inorder(root) == in);
    check(name + " postorder", postorder(root) == post);
    check(name + " level order", levelOrder(root) == level);
    check(name + " node count", countNodes(root) == nodes);
    check(name + " leaf count", countLeaves(root) == leaves);
    check(name + " height", treeHeight(root) == height);
    check(name + " sum", sumValues(root) == sum);
}

// Test 1: empty tree and repeated destruction of a null root
void testEmptyTree() {
    std::cout << "Test 1: empty tree\n";
    TreeNode* root = nullptr;
    checkTree("empty", root, {}, {}, {}, {}, 0, 0, 0, 0);
    destroyTree(root);
    check("empty: first destroy leaves root null", root == nullptr);
    destroyTree(root);
    check("empty: second destroy is safe", root == nullptr);
}

// Test 2: singleton with value -4
void testSingleton() {
    std::cout << "Test 2: singleton -4\n";
    TreeNode* root = new TreeNode{-4};
    checkTree("singleton", root, {-4}, {-4}, {-4}, {-4}, 1, 1, 1, -4);
    destroyTree(root);
    check("singleton: root null after destroy", root == nullptr);
}

/*
 Test 3a: left-only chain  4 -> 3 -> 2 -> 1 (each is the left child)
        4
       /
      3
     /
    2
   /
  1
*/
void testLeftChain() {
    std::cout << "Test 3a: left-only chain\n";
    TreeNode* root = new TreeNode{4};
    root->left = new TreeNode{3};
    root->left->left = new TreeNode{2};
    root->left->left->left = new TreeNode{1};
    checkTree("left chain", root, {4, 3, 2, 1}, {1, 2, 3, 4}, {1, 2, 3, 4},
              {4, 3, 2, 1}, 4, 1, 4, 10);
    destroyTree(root);
    check("left chain: root null after destroy", root == nullptr);
}

/*
 Test 3b: right-only chain  1 -> 2 -> 3 -> 4 (each is the right child)
  1
   \
    2
     \
      3
       \
        4
*/
void testRightChain() {
    std::cout << "Test 3b: right-only chain\n";
    TreeNode* root = new TreeNode{1};
    root->right = new TreeNode{2};
    root->right->right = new TreeNode{3};
    root->right->right->right = new TreeNode{4};
    checkTree("right chain", root, {1, 2, 3, 4}, {1, 2, 3, 4}, {4, 3, 2, 1},
              {1, 2, 3, 4}, 4, 1, 4, 10);
    destroyTree(root);
    check("right chain: root null after destroy", root == nullptr);
}

/*
 Test 4: duplicate, zero, and negative values
        0
       / \
     -3   0
     /     \
   -3       7
*/
void testDuplicatesZeroNegatives() {
    std::cout << "Test 4: duplicates, zero, negatives\n";
    TreeNode* root = new TreeNode{0};
    root->left = new TreeNode{-3};
    root->right = new TreeNode{0};
    root->left->left = new TreeNode{-3};
    root->right->right = new TreeNode{7};
    checkTree("duplicates", root, {0, -3, -3, 0, 7}, {-3, -3, 0, 0, 7},
              {-3, -3, 7, 0, 0}, {0, -3, 0, -3, 7}, 5, 2, 3, 1);
    destroyTree(root);
    check("duplicates: root null after destroy", root == nullptr);
}

// Test 5: repeated calls, and changing a returned vector does not affect the tree
void testIndependentSnapshots() {
    std::cout << "Test 5: repeated traversals and changed result vector\n";
    TreeNode* root = new TreeNode{2};
    root->left = new TreeNode{1};
    root->right = new TreeNode{3};

    Seq first = inorder(root);
        first[0] = 999;          // change the returned copy
    first.push_back(42);
    Seq second = inorder(root);

    check("snapshot: second call unchanged", second == Seq({1, 2, 3}));
    check("snapshot: tree value unchanged", root->left->value == 1);
    check("snapshot: node count unchanged", countNodes(root) == 3);
    check("snapshot: preorder twice equal", preorder(root) == preorder(root));
    check("snapshot: level order twice equal", levelOrder(root) == levelOrder(root));

    destroyTree(root);
    check("snapshot: root null after destroy", root == nullptr);
}

// Test 6: destroy, rebuild a fresh tree in the same pointer, destroy again
void testDestroyAndRebuild() {
    std::cout << "Test 6: destroy then rebuild\n";
    TreeNode* root = new TreeNode{5};
    root->left = new TreeNode{6};
    destroyTree(root);
    check("rebuild: null after first destroy", root == nullptr);

    root = new TreeNode{8};
    root->right = new TreeNode{9};
    checkTree("rebuilt", root, {8, 9}, {8, 9}, {9, 8}, {8, 9}, 2, 1, 2, 17);
    destroyTree(root);
    check("rebuild: null after second destroy", root == nullptr);
    destroyTree(root);
    check("rebuild: third destroy is safe", root == nullptr);
}

/*
 Test 7 (my own): zig-zag shape that alternates left and right
      1
     /
    2
     \
      3
     /
    4
*/
void testZigZag() {
    std::cout << "Test 7: zig-zag (extra case)\n";
    TreeNode* root = new TreeNode{1};
    root->left = new TreeNode{2};
    root->left->right = new TreeNode{3};
    root->left->right->left = new TreeNode{4};
    checkTree("zig-zag", root, {1, 2, 3, 4}, {2, 4, 3, 1}, {4, 3, 2, 1},
              {1, 2, 3, 4}, 4, 1, 4, 10);
    destroyTree(root);
    check("zig-zag: root null after destroy", root == nullptr);
}

}  // namespace

int main() {
    testEmptyTree();
    testSingleton();
    testLeftChain();
    testRightChain();
    testDuplicatesZeroNegatives();
    testIndependentSnapshots();
    testDestroyAndRebuild();
    testZigZag();

    std::cout << "\nResults: " << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}