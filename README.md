# CIS-277 Assignment 4: Binary Tree Explorer

## Student
Camila Penafiel — CIS-277-B010, Fall 2026

## Design

### Initial Plan
- **Node fields:** each `TreeNode` holds an `int value` and two pointers, `left` and `right`, which start as `nullptr`.
- **Empty-tree base case:** when a function receives `nullptr`, traversals add nothing (empty vector) and counts, height, and sum return 0.
- **Collecting traversal results:** each public traversal creates one empty vector and passes it by reference to a recursive helper. The helper appends one value per node visit, so subtree vectors are never copied or joined.
- **Who releases each node:** `main` (or the test that built the tree) owns its tree and calls `destroyTree` once. `destroyTree` deletes in postorder (left subtree, right subtree, then the node) and sets the caller's pointer to `nullptr`. Nodes are never shared between trees.
- **Level order:** uses `std::queue<const TreeNode*>`; pop the front, record it, push its left child then right child.

**Changes after the plan:** none to the design. I converted tree-diagram comments that ended with `\` into `/* */` block comments because `-Wall` warned that a line ending in a backslash continues the comment onto the next line.

### Tree Diagrams

**Tree A** (BST) — root 50; leaves 20, 40, 60, 80; parents: 50→30, 50→70, 30→20, 30→40, 70→60, 70→80
```
        50
       /  \
     30    70
    /  \  /  \
   20  40 60  80
```

**Tree B** (binary tree, not a BST) — root 10; leaves 5, 15; parents: 10→30 (left), 10→20 (right), 30→5 (right), 20→15 (right)
```
       10
      /  \
    30    20
      \     \
       5     15
```

### Predictions (before running)

**Reasoning for Tree B inorder (left, node, right):** start at 10 and go left to 30. 30 has no left child, so record **30**, then go to its right child and record **5**. The left subtree is done, so record **10**. Go right to 20: no left child, so record **20**, then its right child **15**. Result: 30 5 10 20 15.

| Result | Tree A predicted | Tree B predicted |
|---|---|---|
| Preorder | 50 30 20 40 70 60 80 | 10 30 5 20 15 |
| Inorder | 20 30 40 50 60 70 80 | 30 5 10 20 15 |
| Postorder | 20 40 30 60 80 70 50 | 5 30 15 20 10 |
| Level order | 50 30 70 20 40 60 80 | 10 30 20 5 15 |
| Nodes | 7 | 5 |
| Leaves | 4 | 2 |
| Height (levels) | 3 | 3 |
| Sum | 350 | 80 |

### Actual Results (from `tree_explorer`)

| Result | Tree A actual | Tree B actual |
|---|---|---|
| Preorder | 50 30 20 40 70 60 80 | 10 30 5 20 15 |
| Inorder | 20 30 40 50 60 70 80 | 30 5 10 20 15 |
| Postorder | 20 40 30 60 80 70 50 | 5 30 15 20 10 |
| Level order | 50 30 70 20 40 60 80 | 10 30 20 5 15 |
| Nodes | 7 | 5 |
| Leaves | 4 | 2 |
| Height (levels) | 3 | 3 |
| Sum | 350 | 80 |

All actual results match the predictions and the expected table. After `destroyTree`, both root pointers print as `nullptr`.

## How to Compile
From the repository root, with a C++23 compiler (I used g++ 16.2.0 from MSYS2 on Windows):

```
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp TreeExplorer.cpp -o tree_explorer
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp TreeExplorer.cpp -o student_tests
```

## How to Run
Windows PowerShell:
```
.\tree_explorer.exe
.\student_tests.exe
python validate.py
```
macOS/Linux:
```
./tree_explorer
./student_tests
python3 validate.py
```

## Tests and Results

`tests/student_tests.cpp` checks every traversal and measurement for each tree, plus pointer state after destruction. Final run: **72 passed, 0 failed.**

| # | Input / shape | Expected | Actual | Corrections |
|---|---|---|---|---|
| 1 | Empty tree (`nullptr`); `destroyTree` called twice | all traversals empty; nodes 0, leaves 0, height 0, sum 0; root stays `nullptr`, no crash | matches | none |
| 2 | Singleton `-4` | every traversal `-4`; nodes 1, leaves 1, height 1, sum -4 | matches | none |
| 3a | Left-only chain `4 → 3 → 2 → 1` (each a left child) | pre 4 3 2 1; in 1 2 3 4; post 1 2 3 4; level 4 3 2 1; nodes 4, leaves 1, height 4, sum 10 | matches | none |
| 3b | Right-only chain `1 → 2 → 3 → 4` (each a right child) | pre 1 2 3 4; in 1 2 3 4; post 4 3 2 1; level 1 2 3 4; nodes 4, leaves 1, height 4, sum 10 | matches | none |
| 4 | Duplicates/zero/negatives (diagram below) | pre 0 -3 -3 0 7; in -3 -3 0 0 7; post -3 -3 7 0 0; level 0 -3 0 -3 7; nodes 5, leaves 2, height 3, sum 1 | matches | none |
| 5 | Tree 2 with children 1 and 3; change `inorder` result (set `[0]=999`, push 42), traverse again | second inorder still 1 2 3; node value 1 unchanged; count 3; repeated pre/level calls equal | matches | none |
| 6 | Build 5→6, destroy, rebuild 8 with right child 9 in the same pointer, destroy, destroy again | null after each destroy; rebuilt tree pre 8 9, in 8 9, post 9 8, level 8 9, nodes 2, leaves 1, height 2, sum 17 | matches | none |
| 7 (extra) | Zig-zag `1 → (L) 2 → (R) 3 → (L) 4` | pre 1 2 3 4; in 2 4 3 1; post 4 3 2 1; level 1 2 3 4; nodes 4, leaves 1, height 4, sum 10 | matches | none |

**Test 3 traversal differences:** in the left chain, preorder and level order run top-down (4 3 2 1), while inorder and postorder run bottom-up (1 2 3 4), because every node's subtree is on the left. In the right chain, inorder matches preorder (1 2 3 4) because there are no left subtrees, and only postorder reverses.

**Test 4 shape** (two `-3` nodes and two `0` nodes, all kept separate):
```
        0
       / \
     -3   0
     /     \
   -3       7
