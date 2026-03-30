#include <iostream>
#include <vector>
#include <climits>
#include <queue>
using namespace std;

struct Node {
    int data;
    Node *left;
    Node *right;

    Node(int val) {
        data = val;
        left = right = NULL;
    }
};

int max(int a, int b) {
    return (a > b) ? a : b;
}

int findMax(Node* node, int &res) {

    if (node == NULL)
        return 0;

    if (node->left == NULL && node->right == NULL)
        return node->data;

    int ls = findMax(node->left, res);
    int rs = findMax(node->right, res);

    if (node->left != NULL && node->right != NULL) {
        res = max(res, ls + rs + node->data);
        return max(ls, rs) + node->data;
    }

    if (node->left == NULL)
        return rs + node->data;
    else
        return ls + node->data;
}

int maxLeafToLeafSum(Node* root) {

    int res = INT_MIN;

    int val = findMax(root, res);

    if (res == INT_MIN)
        return val;

    return res;
}

Node* buildTree() {
    string val;
    cin >> val;

    if (val == "N") return NULL;

    Node* root = new Node(stoi(val));
    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* curr = q.front();
        q.pop();

        string leftVal, rightVal;
        cin >> leftVal >> rightVal;

        if (leftVal != "N") {
            curr->left = new Node(stoi(leftVal));
            q.push(curr->left);
        }

        if (rightVal != "N") {
            curr->right = new Node(stoi(rightVal));
            q.push(curr->right);
        }
    }

    return root;
}

int main() {

    cout << "Enter tree in level order (use N for NULL):\n";

    Node* root = buildTree();

    cout << "Maximum Leaf to Leaf Path Sum: "
         << maxLeafToLeafSum(root);

    return 0;
}