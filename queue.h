#ifndef QUEUE_H
#define QUEUE_H


typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
} Queue;

void push_queue(Queue *q, int value);
int pop_queue(Queue *q);

#endif