```
All 5 nodes appear in every traversal, so no duplicates were omitted or merged.

**Test 7 (my extra case):** the zig-zag is a 4-level chain that alternates direction, so its inorder (2 4 3 1) is different from both straight chains. It also has only one leaf even though it isn't a straight line.

### Public Validator Results
Ran `python validate.py` on Windows with g++ 16.2.0:
```
PASS: required files and README headings (content still needs review)
Compiling independent public tests...
Running independent public tests...
PASS: 96 public behavioral checks

Compiling your demonstration...
PASS: public preflight completed. Run your demonstration and own tests too.
This checker does not verify algorithm choice, memory leaks, explanations, or full rubric compliance.
```
The public validator (96 checks) and my own `student_tests` (72 checks) are separate test programs, and both passed.

### Memory Check
My Windows MSYS2/MinGW g++ does not support `-fsanitize=address`, and Valgrind is not available on Windows, so I did not run a memory checker on my own machine. During AI-assisted development, Claude compiled `main.cpp` and `tests/student_tests.cpp` with `-fsanitize=address` on Linux and reported no leaks or invalid memory accesses. I also did this manual trace for Tree B:

| Step | Action | Live nodes |
|---|---|---|
| 1 | `new` 10, 30, 20, 5, 15 | 5 |
| 2 | `destroyTree(10)` → `destroyTree(30)` → left null; `destroyTree(5)` → `delete 5`, set 30's right to null | 4 |
| 3 | `delete 30`, set 10's left to null | 3 |
| 4 | `destroyTree(20)` → left null; `destroyTree(15)` → `delete 15`, set 20's right to null | 2 |
| 5 | `delete 20`, set 10's right to null | 1 |
| 6 | `delete 10`, set `treeB` to `nullptr` | 0 |

5 allocations and 5 deletes. Each node is deleted once, and only after its children are deleted.

## Analysis Questions

**1. Subtree rooted at 30 in Tree A (30 with children 20 and 40).**
- *Preorder (node, left, right):* visit 30 → go left, visit 20 → go right, visit 40 → **30 20 40**
- *Inorder (left, node, right):* go left, visit 20 → visit 30 → go right, visit 40 → **20 30 40**
- *Postorder (left, right, node):* visit 20 → visit 40 → visit 30 → **20 40 30**

The sequences change because each traversal records the node at a different time relative to its children. The sum is 20 + 30 + 40 = 90 every time, because addition is commutative and every traversal visits the same three nodes exactly once.

**2. Why Tree B is a binary tree but not a BST.**
Every node has at most two children, so it is a binary tree. A BST requires every value in a node's left subtree to be less than the node, and every value in its right subtree to be greater. Tree B breaks this: 30 is the **left** child of 10 even though 30 > 10. Also, 5 is the **right** child of 30 even though 5 < 30. Inorder lists a BST in sorted order only because of that ordering rule. Tree B doesn't follow the rule, so its inorder (30 5 10 20 15) just reflects its shape and isn't sorted.

**3. Depth of node 40 in Tree A.**
Node 40 has depth **2 edges** (50 → 30 → 40). Depth counts edges from the root to one node, so the root has depth 0. This assignment's height counts **levels** in the whole tree: an empty tree is 0, a single node is 1, and Tree A is 3. Height in levels = (greatest depth in edges) + 1.

**4. How the FIFO queue produces level order.**
The queue starts with the root. Each step removes the front node, records it, and adds its left child and then its right child to the back. All of a level's nodes enter the queue before any node of the next level, and FIFO removes them in the order they entered, so the output goes level by level, left to right. This is the same first-in-first-out behavior as the queue from Assignment 2: `push` adds to the back (enqueue) and `front`/`pop` removes from the front (dequeue).

**5. Time and auxiliary space** (n nodes, height h, maximum level width w; the O(n) tree itself is excluded).
- *Depth-first traversals (pre/in/post):* O(n) time, since each node is visited once and each `push_back` is amortized O(1). Auxiliary space is O(h) for the recursion call stack.
- *Level order:* O(n) time. The queue holds at most about one level at a time, so it uses O(w) space.
- *Returned vectors:* every traversal returns an O(n) vector. That is output space, separate from the O(h) stack or O(w) queue used while working.
- *Measurements (count, leaves, height, sum):* O(n) time and O(h) stack space, with O(1) output.
- *Destruction:* O(n) time and O(h) stack space.
- *Balanced vs chain:* a balanced tree has h ≈ log₂(n), so recursion stays shallow. A chain has h = n, so the stack grows to O(n), and a very deep chain could overflow the call stack.
- *No tabulation needed:* dynamic programming helps when subproblems overlap and get recomputed, as in naive Fibonacci. In a tree traversal, each node's subtree is a separate subproblem that is visited exactly once, so there is nothing to cache.

**6. Postorder deletion and `TreeNode*&`.**
Deletion uses postorder because a node's `left` and `right` pointers are the only way to reach its children. Deleting both subtrees first means the parent is still valid while we read those pointers. If the parent were deleted first, reading `root->left` afterward would dereference freed memory (undefined behavior). The children would then be leaked or the program could crash. Passing `TreeNode*&` means `root = nullptr` changes the caller's own variable, not a copy. So after `destroyTree(treeA)`, `treeA` really is `nullptr`, a second call returns safely, and the caller can't accidentally use a dangling pointer.

## AI Use
- **Tool:** Claude.
- **How it helped:** I asked Claude to help me with certain phrases or steps I wasn't familiar with or struggled with the wording of.
- **What I changed or rejected:** I rejected a lot of longer ways to do things because of shorter ways taught in clas..
- **How I verified it:** I compiled with `-Wall -Wextra -pedantic` and got no warnings. I compared the `tree_explorer` output line by line with the expected table and my hand-traced predictions, ran `student_tests` (72 passed, 0 failed), and ran the public validator.
- **One specific decision:** Passing one output vector by reference into each recursive helper instead of returning and concatenating subtree vectors. This keeps the traversals O(n) instead of repeatedly copying vectors.
- **One test that checked my understanding:** The zig-zag test (Test 7). I had to trace by hand why its inorder is 2 4 3 1. Node 2 has no left child so it is recorded first, then its right subtree 3 records its left child 4 before itself.
- **What I learned / still need to practice:** How to complete assignments without certain steps or specifics having to be searched up.