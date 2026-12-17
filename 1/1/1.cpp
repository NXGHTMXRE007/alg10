#include <iostream>   
#include <fstream>    
#include <string>    
#include <vector> 
#include <algorithm> 
#include <chrono>
#include <cstdlib>
#include <ctime>

using namespace std;
using namespace std::chrono;

struct AVLNode {
    int key;       
    AVLNode* left; 
    AVLNode* right;
    int height;

    AVLNode(int k) {
        key = k;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};

class AVLTree {
private:
    AVLNode* root;

    // Высота узла
    int height(AVLNode* node) {
        return node ? node->height : 0;
    }
    // Разница высот
    int balanceFactor(AVLNode* node) {
        return node ? height(node->left) - height(node->right) : 0;
    }
    void updateHeight(AVLNode* node) {
        if (node) {
            node->height = 1 + max(height(node->left), height(node->right));
        }
    }
    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* t2 = x->right;
        x->right = y;
        y->left = t2;
        updateHeight(y);
        updateHeight(x);
        return x;
    }
    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* t2 = y->left;
        y->left = x;
        x->right = t2;
        updateHeight(x);
        updateHeight(y);
        return y;
    }
    AVLNode* balance(AVLNode* node) {
        if (!node) return nullptr;
        updateHeight(node);
        int bf = balanceFactor(node);
        if (bf > 1) {
            if (balanceFactor(node->left) < 0) {
                node->left = leftRotate(node->left);
            }
            return rightRotate(node);
        }
        if (bf < -1) {
            if (balanceFactor(node->right) > 0) {
                node->right = rightRotate(node->right);
            }
            return leftRotate(node);
        }

        return node;
    }

    AVLNode* insert(AVLNode* node, int key) {
        if (!node) return new AVLNode(key);
        if (key < node->key) node->left = insert(node->left, key);
        else if (key > node->key) node->right = insert(node->right, key);
        else return node;
        return balance(node);
    }

    bool search(AVLNode* node, int key) {
        if (!node) return false;
        if (key == node->key) return true;
        if (key < node->key) return search(node->left, key);
        return search(node->right, key);
    }
    AVLNode* minNode(AVLNode* node) {
        while (node && node->left) node = node->left;
        return node;
    }

    int countInRange(AVLNode* node, int low, int high) {
        if (!node) return 0;
        if (node->key < low) return countInRange(node->right, low, high);
        if (node->key > high) return countInRange(node->left, low, high);
        return 1 + countInRange(node->left, low, high) + countInRange(node->right, low, high);
    }

    void destroy(AVLNode* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    AVLTree() { root = nullptr; }
    ~AVLTree() { destroy(root); }

    void insert(int key) { root = insert(root, key); }
    bool search(int key) { return search(root, key); }
    int countInRange(int low, int high) { return countInRange(root, low, high); }
};

struct BSTNode {
    int key;
    BSTNode* left;
    BSTNode* right;

    BSTNode(int k) {
        key = k;
        left = nullptr;
        right = nullptr;
    }
};

class BST {
private:
    BSTNode* root;

    BSTNode* insert(BSTNode* node, int key) {
        if (!node) return new BSTNode(key);
        if (key < node->key) node->left = insert(node->left, key);
        else if (key > node->key) node->right = insert(node->right, key);
        return node;
    }

    bool search(BSTNode* node, int key) {
        if (!node) return false;
        if (key == node->key) return true;
        if (key < node->key) return search(node->left, key);
        return search(node->right, key);
    }

    void destroy(BSTNode* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() { root = nullptr; }
    ~BST() { destroy(root); }

    void insert(int key) { root = insert(root, key); }
    bool search(int key) { return search(root, key); }
};

class Trie {
private:
    struct TrieNode {
        TrieNode* children[26];
        bool isEndOfWord;       

        TrieNode() {
            isEndOfWord = false;
            for (int i = 0; i < 26; i++) children[i] = nullptr;
        }
    };

    TrieNode* root;
    // Собирает все слова из поддерева в вектор words
    void collectWords(TrieNode* node, string word, vector<string>& words) {
        if (!node) return;
        if (node->isEndOfWord) words.push_back(word);

        for (int i = 0; i < 26; i++) {
            if (node->children[i]) {
                collectWords(node->children[i], word + char('a' + i), words);
            }
        }
    }
    void destroy(TrieNode* node) {
        if (!node) return;
        for (int i = 0; i < 26; i++) destroy(node->children[i]);
        delete node;
    }

public:
    Trie() { root = new TrieNode(); }
    ~Trie() { destroy(root); }

    void insert(const string& word) {
        TrieNode* curr = root;
        for (char ch : word) {
            int idx = ch - 'a';
            if (!curr->children[idx]) curr->children[idx] = new TrieNode();
            curr = curr->children[idx];
        }
        curr->isEndOfWord = true;
    }

    bool search(const string& word) {
        TrieNode* curr = root;
        for (char ch : word) {
            int idx = ch - 'a';
            if (!curr->children[idx]) return false;
            curr = curr->children[idx];
        }
        return curr->isEndOfWord;
    }

    bool exportToFile(const string& filename) {
        ofstream out(filename);
        if (!out.is_open()) return false;

        vector<string> words;
        collectWords(root, "", words);
        for (const string& w : words) out << w << "\n";
        return true;
    }
};

void benchmark(const string& mode) {
    vector<int> sizes = { 1000, 5000, 10000 };
    cout << "\nРежим: " << mode << " (время в мкс)\n";
    cout << "N\tBST ins\tAVL ins\tBST srch\tAVL srch\n";

    for (int n : sizes) {
        vector<int> data(n);
        for (int i = 0; i < n; i++) {
            data[i] = (mode == "случайные") ? rand() : i;
        }

        BST bst;
        auto t1 = high_resolution_clock::now();
        for (int x : data) bst.insert(x);
        auto t2 = high_resolution_clock::now();

        AVLTree avl;
        auto t3 = high_resolution_clock::now();
        for (int x : data) avl.insert(x);
        auto t4 = high_resolution_clock::now();

        auto t5 = high_resolution_clock::now();
        for (int x : data) bst.search(x);
        auto t6 = high_resolution_clock::now();

        auto t7 = high_resolution_clock::now();
        for (int x : data) avl.search(x);
        auto t8 = high_resolution_clock::now();

        cout << n << "\t"
            << duration_cast<microseconds>(t2 - t1).count() << "\t"
            << duration_cast<microseconds>(t4 - t3).count() << "\t"
            << duration_cast<microseconds>(t6 - t5).count() << "\t\t"
            << duration_cast<microseconds>(t8 - t7).count() << "\n";
    }
}
int main() {
    setlocale(LC_ALL, "ru");
    srand(static_cast<unsigned>(time(nullptr)));

    AVLTree avl;
    for (int x : {15, 10, 20, 8, 12, 17, 25}) avl.insert(x);
    cout << "AVL поиск 12: " << (avl.search(12) ? "найден" : "не найден") << endl;
    cout << "AVL узлов в [10, 20]: " << avl.countInRange(10, 20) << endl;

    Trie trie;
    trie.insert("cat");
    trie.insert("car");
    trie.insert("dog");
    cout << "\nTrie поиск \"car\": " << (trie.search("car") ? "найдено" : "не найдено") << endl;
    cout << "Экспорт в words_export.txt: " << 
        (trie.exportToFile("words_export.txt") ? "ок" : "ошибка") << endl;

    benchmark("случайные");
    benchmark("отсортированные");

    return 0;
}