// ============================================================
//  Структуры данных: Связный список (Doubly Linked List)
// ============================================================
//  Сложность:
//    Вставка/удаление: O(1) при наличии указателя
//    Поиск по индексу: O(n)
//  Применение: реализация дека, LRU-кэш
// ============================================================

#include <iostream>
#include <stdexcept>

template<typename T>
class DoublyLinkedList {
    struct Node {
        T data;
        Node* prev;
        Node* next;
        explicit Node(const T& val) : data(val), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int   sz;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), sz(0) {}

    ~DoublyLinkedList() { while (head) { auto* tmp = head->next; delete head; head = tmp; } }

    void pushBack(const T& val) {
        Node* node = new Node(val);
        if (!tail) { head = tail = node; }
        else       { tail->next = node; node->prev = tail; tail = node; }
        ++sz;
    }

    void pushFront(const T& val) {
        Node* node = new Node(val);
        if (!head) { head = tail = node; }
        else       { node->next = head; head->prev = node; head = node; }
        ++sz;
    }

    void popBack() {
        if (!tail) return;
        Node* tmp = tail;
        tail = tail->prev;
        if (tail) tail->next = nullptr;
        else head = nullptr;
        delete tmp; --sz;
    }

    void popFront() {
        if (!head) return;
        Node* tmp = head;
        head = head->next;
        if (head) head->prev = nullptr;
        else tail = nullptr;
        delete tmp; --sz;
    }

    // Вставить после элемента с данным значением
    void insertAfter(const T& after, const T& val) {
        for (Node* cur = head; cur; cur = cur->next) {
            if (cur->data == after) {
                Node* node = new Node(val);
                node->next = cur->next;
                node->prev = cur;
                if (cur->next) cur->next->prev = node;
                else tail = node;
                cur->next = node;
                ++sz; return;
            }
        }
    }

    void remove(const T& val) {
        for (Node* cur = head; cur; cur = cur->next) {
            if (cur->data == val) {
                if (cur->prev) cur->prev->next = cur->next;
                else           head = cur->next;
                if (cur->next) cur->next->prev = cur->prev;
                else           tail = cur->prev;
                delete cur; --sz; return;
            }
        }
    }

    void reverse() {
        Node* cur = head;
        while (cur) {
            std::swap(cur->prev, cur->next);
            cur = cur->prev;   // был next, стал prev
        }
        std::swap(head, tail);
    }

    void print() const {
        std::cout << "[ ";
        for (Node* cur = head; cur; cur = cur->next)
            std::cout << cur->data << " ";
        std::cout << "]\n";
    }

    int size() const { return sz; }
};

int main() {
    DoublyLinkedList<int> list;
    list.pushBack(1); list.pushBack(2); list.pushBack(3);
    list.pushFront(0);
    list.print();               // [ 0 1 2 3 ]

    list.insertAfter(2, 99);
    list.print();               // [ 0 1 2 99 3 ]

    list.remove(99);
    list.print();               // [ 0 1 2 3 ]

    list.reverse();
    list.print();               // [ 3 2 1 0 ]

    list.popFront(); list.popBack();
    list.print();               // [ 2 1 ]

    std::cout << "Размер: " << list.size() << "\n";
    return 0;
}
// Компиляция: g++ -std=c++17 01_linked_list.cpp -o linked_list