#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

void addLast(struct Node** head, int val) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    newNode->data = val;
    newNode->next = NULL;

    // If the list is empty, the new node becomes the head
    if (*head == NULL) {
        *head = newNode;
    } else {
        // Traverse to the end using a temporary pointer
        struct Node* tempNode = *head;
        while (tempNode->next != NULL) {
            tempNode = tempNode->next;
        }
        tempNode->next = newNode;
    }
}

void printList(struct Node* head) {
    struct Node* tempNode = head;
    while (tempNode != NULL) {
        printf("%d -> ", tempNode->data);
        tempNode = tempNode->next;
    }
    printf("NULL\n");
}

void freeList(struct Node** head) {
    struct Node* tempNode;
    while (*head != NULL) {
        tempNode = *head;
        *head = (*head)->next;
        free(tempNode);
    }
}

int main() {
    struct Node* head = NULL;

    addLast(&head, 10);
    addLast(&head, 20);
    addLast(&head, 30);

    printList(head); // Output: 10 -> 20 -> 30 -> NULL

    freeList(&head);
    return 0;
}