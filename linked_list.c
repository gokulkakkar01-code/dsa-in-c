/*
 * linked_list.c - Singly linked list
 *
 * Demonstrates insert (head, tail, position), delete by value,
 * search, traversal, and freeing all allocated memory.
 *
 * Unlike an array, a linked list grows one node at a time and
 * insertion/deletion at a known position needs no shifting -
 * but reaching the i-th element means walking from the head.
 *
 * Compile: gcc -std=c11 -Wall -Wextra linked_list.c -o linked_list
 * Run:     ./linked_list
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

/* Create a node on the heap. Exits with a message if malloc fails. */
static Node *make_node(int value)
{
    Node *node = malloc(sizeof *node);
    if (node == NULL) {
        fprintf(stderr, "Out of memory\n");
        exit(EXIT_FAILURE);
    }
    node->data = value;
    node->next = NULL;
    return node;
}

/* Insert at the head. O(1) */
static void insert_head(Node **head, int value)
{
    Node *node = make_node(value);
    node->next = *head;
    *head = node;
}

/* Insert at the tail. O(n) - we walk to the last node. */
static void insert_tail(Node **head, int value)
{
    Node *node = make_node(value);
    if (*head == NULL) {
        *head = node;
        return;
    }
    Node *cur = *head;
    while (cur->next != NULL) {
        cur = cur->next;
    }
    cur->next = node;
}

/*
 * Insert so the new node ends up at `position` (0-based).
 * If position is past the end, the node is appended.
 */
static void insert_at(Node **head, int position, int value)
{
    if (position <= 0 || *head == NULL) {
        insert_head(head, value);
        return;
    }
    Node *cur = *head;
    for (int i = 0; i + 1 < position && cur->next != NULL; i++) {
        cur = cur->next;
    }
    Node *node = make_node(value);
    node->next = cur->next;
    cur->next = node;
}

/* Delete the first node holding `value`. Returns 1 if deleted, else 0. */
static int delete_value(Node **head, int value)
{
    Node *cur = *head;
    Node *prev = NULL;

    while (cur != NULL && cur->data != value) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) {
        return 0; /* not found */
    }
    if (prev == NULL) {
        *head = cur->next; /* deleting the head */
    } else {
        prev->next = cur->next;
    }
    free(cur);
    return 1;
}

/* Search for `value`. Returns its index, or -1. O(n) */
static int search(const Node *head, int value)
{
    int index = 0;
    for (const Node *cur = head; cur != NULL; cur = cur->next, index++) {
        if (cur->data == value) {
            return index;
        }
    }
    return -1;
}

static void print_list(const Node *head)
{
    for (const Node *cur = head; cur != NULL; cur = cur->next) {
        printf("%d -> ", cur->data);
    }
    printf("NULL\n");
}

/* Free every node - always pair malloc with free. */
static void free_list(Node **head)
{
    Node *cur = *head;
    while (cur != NULL) {
        Node *next = cur->next; /* save next before freeing */
        free(cur);
        cur = next;
    }
    *head = NULL;
}

int main(void)
{
    Node *head = NULL;

    insert_tail(&head, 10);
    insert_tail(&head, 20);
    insert_tail(&head, 40);
    printf("After inserting 10, 20, 40 at tail: ");
    print_list(head);

    insert_head(&head, 5);
    printf("After inserting 5 at head:          ");
    print_list(head);

    insert_at(&head, 3, 30);
    printf("After inserting 30 at position 3:   ");
    print_list(head);

    printf("Search for 30: index %d\n", search(head, 30));
    printf("Search for 99: index %d (not found)\n", search(head, 99));

    if (delete_value(&head, 5)) {
        printf("After deleting 5:                   ");
        print_list(head);
    }
    if (delete_value(&head, 40)) {
        printf("After deleting 40:                  ");
        print_list(head);
    }
    printf("Deleting 99 again: %s\n",
           delete_value(&head, 99) ? "deleted" : "not in list");

    free_list(&head);
    printf("List freed. Head is now %s.\n", (head == NULL) ? "NULL" : "not NULL");

    return 0;
}
