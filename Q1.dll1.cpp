#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node* prev;
    Node(int val) {
        data = val;
        next = prev = NULL;
    }
};

class DoublyLinkedList {
    Node* head;
public:
    DoublyLinkedList() {
        head = NULL;
    }

    void insertAtBeginning(int val) {
        Node* newNode = new Node(val);
        if (head != NULL) {
            newNode->next = head;
            head->prev = newNode;
        }
        head = newNode;
        cout << "Inserted " << val << " at beginning.\n";
    }

    void insertAtEnd(int val) {
        Node* newNode = new Node(val);
        if (head == NULL) {
            head = newNode;
            cout << "Inserted " << val << " as first node.\n";
            return;
        }
        Node* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
        newNode->prev = temp;
        cout << "Inserted " << val << " at end.\n";
    }

    void insertAfter(int key, int val) {
        Node* temp = head;
        while (temp && temp->data != key)
            temp = temp->next;
        if (!temp) {
            cout << "Node " << key << " not found.\n";
            return;
        }
        Node* newNode = new Node(val);
        newNode->next = temp->next;
        newNode->prev = temp;
        if (temp->next)
            temp->next->prev = newNode;
        temp->next = newNode;
        cout << "Inserted " << val << " after " << key << ".\n";
    }

    void insertBefore(int key, int val) {
        Node* temp = head;
        while (temp && temp->data != key)
            temp = temp->next;
        if (!temp) {
            cout << "Node " << key << " not found.\n";
            return;
        }
        Node* newNode = new Node(val);
        newNode->next = temp;
        newNode->prev = temp->prev;
        if (temp->prev)
            temp->prev->next = newNode;
        else
            head = newNode;
        temp->prev = newNode;
        cout << "Inserted " << val << " before " << key << ".\n";
    }

    void deleteNode(int key) {
        Node* temp = head;
        while (temp && temp->data != key)
            temp = temp->next;
        if (!temp) {
            cout << "Node " << key << " not found.\n";
            return;
        }
        if (temp->prev)
            temp->prev->next = temp->next;
        else
            head = temp->next;
        if (temp->next)
            temp->next->prev = temp->prev;
        delete temp;
        cout << "Deleted node " << key << ".\n";
    }

    void search(int key) {
        Node* temp = head;
        while (temp) {
            if (temp->data == key) {
                cout << "Node " << key << " found.\n";
                return;
            }
            temp = temp->next;
        }
        cout << "Node " << key << " not found.\n";
    }

    void display() {
        Node* temp = head;
        cout << "Doubly Linked List: ";
        while (temp) {
            cout << temp->data << " <-> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }
};



class CircularLinkedList {
    Node* head;
public:
    CircularLinkedList() {
        head = NULL;
    }

    void insertAtBeginning(int val) {
        Node* newNode = new Node(val);
        if (!head) {
            head = newNode;
            newNode->next = head;
        } else {
            Node* temp = head;
            while (temp->next != head)
                temp = temp->next;
            temp->next = newNode;
            newNode->next = head;
            head = newNode;
        }
        cout << "Inserted " << val << " at beginning.\n";
    }

    void insertAtEnd(int val) {
        Node* newNode = new Node(val);
        if (!head) {
            head = newNode;
            newNode->next = head;
        } else {
            Node* temp = head;
            while (temp->next != head)
                temp = temp->next;
            temp->next = newNode;
            newNode->next = head;
        }
        cout << "Inserted " << val << " at end.\n";
    }

    void insertAfter(int key, int val) {
        if (!head) {
            cout << "List empty.\n";
            return;
        }
        Node* temp = head;
        do {
            if (temp->data == key) {
                Node* newNode = new Node(val);
                newNode->next = temp->next;
                temp->next = newNode;
                cout << "Inserted " << val << " after " << key << ".\n";
                return;
            }
            temp = temp->next;
        } while (temp != head);
        cout << "Node " << key << " not found.\n";
    }

    void deleteNode(int key) {
        if (!head) {
            cout << "List empty.\n";
            return;
        }
        Node *curr = head, *prev = NULL;
        do {
            if (curr->data == key) {
                if (curr == head && curr->next == head) {
                    head = NULL;
                } else {
                    if (curr == head) {
                        Node* last = head;
                        while (last->next != head)
                            last = last->next;
                        head = head->next;
                        last->next = head;
                    } else {
                        prev->next = curr->next;
                    }
                }
                delete curr;
                cout << "Deleted node " << key << ".\n";
                return;
            }
            prev = curr;
            curr = curr->next;
        } while (curr != head);
        cout << "Node " << key << " not found.\n";
    }

    void search(int key) {
        if (!head) {
            cout << "List empty.\n";
            return;
        }
        Node* temp = head;
        do {
            if (temp->data == key) {
                cout << "Node " << key << " found.\n";
                return;
            }
            temp = temp->next;
        } while (temp != head);
        cout << "Node " << key << " not found.\n";
    }

    void display() {
        if (!head) {
            cout << "List empty.\n";
            return;
        }
        Node* temp = head;
        cout << "Circular Linked List: ";
        do {
            cout << temp->data << " -> ";
            temp = temp->next;
        } while (temp != head);
        cout << "(back to head)\n";
    }
};

int main() {
    DoublyLinkedList dll;
    CircularLinkedList cll;
    int choice, listType, val, key;

    while (true) {
        cout << "\n==== MAIN MENU ====\n";
        cout << "1. Doubly Linked List\n";
        cout << "2. Circular Linked List\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> listType;

        if (listType == 3) break;

        cout << "\n1. Insert at Beginning\n2. Insert at End\n3. Insert After a Node\n4. Insert Before a Node (DLL only)\n5. Delete a Node\n6. Search a Node\n7. Display\n8. Back to Main Menu\n";
        while (true) {
            cout << "\nEnter operation: ";
            cin >> choice;
            if (choice == 8) break;

            switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> val;
                if (listType == 1) dll.insertAtBeginning(val);
                else cll.insertAtBeginning(val);
                break;
            case 2:
                cout << "Enter value: ";
                cin >> val;
                if (listType == 1) dll.insertAtEnd(val);
                else cll.insertAtEnd(val);
                break;
            case 3:
                cout << "Enter key and value: ";
                cin >> key >> val;
                if (listType == 1) dll.insertAfter(key, val);
                else cll.insertAfter(key, val);
                break;
            case 4:
                if (listType == 1) {
                    cout << "Enter key and value: ";
                    cin >> key >> val;
                    dll.insertBefore(key, val);
                } else cout << "Not available for Circular Linked List.\n";
                break;
            case 5:
                cout << "Enter key to delete: ";
                cin >> key;
                if (listType == 1) dll.deleteNode(key);
                else cll.deleteNode(key);
                break;
            case 6:
                cout << "Enter key to search: ";
                cin >> key;
                if (listType == 1) dll.search(key);
                else cll.search(key);
                break;
            case 7:
                if (listType == 1) dll.display();
                else cll.display();
                break;
            default:
                cout << "Invalid choice.\n";
            }
        }
    }

    cout << "Exiting program.\n";
    return 0;
}
