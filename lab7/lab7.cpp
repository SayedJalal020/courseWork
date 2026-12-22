#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <algorithm>
using namespace std;

struct Node {
    int left;
    int right;
};

unordered_map<int, Node> tree;

int findHeight(int node) {
    if (node == 0) return 0;
    return 1 + max(findHeight(tree[node].left), findHeight(tree[node].right));
}

int main() {
    string filename;
    cout<<"Enter a file name: ";
    cin >> filename;
    ifstream file(filename);
     if (!file.is_open()) {
        cout << "Error: cannot open file\n";
        return 1;
    }
    int n, l, r;
    unordered_map<int, bool> isChild;
    while (file >> n >> l >> r) {
        tree[n] = {l, r};
        if (l) isChild[l] = true;
        if (r) isChild[r] = true;
    }
    file.close();

    int root = 0;
    for (auto &p : tree)
        if (!isChild[p.first]) { root = p.first; break; }

    cout << "File: " << filename << endl;
    cout << "Root: " << root << endl;
    cout << "Height: " << findHeight(root) << endl;
}

