// File name: bst2.cpp
// name: Tong Yi
// email: ty680@hunter.cuny.edu
#include <iostream>
#include <vector>
#include <utility> // std::swap

struct Node {
  int data;
  Node* left;
  Node* right;
};

Node* build_bst(const std::vector<int>& v);
void insert(Node*& root, int target);
void remove_key(Node*& root, int target);
void inorder(Node* root);
void release(Node*& root);

int main() {
  // std::vector<int> v = {1, 2, 3, 4, 5, 3, 5};
  std::vector<int> v = {3, 1, 2, 4, 5, 0, 6};
  Node* root = build_bst(v);
  inorder(root);
  std::cout << '\n';

  remove_key(root, 1);
  inorder(root);
  std::cout << '\n';

  release(root);
  return 0;
}

// Need to use Node*, or cannot represent a nullptr.
Node* build_bst(const std::vector<int>& v) {
  Node* root = nullptr;
  for (const auto& elm : v ) {
    insert(root, elm); 
  }

  return root;
}

void insert(Node*& root, int target) {
  if (root == nullptr) {
    root = new Node{target, nullptr, nullptr}; 
    // In C++17, use braces for aggregate initialization
    // because Node has no three-argument constructor.

    return;
  }

  Node* parent = nullptr;
  Node* curr = root;
  // bool goLeft = true; // implementation B-1
  while (curr != nullptr) {
    if (target == curr->data) {
      return; // no need to insert redundant-key element
    }

    parent = curr;
    if (target > curr->data) {
      curr = curr->right;
      // goLeft = false; // implementation B-2
    }
    else {
      curr = curr->left;
      // goLeft = true; // implementation B-3
    }
  }

  // if (goLeft) { // implementation B-4
  if (target < parent->data) {
    parent->left = new Node{target, nullptr, nullptr};
  }
  else {
    parent->right = new Node{target, nullptr, nullptr};
  }
}

void remove_key(Node*& root, int target) {
  // First, find out the target is available in the tree or not
  Node* parent = nullptr;
  Node* curr = root;
  while (curr != nullptr && curr->data != target) {
    parent = curr;
    if (curr->data < target) {
      curr = curr->right;
    }
    else {
      curr = curr->left;
    }
  }
 
  if (curr == nullptr) { // target is not found
    return;    
  }

  // Next, find out the node with the target
  // (1) is a leaf (no child)
  // (2) has only one child
  // (3) has two children
  // curr->data == target
  Node* toDelete = nullptr;
  if (curr->left == nullptr && curr->right == nullptr) {
    toDelete = curr;
    // Special case: root is the only node and is to be deleted.
    if (parent == nullptr) {
      root = nullptr;
      delete curr;
      curr = nullptr;
      return;
    }

    if (parent->left == curr) { // curr is the left child of parent
      parent->left = nullptr;
    }
    else { // curr is the right child of parent
      parent->right = nullptr;
    }
  }
  else if (curr->left == nullptr) { // curr->right != nullptr
    toDelete = curr;
    if (parent != nullptr) {
      if (parent->left == curr) {
        parent->left = curr->right;
      }
      else {
        parent->right = curr->right;
      }
    }
    if (curr == root) {
      root = curr->right;
    }
  }
  else if (curr->right == nullptr) { // curr->left != nullptr
    toDelete = curr;
    if (parent != nullptr) {
      if (parent->left == curr) {
        parent->left = curr->left;
      }
      else {
        parent->right = curr->left;
      }
    }
    if (curr == root) {
      root = curr->left;
    }
  }
  else { // curr->left != nullptr && curr->right != nullptr
    parent = curr;
    Node* succ = curr->right;
    while (succ->left != nullptr) {
      parent = succ;
      succ = succ->left;
    }
    // succ->left == nullptr

    toDelete = succ;
    std::swap(curr->data, succ->data);

    if (parent == curr) { // immediate right child
      parent->right = succ->right;
    }
    else { // deep successor
      parent->left = succ->right;
    }
  }

  delete toDelete;
  toDelete = nullptr;
}

void inorder(Node* root) {
  if (root == nullptr) {
    return;
  }

  inorder(root->left);
  std::cout << root->data << ' ';
  inorder(root->right);
}

void release(Node*& root) {
  if (root == nullptr) {
    return;
  }

  release(root->left);
  release(root->right);
  delete root;
  root = nullptr;
}
