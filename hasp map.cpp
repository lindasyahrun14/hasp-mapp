#include <iostream>
using namespace std;

// Konstanta ukuran tabel
const int SIZE = 10;

// Struktur Node untuk Linked List (rantai)
struct Node {
    int key;
    int value;
    Node* next;
};

// Array of Pointers (Hash Table)
Node* hashTable[SIZE];

// --- FUNGSI HASH ---
// Menghitung indeks bucket
int hashFunction(int key) {
    return key % SIZE;
}

// --- INISIALISASI ---
// Mengatur semua bucket menjadi nullptr
void initTable() {
    for (int i = 0; i < SIZE; i++) {
        hashTable[i] = nullptr;
    }
}

// --- INSERT ---
// Menyisipkan atau memperbarui data (Key-Value)
void insert(int key, int value) {
    int index = hashFunction(key);

    // 1. Cek Duplikat/Update Value (Melintasi Linked List)
    Node* cur = hashTable[index];
    while (cur != nullptr) {
        if (cur->key == key) {
            cur->value = value; // Update nilai jika key ditemukan
            cout << "Key " << key << " diperbarui.\n";
            return;
        }
        cur = cur->next;
    }

    // 2. Insert di Kepala (Prepend)
    Node* newNode = new Node;
    newNode->key = key;
    newNode->value = value;

    newNode->next = hashTable[index]; // Node baru menunjuk ke head lama
    hashTable[index] = newNode;       // Node baru menjadi head
}

// --- DISPLAY ---
// Menampilkan seluruh isi Hash Table
void display() {
    cout << "\n=== ISI HASH TABLE ===\n";
    for (int i = 0; i < SIZE; i++) {
        cout << "Bucket " << i << ": ";
        Node* tmp = hashTable[i];
        while (tmp != nullptr) {
            cout << "(" << tmp->key << ", " << tmp->value << ") -> ";
            tmp = tmp->next;
        }
        cout << "NULL\n";
    }
    cout << "======================\n";
}

// --- MAIN FUNCTION ---
int main() {
    initTable();

    // Penyisipan Data (Collision terjadi di Bucket 1)
    insert(1, 100);
    insert(11, 200); // 11 % 10 = 1 (Collision dengan key 1)
    insert(21, 300); // 21 % 10 = 1 (Collision dengan key 1 dan 11)
    insert(5, 500);
    insert(15, 600); // 15 % 10 = 5 (Collision dengan key 5)
    
    // Update Data
    insert(11, 250); // Memperbarui value key 11

    display();

    return 0;
}