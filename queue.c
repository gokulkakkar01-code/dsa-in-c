/*
 * queue.c - Circular queue (FIFO) using a fixed-size array
 *
 * A queue removes from the front and adds at the rear, like a
 * line at a counter:
 *   enqueue - add at the rear    O(1)
 *   dequeue - remove from front  O(1)
 *
 * "Circular" means the indices wrap around the array with modulo,
 * so freed slots at the start get reused instead of wasted.
 * A separate `count` tells full from empty (front == rear in both).
 *
 * Compile: gcc -std=c11 -Wall -Wextra queue.c -o queue
 * Run:     ./queue
 */

#include <stdbool.h>
#include <stdio.h>

#define QUEUE_CAPACITY 5

typedef struct {
    int items[QUEUE_CAPACITY];
    int front; /* index of the oldest element */
    int rear;  /* index where the next element will go */
    int count; /* number of elements currently stored */
} Queue;

static void queue_init(Queue *q)
{
    q->front = 0;
    q->rear = 0;
    q->count = 0;
}

static bool is_empty(const Queue *q)
{
    return q->count == 0;
}

static bool is_full(const Queue *q)
{
    return q->count == QUEUE_CAPACITY;
}

/* Add to the rear. Returns false if the queue is full. */
static bool enqueue(Queue *q, int value)
{
    if (is_full(q)) {
        return false;
    }
    q->items[q->rear] = value;
    q->rear = (q->rear + 1) % QUEUE_CAPACITY; /* wrap around */
    q->count++;
    return true;
}

/*
 * Remove from the front, storing it in *out.
 * Returns false if the queue is empty.
 */
static bool dequeue(Queue *q, int *out)
{
    if (is_empty(q)) {
        return false;
    }
    *out = q->items[q->front];
    q->front = (q->front + 1) % QUEUE_CAPACITY; /* wrap around */
    q->count--;
    return true;
}

/* Print elements in FIFO order (front first). */
static void print_queue(const Queue *q)
{
    printf("Queue (front -> rear): [");
    for (int i = 0; i < q->count; i++) {
        int idx = (q->front + i) % QUEUE_CAPACITY;
        printf("%d%s", q->items[idx], (i + 1 < q->count) ? ", " : "");
    }
    printf("]  (count=%d)\n", q->count);
}

int main(void)
{
    Queue q;
    queue_init(&q);
    int value;

    printf("Enqueue 10, 20, 30, 40, 50 (fills the queue):\n");
    for (int v = 10; v <= 50; v += 10) {
        enqueue(&q, v);
    }
    print_queue(&q);

    printf("Enqueue 60 into a full queue: %s\n",
           enqueue(&q, 60) ? "added" : "rejected (full)");

    dequeue(&q, &value);
    printf("Dequeued %d\n", value);
    dequeue(&q, &value);
    printf("Dequeued %d\n", value);
    print_queue(&q);

    /* These reuse the two freed slots at the start of the array. */
    printf("Enqueue 60, 70 (wraps around the array):\n");
    enqueue(&q, 60);
    enqueue(&q, 70);
    print_queue(&q);

    printf("Draining the queue: ");
    while (dequeue(&q, &value)) {
        printf("%d ", value);
    }
    printf("\nQueue is now %s.\n", is_empty(&q) ? "empty" : "not empty");

    return 0;
}
