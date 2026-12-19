/*
 * bst.c - Binary Search Tree (BST)
 *
 * Rule: for every node, all values in its left subtree are
 * smaller and all values in its right subtree are larger.
 * That makes search/insert O(log n) on a balanced tree
 * (O(n) worst case if insertions arrive already sorted).
 *
 * In-order traversal (left, root, right) visits values in
 * sorted order - a handy way to check the tree is correct.
 *
 * Compile: gcc -std=c11 -Wall -Wextra bst.c -o bst
 * Run:     ./bst
 */

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

static Node *make_node(int value)
{
    Node *node = malloc(sizeof *node);
    if (node == NULL) {
        fprintf(stderr, "Out of memory\n");
        exit(EXIT_FAILURE);
    }
    node->data = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/*
 * Insert `value` and return the (possibly new) root.
 * Duplicates are ignored. Recursive: go left if smaller,
 * right if larger, create the node at the empty spot.
 */
static Node *insert(Node *root, int value)
{
    if (root == NULL) {
        return make_node(value);
    }
    if (value < root->data) {
        root->left = insert(root->left, value);
    } else if (value > root->data) {
        root->right = insert(root->right, value);
    }
    /* value == root->data: already present, do nothing */
    return root;
}

/* Search for `value`. Average O(log n), worst O(n). */
static bool search(const Node *root, int value)
{
    if (root == NULL) {
        return false;
    }
    if (value == root->data) {
        return true;
    }
    return (value < root->data) ? search(root->left, value)
                                : search(root->right, value);
}

/* In-order: left subtree, node, right subtree -> sorted order. */
static void inorder(const Node *root)
{
    if (root == NULL) {
        return;
    }
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

/* Pre-order: node, left, right - shows the tree's shape/root first. */
static void preorder(const Node *root)
{
    if (root == NULL) {
        return;
    }
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

/* Height: number of nodes on the longest root-to-leaf path. */
static int height(const Node *root)
{
    if (root == NULL) {
        return 0;
    }
    int left = height(root->left);
    int right = height(root->right);
    return 1 + ((left > right) ? left : right);
}

/*
 * Free the whole tree (post-order: children before parent,
 * otherwise we would lose the pointers to them).
 */
static void free_tree(Node *root)
{
    if (root == NULL) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int main(void)
{
    /*
     * Inserting these builds roughly:
     *          50
     *        /    \
     *      30      70
     *     /  \    /  \
     *   20   40  60   80
     */
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    int count = (int)(sizeof values / sizeof values[0]);

    Node *root = NULL;
    printf("Inserting:");
    for (int i = 0; i < count; i++) {
        printf(" %d", values[i]);
        root = insert(root, values[i]);
    }
    printf("\n");

    printf("In-order   (sorted): ");
    inorder(root);
    printf("\n");

    printf("Pre-order  (root first): ");
    preorder(root);
    printf("\n");

    printf("Height: %d\n", height(root));
    printf("Search 40: %s\n", search(root, 40) ? "found" : "not found");
    printf("Search 65: %s\n", search(root, 65) ? "found" : "not found");

    /* Duplicate insert should not change the tree. */
    root = insert(root, 40);
    printf("After inserting duplicate 40, in-order: ");
    inorder(root);
    printf("\n");

    free_tree(root);
    printf("Tree freed.\n");

    return 0;
}
