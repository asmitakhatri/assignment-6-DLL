#include <iostream>
using namespace std;


class Node {
public:
    char data;
    Node* prev;
    Node* next;

    Node(char val) {
        data = val;
        prev = NULL;
        next = NULL;
    }
};


class DoublyLinkedList {
public:
    Node* head;

    DoublyLinkedList() {
        head = NULL;
    }

  
    void append(char val) {
        Node* newNode = new Node(val);
        if (head == NULL) {
            head = newNode;
            return;
        }
        Node* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
        newNode->prev = temp;
    }

 
    bool isPalindrome() {
        if (head == NULL || head->next == NULL)
            return true;

      
        Node* left = head;
        Node* right = head;
        while (right->next != NULL)
            right = right->next;

        while (left != right && right->next != left) {
            if (left->data != right->data)
                return false;
            left = left->next;
            right = right->prev;
        }
        return true;
    }
};


int main() {
    DoublyLinkedList dll;
    dll.append('r');
    dll.append('a');
    dll.append('d');
    dll.append('a');
    dll.append('r');

    if (dll.isPalindrome())
        cout << "The Doubly Linked List is a palindrome." << endl;
    else
        cout << "The Doubly Linked List is NOT a palindrome." << endl;

    return 0;
}
