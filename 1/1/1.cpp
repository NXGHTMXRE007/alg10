#include <iostream>
#include <vector>
#include <string>
#include <chrono>

using namespace std;
using namespace chrono;

int rotatedSearch(int a[], int n, int x) {
    int l = 0, r = n - 1;

    while (l <= r) {
        int m = l + (r - l) / 2;

        if (a[m] == x) return m;

        if (a[l] <= a[m]) {
            if (x >= a[l] && x < a[m])
                r = m - 1;
            else
                l = m + 1;
        }
        else {
            if (x > a[m] && x <= a[r])
                l = m + 1;
            else
                r = m - 1;
        }
    }
    return -1;
}
class HashTable {
    struct Node {
        string key, value;
        Node* next;

        Node(string k, string v) {
            key = k;
            value = v;
            next = nullptr;
        }
    };
    vector<Node*> table;
    int size;

    int hash(string key) {
        unsigned long long h = 0;
        for (char c : key)
            h = (h * 31 + (unsigned char)c) % size;
        return h;
    }
public:
    HashTable(int s) : size(s), table(s, nullptr) {}

    ~HashTable() {
        for (auto p : table) {
            while (p) {
                Node* t = p;
                p = p->next;
                delete t;
            }
        }
    }
    void insert(string k, string v) {
        int i = hash(k);
        Node* p = table[i];

        while (p) {
            if (p->key == k) {
                p->value = v;
                return;
            }
            p = p->next;
        }
        Node* node = new Node(k, v);
        node->next = table[i];
        table[i] = node;
    }
    bool find(string k, string& v) {
        Node* p = table[hash(k)];

        while (p) {
            if (p->key == k) {
                v = p->value;
                return true;
            }
            p = p->next;
        }
        return false;
    }
    bool remove(string k) {
        int i = hash(k);
        Node* p = table[i];
        Node* prev = nullptr;

        while (p) {
            if (p->key == k) {
                if (prev) prev->next = p->next;
                else table[i] = p->next;

                delete p;
                return true;
            }
            prev = p;
            p = p->next;
        }
        return false;
    }
    void print() {
        for (int i = 0; i < size; i++) {
            cout << i << ": ";
            for (Node* p = table[i]; p; p = p->next)
                cout << "(" << p->key << ", " << p->value << ") ";
            cout << endl;
        }
    }
};

    int binarySearch(vector<string>& a, string x) {
        int l = 0, r = (int)a.size() - 1;

        while (l <= r) {
            int m = l + (r - l) / 2;

            if (a[m] == x) return m;
            if (a[m] < x) l = m + 1;
            else r = m - 1;
        }
        return -1;
    }

    void compare() {
        int sizes[] = { 1000, 10000, 100000 };

        cout << "\nN\tBinary (мкс)\tHash (мкс)\n";

        for (int n : sizes) {
            vector<string> a;
            HashTable ht(2 * n + 1);

            for (int i = 0; i < n; i++) {
                string key = "key" + to_string(i);
                a.push_back(key);
                ht.insert(key, "value" + to_string(i));
            }
            auto start = high_resolution_clock::now();

            long long sum = 0;
            for (int i = 0; i < 10000; i++)
                sum += binarySearch(a, a[i % n]);

            auto end = high_resolution_clock::now();
            auto t1 = duration_cast<microseconds>(end - start).count();

            start = high_resolution_clock::now();

            string value;
            for (int i = 0; i < 10000; i++) {
                ht.find(a[i % n], value);
                sum += value.size();
            }

            end = high_resolution_clock::now();
            auto t2 = duration_cast<microseconds>(end - start).count();

            cout << n << "\t" << t1 << "\t\t" << t2 << endl;
        }
    }

int main() {
    setlocale(LC_ALL, "Russian");

    int a[] = { 7, 9, 11, 13, 1, 3, 5 };

    cout << "Циклический поиск:\n";
    cout << "Индекс числа 3: " << rotatedSearch(a, 7, 3) << endl;
    cout << "Индекс числа 8: " << rotatedSearch(a, 7, 8) << endl;

    cout << "\nХеш-таблица:\n";

    HashTable ht(5);

    ht.insert("apple", "яблоко");
    ht.insert("car", "машина");
    ht.insert("house", "дом");
    ht.insert("book", "книга");
    ht.insert("computer", "компьютер");

    ht.print();

    string value;

    if (ht.find("apple", value))
        cout << "\napple: " << value << endl;

    ht.remove("car");

    cout << "\nПосле удаления car:\n";
    ht.print();

    compare();

    return 0;
}