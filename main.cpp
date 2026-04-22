#include <iostream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

int depth[1005];
int parent[1005];

void build(const vector<int>& preorder, int& index, int p, int d) {
    if (index >= preorder.size()) return;
    int val = preorder[index++];
    if (val == -1) return;

    depth[val] = d;
    parent[val] = p;

    build(preorder, index, val, d + 1); // left
    build(preorder, index, val, d + 1); // right
}

int main() {
    int Q;
    if (!(cin >> Q)) return 0;

    vector<pair<int, int>> queries(Q);
    for (int i = 0; i < Q; ++i) {
        cin >> queries[i].first >> queries[i].second;
    }

    // Read the rest of the input as the preorder traversal
    // Since it's on the last line, we can read until EOF
    vector<int> preorder;
    int val;
    while (cin >> val) {
        preorder.push_back(val);
    }

    for (int i = 0; i < 1005; ++i) {
        depth[i] = -1;
        parent[i] = -1;
    }

    int index = 0;
    build(preorder, index, 0, 0);

    for (int i = 0; i < Q; ++i) {
        int x = queries[i].first;
        int y = queries[i].second;

        if (x < 1005 && y < 1005 && depth[x] != -1 && depth[y] != -1 && depth[x] == depth[y] && parent[x] != parent[y]) {
            cout << 1 << endl;
        } else {
            cout << 0 << endl;
        }
    }

    return 0;
}
