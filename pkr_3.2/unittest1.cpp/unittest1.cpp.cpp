#include "pch.h"
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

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
        while (temp->next != nullptr) temp = temp->next;
        temp->next = newNode;
    }
}

int duplicateByValue(Node* head, int targetValue) {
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

void clearList(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    head = nullptr;
}

namespace UnitTest32
{
    TEST_CLASS(UnitTest32)
    {
    public:

        TEST_METHOD(TestDuplicateSuccess)
        {
            Node* head = nullptr;
            appendNode(head, 10);
            appendNode(head, 20);
            appendNode(head, 30);

            int result = duplicateByValue(head, 20);

            Assert::AreEqual(1, result);
            Assert::IsNotNull(head->next->next);
            Assert::AreEqual(20, head->next->next->data); 

            clearList(head);
        }

        TEST_METHOD(TestNoValueFound)
        {
            Node* head = nullptr;
            appendNode(head, 10);

            int result = duplicateByValue(head, 99);

            Assert::AreEqual(0, result);

            clearList(head);
        }
    };
}