#include <iostream>

using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;
    return newNode;
}

void appendNode(Node*& head, int value) {
    Node* newNode = createNode(value);
    if (head == nullptr) {
        head = newNode;
    }
    else {
        Node* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void printList(const Node* head) {
    if (head == nullptr) {
        cout << "Список порожній." << endl;
        return;
    }
    const Node* temp = head;
    while (temp != nullptr) {
        cout << temp->data << " -> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

int duplicateElements(Node* head, int targetValue) {
    int count = 0;
    Node* curr = head;

    while (curr != nullptr) {
        if (curr->data == targetValue) {
            Node* newNode = createNode(curr->data);

            newNode->next = curr->next;
            curr->next = newNode;

            curr = newNode->next;
            count++;
        }
        else {
            curr = curr->next;
        }
    }
    return count;
}

void clearMemory(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {

    setlocale(LC_ALL, "Ukrainian");

    Node* listHead = nullptr;
    int n, val, target;

    cout << "Введіть кількість елементів для формування списку: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Введіть значення " << i + 1 << ": ";
        cin >> val;
        appendNode(listHead, val);
    }

    cout << "\nСформований список:" << endl;
    printList(listHead);

    cout << "\nВведіть значення для дублювання: ";
    cin >> target;

    int resultsCount = duplicateElements(listHead, target);

    cout << "Виконано дублювань: " << resultsCount << endl;
    cout << "Список після змін:" << endl;
    printList(listHead);

    clearMemory(listHead);
    return 0;
}