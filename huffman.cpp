// huffman.cpp
#include <bits/stdc++.h>
using namespace std;

struct Node {
    char ch;
    int freq;
    Node *left, *right;
    Node(char c, int f): ch(c), freq(f), left(nullptr), right(nullptr) {}
    Node(int f, Node* l, Node* r): ch('\0'), freq(f), left(l), right(r) {}
    bool isLeaf() const { return left == nullptr && right == nullptr; }
};

struct Compare {
    bool operator()(const Node* a, const Node* b) const {
        if (a->freq != b->freq) return a->freq > b->freq; // min-heap
        // deterministic tie-breaker: if both leaves, smaller char first
        if (a->isLeaf() && b->isLeaf()) return a->ch > b->ch;
        return a > b; // fallback
    }
};

void preorderCodes(Node* node, const string& code, vector<pair<char,string>>& out) {
    if (!node) return;
    if (node->isLeaf()) {
        out.push_back({node->ch, code});
        return;
    }
    preorderCodes(node->left, code + "0", out);
    preorderCodes(node->right, code + "1", out);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cout << "Enter number of characters (N): ";
    if (!(cin >> N)) return 0;

    cout << "Enter " << N << " characters (either as one string e.g. abcdef or separated by spaces): ";
    vector<char> chars(N);
    string token;
    cin >> token;
    if ((int)token.size() == N) {
        for (int i = 0; i < N; ++i) chars[i] = token[i];
    } else {
        // token is first character; read remaining N-1 tokens
        chars[0] = token[0];
        for (int i = 1; i < N; ++i) {
            cin >> token;
            chars[i] = token[0];
        }
    }

    cout << "Enter " << N << " frequencies separated by spaces: ";
    vector<int> freq(N);
    for (int i = 0; i < N; ++i) cin >> freq[i];

    priority_queue<Node*, vector<Node*>, Compare> pq;
    for (int i = 0; i < N; ++i) pq.push(new Node(chars[i], freq[i]));

    while (pq.size() > 1) {
        Node* l = pq.top(); pq.pop();
        Node* r = pq.top(); pq.pop();
        Node* parent = new Node(l->freq + r->freq, l, r);
        pq.push(parent);
    }

    Node* root = pq.top();
    vector<pair<char,string>> codes;
    if (root->isLeaf()) {
        codes.push_back({root->ch, "0"}); // single char edge case
    } else {
        preorderCodes(root, "", codes);
    }

    // Print codes in preorder order (space separated)
    for (size_t i = 0; i < codes.size(); ++i) {
        cout << codes[i].second;
        if (i + 1 < codes.size()) cout << "   ";
    }
    cout << "\n\nMapping (char : code):\n";
    for (auto &p : codes) cout << p.first << " : " << p.second << "\n";

    return 0;
}
