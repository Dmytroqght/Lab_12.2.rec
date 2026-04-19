// Lab_12.2.rec.cpp 
#include <iostream>
using namespace std;

struct Node {
    int info;
    Node* link;
};

// Створення вузла (дії 1, 2, 3)
Node* createNode(int value, Node* next = nullptr) {
    Node* p = new Node;       // 1
    p->info = value;          // 2
    p->link = next;           // 3
    return p;
}

// Додавання в кінець
void pushBack(Node*& head, int value) {
    if (head == nullptr) {    // 4
        head = createNode(value); // 5
        return;
    }
    pushBack(head->link, value); // 6 (рекурсивний крок)
}

// Вставка перед V1
void insertBeforeV1(Node*& head, int v1, int v2) {
    if (head == nullptr) return; // 11 (базовий випадок)

    if (head->info == v1) {      // 12 (знайшли елемент)
        // Вставляємо новий вузол: head тепер вказує на новий, 
        // а новий вказує на старий head
        head = createNode(v2, head); // 13, 14, 15

        // Продовжуємо пошук у залишку списку (після старого елемента)
        insertBeforeV1(head->link->link, v1, v2); // 16
        return;
    }
    insertBeforeV1(head->link, v1, v2); // 17 (йти далі)
}

void printList(Node* head) {
    if (head == nullptr) {      // 21
        cout << endl;           // 22
        return;
    }
    cout << head->info << (head->link ? " -> " : ""); // 23
    printList(head->link);      // 24
}

void freeList(Node*& head) {
    if (head == nullptr) return; // 25
    freeList(head->link);       // 26 (спочатку йдемо до кінця)
    delete head;                // 27 (видаляємо при поверненні)
    head = nullptr;             // 28
}

#ifndef UNIT_TESTING
int main() {
    Node* head = nullptr;       // 29
    int vals[] = { 1, 3, 2, 3, 5 };
    for (int v : vals) pushBack(head, v);

    cout << "Initial: "; printList(head);
    insertBeforeV1(head, 3, 99);
    cout << "Result:  "; printList(head);

    freeList(head);
    return 0;
}
#endif