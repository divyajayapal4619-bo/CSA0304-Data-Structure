#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 50
#define MAX_CHILDREN 20
#define MAX_STACK 1000

typedef enum {
    FILE_NODE,
    DIRECTORY_NODE
} NodeType;

typedef struct Node {
    char name[MAX_NAME];
    NodeType type;
    long long size;

    struct Node *children[MAX_CHILDREN];
    int childCount;
} Node;

/* Create File */
Node* createFile(const char *name, long long size) {
    Node *file = (Node *)malloc(sizeof(Node));

    strcpy(file->name, name);
    file->type = FILE_NODE;
    file->size = size;
    file->childCount = 0;

    return file;
}

/* Create Directory */
Node* createDirectory(const char *name) {
    Node *directory = (Node *)malloc(sizeof(Node));

    strcpy(directory->name, name);
    directory->type = DIRECTORY_NODE;
    directory->size = 0;
    directory->childCount = 0;

    return directory;
}

/* Add File or Directory */
void addChild(Node *parent, Node *child) {
    if (parent->childCount < MAX_CHILDREN) {
        parent->children[parent->childCount] = child;
        parent->childCount++;
    }
}

/* Recursive Directory Size Calculation */
long long calculateSizeRecursive(Node *node) {

    if (node == NULL)
        return 0;

    if (node->type == FILE_NODE)
        return node->size;

    long long total = 0;

    for (int i = 0; i < node->childCount; i++) {
        total += calculateSizeRecursive(node->children[i]);
    }

    return total;
}

/* Explicit Stack */
typedef struct {
    Node *items[MAX_STACK];
    int top;
} Stack;

/* Initialize Stack */
void initStack(Stack *stack) {
    stack->top = -1;
}

/* Check Stack Empty */
int isEmpty(Stack *stack) {
    return stack->top == -1;
}

/* Push */
void push(Stack *stack, Node *node) {
    if (stack->top < MAX_STACK - 1) {
        stack->items[++stack->top] = node;
    }
}

/* Pop */
Node* pop(Stack *stack) {
    if (isEmpty(stack))
        return NULL;

    return stack->items[stack->top--];
}

/* Iterative Directory Size Calculation */
long long calculateSizeIterative(Node *root) {

    if (root == NULL)
        return 0;

    Stack stack;
    initStack(&stack);

    long long total = 0;

    push(&stack, root);

    while (!isEmpty(&stack)) {

        Node *current = pop(&stack);

        if (current->type == FILE_NODE) {
            total += current->size;
        }
        else {
            for (int i = 0; i < current->childCount; i++) {
                push(&stack, current->children[i]);
            }
        }
    }

    return total;
}

/* Free Tree Memory */
void freeTree(Node *node) {

    if (node == NULL)
        return;

    for (int i = 0; i < node->childCount; i++) {
        freeTree(node->children[i]);
    }

    free(node);
}

/* Main Function */
int main() {

    /* Root Directory */
    Node *root = createDirectory("Root");

    /* Root Files */
    Node *file1 = createFile("file1.txt", 100);
    Node *file2 = createFile("file2.txt", 200);

    /* Documents Directory */
    Node *documents = createDirectory("Documents");

    Node *report = createFile("report.pdf", 500);

    /* Notes Directory */
    Node *notes = createDirectory("Notes");

    Node *notesFile = createFile("notes.txt", 300);
    Node *summary = createFile("summary.doc", 400);

    /* Images Directory */
    Node *images = createDirectory("Images");

    Node *photo1 = createFile("photo1.jpg", 700);
    Node *photo2 = createFile("photo2.jpg", 800);

    /* Build Directory Tree */

    addChild(root, file1);
    addChild(root, file2);
    addChild(root, documents);
    addChild(root, images);

    addChild(documents, report);
    addChild(documents, notes);

    addChild(notes, notesFile);
    addChild(notes, summary);

    addChild(images, photo1);
    addChild(images, photo2);

    /* Calculate Directory Size */

    long long recursiveResult =
        calculateSizeRecursive(root);

    long long iterativeResult =
        calculateSizeIterative(root);

    /* Display Results */

    printf("\n====================================\n");
    printf("     DIRECTORY SIZE CALCULATION\n");
    printf("====================================\n");

    printf("Recursive Result : %lld KB\n", recursiveResult);
    printf("Iterative Result : %lld KB\n", iterativeResult);

    if (recursiveResult == iterativeResult) {
        printf("Result Verification : PASSED\n");
    }
    else {
        printf("Result Verification : FAILED\n");
    }

    printf("====================================\n");

    /* Free Allocated Memory */
    freeTree(root);

    return 0;
}
