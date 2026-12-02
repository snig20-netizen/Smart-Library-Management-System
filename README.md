# Smart-Library-Management-System
To avoid rush and mis-management in the library I have created a digital solution for managing library using DSA concepts such as searching, sorting, BST and linked list.
## Features

- Add books (IDs start from 101 and are given automatically)
- Display all books
- Display books sorted by ID
- Search a book by ID or by title
- Sort books by title
- Issue and return books
- Add 3 sample books for a quick demo
  ## How It Works

1. Adding a book puts it at the end of the **linked list** and its ID into the **BST**.
2. Each BST node points to its book in the linked list, so searching by ID is fast.
3. Issue and return find the book through the BST and change its `issued` value.
4. Sorting copies the book addresses into an array and bubble sorts it, so the list and BST stay unchanged.
## Menu

```
1. Add a book
2. Display all books
3. Display books sorted by ID (BST)
4. Search by ID (BST)
5. Search by title (Linear search)
6. Sort by title (Bubble sort)
7. Issue a book
8. Return a book
9. Add 3 sample books
0. Exit
