#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

void insertAtPosition(struct Node** head, int val, int pos) {
    if (pos < 1) {
        printf("Invalid position! Position must be >= 1.\n");
        return;
    }

    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    newNode->data = val;

    // Case 1: Insert at the beginning (position 1)
    if (pos == 1) {
        newNode->next = *head;
        *head = newNode;
        return;
    }

    // Case 2: Traverse to the node just BEFORE the desired position (pos - 1)
    struct Node* tempNode = *head;
    for (int i = 1; i < pos - 1 && tempNode != NULL; i++) {
        tempNode = tempNode->next;
    }

    // If tempNode is NULL, the position is beyond the current list length
    if (tempNode == NULL) {
        printf("Position %d is out of bounds!\n", pos);
        free(newNode); // Avoid memory leak
        return;
    }

    // Rewire pointers: connect newNode first, then link tempNode to it
    newNode->next = tempNode->next;
    tempNode->next = newNode;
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

    insertAtPosition(&head, 10, 1); // 10 -> NULL
    insertAtPosition(&head, 30, 2); // 10 -> 30 -> NULL
    insertAtPosition(&head, 20, 2); // 10 -> 20 -> 30 -> NULL (middle)
    insertAtPosition(&head, 5, 1);  // 5 -> 10 -> 20 -> 30 -> NULL (beginning)
    insertAtPosition(&head, 99, 10); // Out of bounds

    printList(head);

    freeList(&head);
    return 0;
}