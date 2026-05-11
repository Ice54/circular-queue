#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

class CircularQueue {
private:
    Node* tail;
public:
    CircularQueue() : tail(nullptr) {}

    void enqueueFront(int val) {
        Node* newNode = new Node(val);
        if (!tail) {
            tail = newNode;
            tail->next = tail;
        } else {
            newNode->next = tail->next;
            tail->next = newNode;
        }
    }

    void enqueueRear(int val) {
        Node* newNode = new Node(val);
        if (!tail) {
            tail = newNode;
            tail->next = tail;
        } else {
            newNode->next = tail->next;
            tail->next = newNode;
            tail = newNode;
        }
    }

    void dequeueFront() {
        if (!tail) return;
        Node* head = tail->next;
        if (head == tail) {
            delete head;
            tail = nullptr;
        } else {
            tail->next = head->next;
            delete head;
        }
    }

    void dequeueRear() {
        if (!tail) return;
        if (tail->next == tail) {
            delete tail;
            tail = nullptr;
        } else {
            Node* current = tail->next;
            while (current->next != tail)
                current = current->next;
            current->next = tail->next;
            delete tail;
            tail = current;
        }
    }

    void traverse() {
        if (!tail) {
            cout << "Queue empty.\n";
            return;
        }
        Node* current = tail->next;
        do {
            cout << current->data << " ";
            current = current->next;
        } while (current != tail->next);
        cout << endl;
    }

    ~CircularQueue() {
        if (!tail) return;
        Node* current = tail->next;
        while (current != tail) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
        delete tail;
    }
};

int main() {
    CircularQueue cq;

    cq.enqueueRear(10);
    cq.enqueueRear(20);
    cq.enqueueFront(5);
    cq.traverse();              

    cq.dequeueFront();
    cq.traverse();               
    cq.dequeueRear();
    cq.traverse();               

    cq.enqueueRear(15);
    cq.traverse();              

    return 0;
}