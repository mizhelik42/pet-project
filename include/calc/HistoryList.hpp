#pragma once
#include <cstddef>

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T value;
        Node* prev = nullptr;
        Node* next = nullptr;
    };

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    int size_ = 0;

public:
    DoublyLinkedList() {}
    ~DoublyLinkedList() {clear();}

    void pushBack(T value) {
        Node* node = new Node;
        node->value = value;
        if (tail_ == nullptr) {
            head_ = tail_ = node;
        } else {
            tail_->next = node;
            node->prev = tail_;
            tail_ = node;
        }
        size_++;
    }

    bool popBack() {
        if (tail_ == nullptr) {
            return false;
        }
        Node* old = tail_;
        tail_ = tail_->prev;
        if (tail_ != nullptr) {
            tail_->next = nullptr;
        } else {
            head_ = nullptr;
        }
        delete old;
        size_--;
        return true;
    }

    template <typename Predicate>
    bool removeIf(Predicate pred) {
        bool removed = false;
        Node* cur = head_;
        while (cur != nullptr) {
            Node* next = cur->next;
            if (pred(cur->value)) {
                if (cur->prev != nullptr) {
                    cur->prev->next = cur->next;
                } else {
                    head_ = cur->next;
                }
                if (cur->next != nullptr) {
                    cur->next->prev = cur->prev;
                } else {
                    tail_ = cur->prev;
                }
                delete cur;
                size_--;
                removed = true;
            }
            cur = next;
        }
        return removed;
    }

    template <typename Predicate>
    bool findIf(Predicate pred, T& out) {
        Node* cur = head_;
        while (cur != nullptr) {
            if (pred(cur->value)) {
                out = cur->value;
                return true;
            }
            cur = cur->next;
        }
        return false;
    }

    void clear() {
        Node* cur = head_;
        while (cur != nullptr) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
        head_ = tail_ = nullptr;
        size_ = 0;
    }

    int size() {return size_;}
    bool empty() {return size_ == 0;}
};