#include <iostream>
#include <windows.h>  // used for unicode output in windows
using namespace std;

class Node {
public:
	//here we are going to initialize data and refernce prev and next node
    int data;
    Node* prev;
    Node* next;
    Node(int val) : data(val), prev(nullptr), next(nullptr) {}
};

class DoublyLinkedList {
private:
    Node* head;
    Node* tail;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}
    bool isEmpty() { return head == nullptr; }
//inserting a new node at the beginning of our linkedList
    void insertAtBeginning(int data) {
        Node* newNode = new Node(data);
        if (isEmpty()) {
            head = newNode;
            tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        cout << "Inserted " << data << " at the beginning." << endl;
    }
    //insert at the end now

    void insertAtEnd(int data) {
        Node* newNode = new Node(data);
        if (isEmpty()) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        cout << "Inserted " << data << " at the end." << endl;
    }
    // this is represent next of the current  node

    void insertAfter(int key, int data) {
        if (isEmpty()) {
            cout << "List is empty. Cannot insert after " << key << "." << endl;
            return;
        }
        Node* current = head;
        while (current != nullptr && current->data != key) {
            current = current->next;
        }
        if (current == nullptr) {
            cout << "Node with value " << key << " not found. Cannot insert." << endl;
            return;
        }
        if (current == tail) {
            insertAtEnd(data);
            return;
        }
        Node* newNode = new Node(data);
        newNode->next = current->next;
        newNode->prev = current;
        current->next->prev = newNode;
        current->next = newNode;
        cout << "Inserted " << data << " after " << key << "." << endl;
    }
    // this handles previous data, we are going to insert a data at the previous slot of the current node
    void insertBefore(int key, int data) {
        if (isEmpty()) {
            cout << "List is empty. Cannot insert before " << key << "." << endl;
            return;
        }
        if (head->data == key) {
            insertAtBeginning(data);
            return;
        }
        Node* current = head;
        while (current != nullptr && current->data != key) {
            current = current->next;
        }
        if (current == nullptr) {
            cout << "Node with value " << key << " not found. Cannot insert." << endl;
            return;
        }
        Node* newNode = new Node(data);
        newNode->next = current;
        newNode->prev = current->prev;
        current->prev->next = newNode;
        current->prev = newNode;
        cout << "Inserted " << data << " before " << key << "." << endl;
    }

    void deleteFromBeginning() {
        if (isEmpty()) {
            cout << "List is empty. Cannot delete from beginning." << endl;
            return;
        }
        Node* nodeToDelete = head;
        if (head == tail) {
            head = nullptr;
            tail = nullptr;
        } else {
            head = head->next;
            head->prev = nullptr;
        }
        cout << "Deleted " << nodeToDelete->data << " from beginning." << endl;
        delete nodeToDelete;
    }

    void deleteFromEnd() {
        if (isEmpty()) {
            cout << "List is empty. Cannot delete from end." << endl;
            return;
        }
        Node* nodeToDelete = tail;
        if (head == tail) {
            head = nullptr;
            tail = nullptr;
        } else {
            tail = tail->prev;
            tail->next = nullptr;
        }
        cout << "Deleted " << nodeToDelete->data << " from end." << endl;
        delete nodeToDelete;
    }

    void deleteNode(int key) {
        if (isEmpty()) {
            cout << "List is empty. Cannot delete " << key << "." << endl;
            return;
        }
        Node* current = head;
        if (head->data == key) {
            deleteFromBeginning();
            return;
        }
        while (current != nullptr && current->data != key) {
            current = current->next;
        }
        if (current == nullptr) {
            cout << "Node with value " << key << " not found. Cannot delete." << endl;
            return;
        }
        if (current == tail) {
            deleteFromEnd();
            return;
        }
        current->prev->next = current->next;
        current->next->prev = current->prev;
        cout << "Deleted " << current->data << "." << endl;
        delete current;
    }
    //let's search for a key to our slot in the linkedlist so that we can access what is inside of it

    bool search(int key) {
        Node* current = head;
        int position = 0;
        while (current != nullptr) {
            if (current->data == key) {
                cout << "Found " << key << " at position " << position << " (index 0)." << endl;
                return true;
            }
            current = current->next;
            position++;
        }
        cout << key << " not found in the list." << endl;
        return false;
    }

    void displayForward() {
        if (isEmpty()) {
            cout << "List is empty." << endl;
            return;
        }
        Node* current = head;
        cout << "List (Forward): ";
        while (current != nullptr) {
            cout << current->data << " <-> ";
            current = current->next;
        }
        cout << "NULL" << endl;
    }

    void displayBackward() {
        if (isEmpty()) {
            cout << "List is empty." << endl;// if the current is enpty output this
            return;
        }
        Node* current = tail;
        cout << "List (Backward): ";
        while (current != nullptr) {
            cout << current->data << " <-> ";
            current = current->prev;
        }
        cout << "NULL" << endl;
    }

    int getSize() {
        int count = 0;
        Node* current = head;
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        return count;
    }

    ~DoublyLinkedList() {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = nullptr;
        tail = nullptr;
        cout << "DoublyLinkedList destructor called. Memory freed." << endl;
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8); // Enable Unicode output (for Windows console)

    DoublyLinkedList myList;// we are calling our class

    myList.insertAtEnd(10);
    myList.insertAtEnd(20);
    myList.insertAtEnd(30);
    myList.displayForward();
    cout << "List size: " << myList.getSize() << endl;

    myList.insertAtBeginning(5);
    myList.displayForward();
    cout << "List size: " << myList.getSize() << endl;

    myList.deleteFromBeginning();
    myList.displayForward();
    cout << "List size: " << myList.getSize() << endl;

    myList.deleteNode(20);
    myList.displayForward();
    cout << "List size: " << myList.getSize() << endl;

    // Test destructor with scoped list
    {
        DoublyLinkedList tempList;
        tempList.insertAtEnd(100);
        tempList.insertAtEnd(200);
        cout << "Inside block, tempList size: " << tempList.getSize() << endl;
    } // Destructor will be called here
    cout << "Outside block. tempList no longer exists." << endl;
system("pause");  
    return 0;
}

