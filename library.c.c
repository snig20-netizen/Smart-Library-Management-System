/*
 * Smart Library Management System (shortest simple C version)
 * Linked List -> stores books      | BST -> finds a book by ID
 * Searching   -> BST + linear      | Sorting -> bubble sort by title
 * Compile: gcc library.c -o library
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {                    /* linked list node */
    int id;
    char title[50];
    int issued;                  /* 1 = issued, 0 = available */
    struct Book *next;
};

struct Node {                    /* BST node */
    struct Book *book;           /* points to a book in the linked list */
    struct Node *left, *right;
};

struct Book *head = NULL;
struct Node *root = NULL;
int nextId = 101, total = 0;

void printBook(struct Book *b) {
    printf("%d  %s  (%s)\n", b->id, b->title, b->issued ? "Issued" : "Available");
}

/* ---------- BST ---------- */

struct Node *insertBST(struct Node *node, struct Book *b) {
    if (node == NULL) {
        node = (struct Node *)malloc(sizeof(struct Node));
        node->book = b;
        node->left = node->right = NULL;
    } else if (b->id < node->book->id)
        node->left = insertBST(node->left, b);
    else
        node->right = insertBST(node->right, b);
    return node;
}

struct Book *searchBST(struct Node *node, int id) {
    if (node == NULL) return NULL;
    if (id == node->book->id) return node->book;
    if (id < node->book->id) return searchBST(node->left, id);
    return searchBST(node->right, id);
}

void inorder(struct Node *node) {            /* prints books sorted by ID */
    if (node == NULL) return;
    inorder(node->left);
    printBook(node->book);
    inorder(node->right);
}

/* ---------- Library functions ---------- */

void addBook(char *title) {
    struct Book *b = (struct Book *)malloc(sizeof(struct Book));
    struct Book *t = head;
    b->id = nextId++;
    strcpy(b->title, title);
    b->issued = 0;
    b->next = NULL;
    if (head == NULL) head = b;
    else {
        while (t->next != NULL) t = t->next;   /* go to the last book */
        t->next = b;
    }
    root = insertBST(root, b);
    total++;
    printf("Book added with ID %d\n", b->id);
}

void searchById() {
    int id;
    struct Book *b;
    printf("Enter book ID: ");
    scanf("%d", &id);
    b = searchBST(root, id);
    if (b == NULL) printf("Book not found.\n");
    else printBook(b);
}

void searchByTitle() {                       /* linear search */
    char word[50];
    struct Book *t;
    printf("Enter title (or part of it): ");
    scanf(" %[^\n]", word);
    for (t = head; t != NULL; t = t->next)
        if (strstr(t->title, word) != NULL) printBook(t);
}

void sortByTitle() {                         /* bubble sort */
    struct Book **arr = (struct Book **)malloc(total * sizeof(struct Book *));
    struct Book *t;
    int i, j, n = 0;
    for (t = head; t != NULL; t = t->next) arr[n++] = t;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - i - 1; j++)
            if (strcmp(arr[j]->title, arr[j + 1]->title) > 0) {
                t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
            }
    for (i = 0; i < n; i++) printBook(arr[i]);
    free(arr);
}

void issueOrReturn(int status) {             /* status 1 = issue, 0 = return */
    int id;
    struct Book *b;
    printf("Enter book ID: ");
    scanf("%d", &id);
    b = searchBST(root, id);
    if (b == NULL) printf("Book not found.\n");
    else if (b->issued == status) printf("No change: book is already %s.\n", status ? "issued" : "available");
    else { b->issued = status; printf("Done.\n"); }
}

/* ---------- Main ---------- */

int main() {
    int choice;
    char title[50];
    struct Book *t;

    do {
        printf("\n1.Add  2.Display all  3.Sorted by ID (BST)  4.Search by ID (BST)\n");
        printf("5.Search by title  6.Sort by title  7.Issue  8.Return  9.Sample books  0.Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1: printf("Enter title: "); scanf(" %[^\n]", title); addBook(title); break;
            case 2: for (t = head; t != NULL; t = t->next) printBook(t); break;
            case 3: inorder(root); break;
            case 4: searchById(); break;
            case 5: searchByTitle(); break;
            case 6: sortByTitle(); break;
            case 7: issueOrReturn(1); break;
            case 8: issueOrReturn(0); break;
            case 9: addBook("Data Structures Using C"); addBook("Clean Code"); addBook("Let Us C"); break;
        }
    } while (choice != 0);

    return 0;
}
