#include <stdlib.h>
#include "queue.h"

void push_queue(Queue *q, int value) {
    if (q == NULL) return;
    Node *new_node = (Node *)malloc(sizeof(Node));
    if (new_node == NULL) return;

    new_node->data = value;
    new_node->next = NULL;

    if (q->head == NULL) {
        q->head = new_node;
        q->tail = new_node;
    } else {
        q->tail->next = new_node;
        q->tail = new_node;
    }
}

int pop_queue(Queue *q) {
    if (q == NULL || q->head == NULL) return 0;

    Node *temp = q->head;
    int value = temp->data;
    q->head = q->head->next;

    if (q->head == NULL) {
        q->tail = NULL;
    }

    free(temp);
    return value;
}