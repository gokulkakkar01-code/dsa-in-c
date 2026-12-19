/*
 * stack.c - Stack (LIFO) using a fixed-size array
 *
 * A stack only allows access to the top element:
 *   push - add to the top        O(1)
 *   pop  - remove from the top   O(1)
 *   peek - look at the top       O(1)
 *
 * Demo: checking whether parentheses/brackets are balanced,
 * a classic stack application.
 *
 * Compile: gcc -std=c11 -Wall -Wextra stack.c -o stack
 * Run:     ./stack
 */

#include <stdbool.h>
#include <stdio.h>

#define STACK_CAPACITY 100

typedef struct {
    char items[STACK_CAPACITY];
    int top; /* index of the top element; -1 means empty */
} Stack;

static void stack_init(Stack *s)
{
    s->top = -1;
}

static bool is_empty(const Stack *s)
{
    return s->top == -1;
}

static bool is_full(const Stack *s)
{
    return s->top == STACK_CAPACITY - 1;
}

/* Returns false if the stack is full (overflow). */
static bool push(Stack *s, char value)
{
    if (is_full(s)) {
        return false;
    }
    s->items[++s->top] = value;
    return true;
}

/* Removes and returns the top element, or '\0' if empty (underflow). */
static char pop(Stack *s)
{
    if (is_empty(s)) {
        return '\0';
    }
    return s->items[s->top--];
}

/* Returns the top element without removing it, or '\0' if empty. */
static char peek(const Stack *s)
{
    if (is_empty(s)) {
        return '\0';
    }
    return s->items[s->top];
}

/* Does `close` match the opening bracket `open`? */
static bool matches(char open, char close)
{
    return (open == '(' && close == ')') ||
           (open == '[' && close == ']') ||
           (open == '{' && close == '}');
}

/*
 * Balanced-parentheses check:
 * push every opening bracket; on a closing bracket, the top of
 * the stack must be its matching opener. Balanced iff we never
 * mismatch and the stack is empty at the end.
 */
static bool is_balanced(const char *expr)
{
    Stack s;
    stack_init(&s);

    for (int i = 0; expr[i] != '\0'; i++) {
        char c = expr[i];
        if (c == '(' || c == '[' || c == '{') {
            if (!push(&s, c)) {
                return false; /* expression too deeply nested */
            }
        } else if (c == ')' || c == ']' || c == '}') {
            if (is_empty(&s) || !matches(pop(&s), c)) {
                return false;
            }
        }
        /* other characters are ignored */
    }
    return is_empty(&s);
}

int main(void)
{
    /* Basic push / peek / pop demo. */
    Stack s;
    stack_init(&s);
    push(&s, 'a');
    push(&s, 'b');
    push(&s, 'c');
    printf("Pushed a, b, c. Top (peek): %c\n", peek(&s));
    /* Pop one at a time: argument evaluation order in a single
       printf call is unspecified, so pop(&s) three times in one
       call could print in the wrong order. */
    printf("Popping:");
    while (!is_empty(&s)) {
        printf(" %c", pop(&s));
    }
    printf("\n");
    printf("Stack is now %s.\n\n", is_empty(&s) ? "empty" : "not empty");

    /* Balanced-parentheses demo. */
    const char *tests[] = {
        "{[()]}",     /* balanced */
        "((a + b) * c)", /* balanced */
        "{[(])}",     /* not balanced - wrong order */
        "((()",       /* not balanced - unclosed */
        "())",        /* not balanced - extra closing */
        "no brackets here", /* balanced */
    };
    int count = (int)(sizeof tests / sizeof tests[0]);

    for (int i = 0; i < count; i++) {
        printf("\"%s\" -> %s\n", tests[i],
               is_balanced(tests[i]) ? "balanced" : "NOT balanced");
    }

    return 0;
}
