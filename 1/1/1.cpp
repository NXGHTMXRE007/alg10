#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>

using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

class BinaryTree {
private:
    Node* root;

    void preOrder(Node* node) const {
        if (!node) return;
        cout << node->data << " ";
        preOrder(node->left);
        preOrder(node->right);
    }

    void inOrder(Node* node) const {
        if (!node) return;
        inOrder(node->left);
        cout << node->data << " ";
        inOrder(node->right);
    }

    void postOrder(Node* node) const {
        if (!node) return;
        postOrder(node->left);
        postOrder(node->right);
        cout << node->data << " ";
    }

    bool isFull(Node* node) const {
        if (!node) return true;
        if (!node->left && !node->right) return true;
        if (node->left && node->right) {
            return isFull(node->left) && isFull(node->right);
        }
        return false;
    }

    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BinaryTree() : root(nullptr) {} 
    ~BinaryTree() { destroy(root); }

    void buildSample() {
        destroy(root);
        root = new Node(10);
        root->left = new Node(5);
        root->right = new Node(15);
        root->left->left = new Node(3);
        root->left->right = new Node(7);
        root->right->left = new Node(12);
        root->right->right = new Node(20);
    }

    void preOrder() const { preOrder(root); cout << endl; }
    void inOrder() const { inOrder(root); cout << endl; }
    void postOrder() const { postOrder(root); cout << endl; }

    void levelOrder() const {
        if (!root) return;
        queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            Node* curr = q.front();
            q.pop();
            cout << curr->data << " ";
            if (curr->left) q.push(curr->left);
            if (curr->right) q.push(curr->right);
        }
        cout << endl;
    }

    bool isFull() const { return isFull(root); }
};

class BST {
private:
    Node* root;

    Node* insert(Node* node, int key) {
        if (!node) return new Node(key);
        if (key < node->data) node->left = insert(node->left, key);
        else if (key > node->data) node->right = insert(node->right, key);
        return node;
    }

    Node* search(Node* node, int key) const {
        if (!node || node->data == key) return node;
        if (key < node->data) return search(node->left, key);
        return search(node->right, key);
    }

    Node* findMinNode(Node* node) const {
        while (node && node->left) node = node->left;
        return node;
    }

    Node* findMaxNode(Node* node) const {
        while (node && node->right) node = node->right;
        return node;
    }

    Node* remove(Node* node, int key) {
        if (!node) return nullptr;
        if (key < node->data) node->left = remove(node->left, key);
        else if (key > node->data) node->right = remove(node->right, key);
        else {
            if (!node->left && !node->right) {
                delete node;
                return nullptr;
            }
            else if (!node->left) {
                Node* temp = node->right;
                delete node;
                return temp;
            }
            else if (!node->right) {
                Node* temp = node->left;
                delete node;
                return temp;
            }
            else {
                Node* minNode = findMinNode(node->right);
                node->data = minNode->data;
                node->right = remove(node->right, minNode->data);
            }
        }
        return node;
    }

    void inOrder(Node* node) const {
        if (!node) return;
        inOrder(node->left);
        cout << node->data << " ";
        inOrder(node->right);
    }

    int height(Node* node) const {
        if (!node) return 0;
        return 1 + max(height(node->left), height(node->right));
    }

    Node* buildBalanced(const vector<int>& arr, int left, int right) {
        if (left > right) return nullptr;
        int mid = left + (right - left) / 2;
        Node* node = new Node(arr[mid]);
        node->left = buildBalanced(arr, left, mid - 1);
        node->right = buildBalanced(arr, mid + 1, right);
        return node;
    }

    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}
    ~BST() { destroy(root); }

    void insert(int key) { root = insert(root, key); }
    bool search(int key) const { return search(root, key) != nullptr; }
    void remove(int key) { root = remove(root, key); }

    void printInOrder() const {
        inOrder(root);
        cout << endl;
    }

    int getHeight() const { return height(root); }

    int getMin() const {
        Node* m = findMinNode(root);
        return m ? m->data : -1;
    }

    int getMax() const {
        Node* m = findMaxNode(root);
        return m ? m->data : -1;
    }

    void buildFromSortedArray(const vector<int>& arr) {
        destroy(root);
        root = buildBalanced(arr, 0, static_cast<int>(arr.size()) - 1);
    }
};

int main() {
    setlocale(LC_ALL, "ru");
    srand(static_cast<unsigned>(time(nullptr)));
    BinaryTree bt;
    bt.buildSample();
    cout << "Pre-order:   "; bt.preOrder();
    cout << "In-order:    "; bt.inOrder();
    cout << "Post-order:  "; bt.postOrder();
    cout << "Level-order: "; bt.levelOrder();
    cout << "Дерево полное: " << (bt.isFull() ? "Да" : "Нет") << endl;
    vector<int> sortedArr = { 10, 20, 30, 40, 50, 60, 70 };
    BST balancedTree;
    balancedTree.buildFromSortedArray(sortedArr);
    cout << "In-order: "; balancedTree.printInOrder();
    cout << "Высота сбалансированного BST: " << balancedTree.getHeight() << endl;
    cout << "Поиск 40: " << (balancedTree.search(40) ? "найден" : "не найден") << endl;
    BST randomTree;
    cout << "Сгенерированные числа: ";
    for (int i = 0; i < 20; ++i) {
        int val = rand() % 100 + 1;
        cout << val << " ";
        randomTree.insert(val);
    }
    cout << endl;
    cout << "Отсортированная последовательность (in-order): ";
    randomTree.printInOrder();
    cout << "Минимум: " << randomTree.getMin() << endl;
    cout << "Максимум: " << randomTree.getMax() << endl;
    cout << "Высота дерева: " << randomTree.getHeight() << endl;
    int delKey;
    cout << "Введите число для удаления: ";
    cin >> delKey;
    randomTree.remove(delKey);
    cout << "После удаления: ";
    randomTree.printInOrder();

    return 0;
}