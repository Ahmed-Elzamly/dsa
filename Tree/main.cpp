#include <iostream>
#include<queue>
#include<algorithm>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;
    Node(int d) : data(d), left(NULL), right(NULL) {}
};

class BST {


public:
    Node* root;
    BST() : root(NULL) {}

    void add(int data) {
        if (!root)  {
                root = new Node(data);
                return;
        }
        Node* cur = root;
        while (true) {
            if (data <= cur->data) {
                if (cur->left == NULL)  {
                        cur->left = new Node(data);
                        return;
                }
                cur = cur->left;
            } else {
                if (cur->right == NULL)  {
                        cur->right = new Node(data);
                        return;
                }
                cur = cur->right;
            }
        }
    }

    Node* getNode(int data)  {
        Node* cur = root;
        while (cur != NULL)
            {
                if(cur->data == data) return cur;
                else if(cur-> data > data) cur = cur->left;
                else cur = cur->right;
            }
        return cur;
    }

    Node* getParent(int data)  {
        Node* parent = NULL;
        Node* cur = root;
        while (cur != NULL) {
            if(cur->data == data) return parent;
            parent = cur;
            if(cur-> data > data) cur = cur->left;
            else cur = cur->right;
        }
        return cur != NULL ? parent : NULL;
    }

    Node* getMax(Node* node)  {
        if (node == NULL) return NULL;
        while (node->right != NULL) node = node->right;
        return node;
    }

    bool remove(int data) {
        Node* node = getNode(data);
        if (node == NULL) return false;
        Node* parent = getParent(data);

        if (node->left && node->right) {
            Node* pred = getMax(node->left);
            parent = getParent(pred->data);
            node->data = pred->data;
            node = pred;
        }

        Node* child = node->left != NULL ? node->left : node->right;

        if (parent == NULL) root = child;
        else if (parent->left == node) parent->left = child;
        else  parent->right = child;
        delete node;
        return true;
    }
    // First Approach
    int maxDepthDFS(Node* root){
        if(root == NULL) return 0;
        return 1 + max(maxDepthDFS(root->right) , maxDepthDFS(root->left));
    }
    // Second Approach
    int maxDepthBFS() {
        if (root == NULL) return 0;
        queue<Node*> q;
        q.push(root);
        int depth = 0;
        while (!q.empty()) {
            int levelSize = q.size();
            depth++;
            while (levelSize--) {
                Node* cur = q.front();
                q.pop();
                if (cur->left)  q.push(cur->left);
                if (cur->right) q.push(cur->right);
            }
        }
        return depth;
    }
};

int main() {
    BST t;
    t.add(50);
    t.add(30);
    t.add(70);
    t.add(20);
    t.add(40);
    t.add(60);
    t.add(80);
    t.add(35);
    cout << t.maxDepthDFS(t.root) << endl;
    cout << t.maxDepthBFS() << endl;
    return 0;
}
