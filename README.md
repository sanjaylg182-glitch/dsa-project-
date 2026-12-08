# Book Recommendation and Search System

## 1. Project Overview

The **Book Recommendation and Search System** is a menu-driven C++ application that allows users to add, display, search, and find books by category.

The project demonstrates four important Data Structures and Algorithms (DSA) concepts:

- **Linked List** – Stores book records.
- **Binary Search Tree (BST)** – Organizes books by category.
- **Binary Search** – Searches books using their ID or title.
- **Sorting** – Sorts books by ID and title.

## 2. Features

1. Add new books with ID, title, author, category, and publication year.
2. Display all books in sorted order by title.
3. Search for books using their ID or title.
4. Recommend books based on category.
5. Prevent duplicate book IDs.
6. Manage dynamically allocated memory.

## 3. Data Structures and Algorithms Used

### A. Linked List

A singly linked list stores all book records.

Each node contains:
- Book ID
- Book title
- Author name
- Category
- Publication year
- Pointer to the next book

### B. Binary Search Tree (BST)

A BST organizes books according to their categories.

- Each node represents a category.
- Each category node stores pointers to its books.
- Left child contains alphabetically smaller categories.
- Right child contains alphabetically greater categories.

### C. Binary Search

Binary search is used to find books efficiently.

Two searching options are available:
- Search by Book ID.
- Search by Book Title.

The search indexes are sorted before binary search is performed.

### D. Sorting

The program maintains two sorted indexes:

- **ID Index:** Books sorted by their IDs.
- **Title Index:** Books sorted alphabetically by title.

These indexes make searching and displaying books easier.

## 4. Technologies Used

- Programming Language: C++
- Compiler: GCC (g++)
- Standard: C++11
- IDE: Geany / Visual Studio Code / Any C++ IDE

## 5. Header Files

| Header | Purpose |
|---|---|
| `<iostream>` | Input and output |
| `<string>` | String handling |
| `<vector>` | Dynamic arrays for indexes and category books |
| `<algorithm>` | Sorting using `sort()` |

## 6. How to Compile and Run

### Linux

Compile the program:

```bash
g++ -std=c++11 -Wall -Wextra main.cpp -o book_system
```

Run the program:

```bash
./book_system
```

### Windows

Compile using a C++ compiler such as MinGW:

```bash
g++ -std=c++11 main.cpp -o book_system.exe
```

Run:

```bash
book_system.exe
```

## 7. Main Menu

The application provides the following options:

```text
========== BOOK RECOMMENDATION SYSTEM ==========

1. Add Book
2. Display All Books
3. Search Book
4. Recommend by Category
5. Exit

Enter your choice:
```

## 8. Time Complexity

| Operation | Average / Typical Complexity |
|---|---:|
| Insert into Linked List | O(1) |
| Search Category in BST | O(log n) for a balanced tree |
| Search Book by ID | O(log n) |
| Search Book by Title | O(log n) |
| Sort Book Indexes | O(n log n) |
| Display All Books | O(n) |

**Note:** A normal BST is not self-balancing. Its worst-case search and insertion complexity can be O(n). Rebuilding and sorting the indexes after adding a book takes O(n log n).

## 9. Memory Management

The program uses dynamic memory allocation with `new` to create book and category nodes.

Memory is released using `delete` when the program exits.

- The linked list owns the book records.
- The BST and search indexes store pointers to existing book records.
- The BST is deleted before the linked-list book records.

## 10. Limitations

- Book records are stored in memory only.
- All records are lost when the program exits.
- Searching is case-sensitive.
- The BST is not self-balancing.
- Only exact book-title searching is supported.

## 11. Future Improvements

- Add file handling to save books permanently.
- Implement case-insensitive searching.
- Add recommendations based on multiple criteria.
- Use a self-balancing BST for better worst-case performance.
- Add book deletion and updating features.

## 12. Conclusion

The Book Recommendation and Search System demonstrates how linked lists, binary search trees, searching, and sorting can work together in a practical C++ application.

It provides hands-on experience with pointers, dynamic memory allocation, tree traversal, sorting algorithms, and efficient searching.
