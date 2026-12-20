#pragma once
#include "DoubleNode.h"
#include <stdexcept>

template <typename T>
class LinkedList {
    DoubleNode<T>* head;     // oldest element
    DoubleNode<T>* tail;     // newest element
    DoubleNode<T>* current;  // the element currently being viewed
    int size;

public:  // everything below is usable from outside the class
    LinkedList() {
        head = nullptr;
        tail = nullptr;
        current = nullptr;
        size = 0;
    }

    // Frees every node. It deletes NODES only, never the data inside them
    // (for Moves, the captured pieces are owned elsewhere, not by the list).
        LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    ~LinkedList() {
        DoubleNode<T>* node = head;
        while (node != nullptr) {
            DoubleNode<T>* next = node->next;  // save before deleting
            delete node;
            node = next;
        }
    }

    // Takes the VALUE; the list builds the node itself.
    void add(T value) {
        DoubleNode<T>* node = new DoubleNode<T>(value);  // fixed: pointer, and value passed in
        if (isEmpty()) {
            head = node;
            tail = node;
        } else {
            tail->next = node;   // old tail points forward to the new node
            node->prev = tail;   // new node points back to the old tail
            tail = node;
        }
        current = tail;          // viewing the latest element after adding
        size++;
    }

    // Does nothing at the ends, and does nothing on an empty list.
    void moveForward() {
        if (isEmpty() || current == tail) {
            return;
        }
        current = current->next;
    }

    void moveBackward() {
        if (isEmpty() || current == head) {
            return;
        }
        current = current->prev;
    }

    // Removes the newest element (called when the player undoes).
    void removeLast() {
        if (isEmpty()) {
            throw std::runtime_error("List is empty, cannot remove");  
        }
        DoubleNode<T>* temp = tail;

        if (current == temp) {
            current = temp->prev;   
        }

        tail = temp->prev;
        if (tail == nullptr) {
            head = nullptr;         // list had one element, now it's empty
        } else {
            tail->next = nullptr;   // new tail has nothing after it
        }

        delete temp;
        size--;                     // was missing before
    }

    // The element currently being viewed.
    T getCurrent() const {
        if (current == nullptr) {
            throw std::runtime_error("List is empty");
        }
        return current->data;
    }

    bool isEmpty() const {
        return size == 0;
    }

    int getSize() const {
        return size;
    }
};