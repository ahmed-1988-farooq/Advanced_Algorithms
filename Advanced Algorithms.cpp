#include <iostream>
#include <queue>
#include <vector>
#include <string>
using namespace std;

// Huffman Tree Node
struct Node {
    char ch;
    int freq;
    Node *left, *right;

    Node(char c, int f) {
        ch = c;
        freq = f;
        left = right = nullptr;
    }
};

// Comparator for priority queue (min-heap)
struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};

// Function to print Huffman Codes in preorder traversal
void printCodes(Node* root, string code) {
    if (!root) return;

    // If it's a leaf node, print character and its code
    if (!root->left && !root->right) {
        cout << root->ch << " : " << code << endl;
    }

    // Traverse left and right children
    printCodes(root->left, code + "0");
    printCodes(root->right, code + "1");
}

// Function to build Huffman Tree
Node* buildHuffmanTree(string S, vector<int>& f) {
    priority_queue<Node*, vector<Node*>, Compare> pq;

    // Create a leaf node for each character
    for (int i = 0; i < S.size(); i++) {
        pq.push(new Node(S[i], f[i]));
    }

    // Build tree until only one node remains
    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();

        Node* newNode = new Node('$', left->freq + right->freq);
        newNode->left = left;
        newNode->right = right;

        pq.push(newNode);
    }

    return pq.top();
}

int main() {
    string S = "abcdef";
    vector<int> f = {5, 9, 12, 13, 16, 45};

    Node* root = buildHuffmanTree(S, f);

    cout << "Huffman Codes (Preorder Traversal):\n";
    printCodes(root, "");

    return 0;
}
