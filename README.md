# Book Recommendation and Search System

## 1. Project Overview

The **Book Recommendation and Search System** is a menu-driven application developed using C++. It allows users to add books, display books, search by ID or title, and get book recommendations based on categories.

The project demonstrates four important Data Structures and Algorithms (DSA) concepts:

1. **Linked List** – Stores book records.
2. **Binary Search Tree (BST)** – Organizes books by category.
3. **Searching** – Uses Binary Search to find books by ID and title.
4. **Sorting** – Sorts books by ID and title.

## 2. Features

- Add new books with ID, title, author, category, and publication year.
- Display all books in alphabetical order by title.
- Search for books using their unique ID.
- Search for books using their title.
- Display all books with the same title.
- Recommend books based on category.
- Prevent duplicate book IDs.
- Handle duplicate titles without losing book records.
- Match category and title searches without considering letter case.
- Validate user input.
- Manage dynamically allocated memory.

## 3. Data Structures Used

### A. Singly Linked List

The linked list stores all actual book records.

Each node contains:

- Book ID
- Title
- Author
- Category
- Publication year
- Pointer to the next book

The `head` pointer stores the address of the first book.

New books are inserted at the beginning of the linked list.

### B. Binary Search Tree (BST)

The BST organizes books according to their categories.

Each BST node contains:

- Category key
- Original category name
- Vector of pointers to books in that category
- Left child pointer
- Right child pointer

Categories are compared without considering letter case.

For example, `Science`, `science`, and `SCIENCE` are treated as the same category.

### C. Binary Search

Binary Search is used to find books efficiently through sorted indexes.

Two searching operations are supported:

- **Search by ID:** Searches the ID-sorted index.
- **Search by Title:** Searches the title-sorted index.

Title searching is case-insensitive and displays all books with the matching title.

### D. Sorting

The program maintains two separate sorted indexes:

| Index | Sorting method |
|---|---|
| ID Index | Ascending order by Book ID |
| Title Index | Alphabetical order by title |

When two books have the same title, their IDs are used as a tie-breaker.

The indexes contain pointers to existing book records rather than duplicate book objects.

## 4. How the System Works

### Adding a Book

1. Accept book details from the user.
2. Validate the Book ID and prevent duplicate IDs.
3. Validate the title, author, category, and publication year.
4. Create a new book using dynamic memory allocation.
5. Insert the book into the linked list.
6. Find or create its category in the BST.
7. Store the book pointer in the category node.
8. Rebuild the sorted ID and title indexes.

### Displaying Books

The program traverses the title index and displays all books in alphabetical order.

### Searching Books

The user can select either ID-based searching or title-based searching.

Binary Search operates on the corresponding sorted vector.

### Recommending Books

The program searches the category BST for the requested category and displays all books stored in its vector.

## 5. Technologies Used

| Technology | Purpose |
|---|---|
| Programming Language | C++ |
| Compiler | GCC (g++) |
| Language Standard | C++11 |
| IDE | Geany / Visual Studio Code / Any C++ IDE |
| Operating System | Linux / Windows |

## 6. Header Files

| Header File | Purpose |
|---|---|
| `<iostream>` | Input and output operations |
| `<string>` | String handling |
| `<vector>` | Dynamic arrays for indexes and category books |
| `<algorithm>` | Sorting and string transformations |
| `<cctype>` | Character conversion |
| `<sstream>` | Validating integer input |

## 7. Compilation and Execution

### Linux

Compile the program:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o book_system
```

Run the program:

```bash
./book_system
```

### Windows

Compile using MinGW:

```bash
g++ -std=c++11 main.cpp -o book_system.exe
```

Run:

```bash
book_system.exe
```

## 8. Main Menu

The application provides the following menu:

```text
====================================
   BOOK RECOMMENDATION SYSTEM
====================================

========== MAIN MENU ==========
1. Add Book
2. Display All Books
3. Search Book
4. Recommend by Category
5. Exit

Enter your choice:
```

## 9. Time Complexity Analysis

Let:

- `n` = Total number of books.
- `c` = Total number of categories.
- `h` = Height of the BST.
- `m` = Number of books in the selected category.
- `k` = Number of books with the searched title.

| Operation | Time Complexity |
|---|---|
| Insert into Linked List | O(1) |
| Search Category in BST | O(h) |
| Insert Category into BST | O(h) |
| Sort ID and Title Indexes | O(n log n) |
| Binary Search by ID | O(log n) |
| Binary Search by Title | O(log n) |
| Display All Books | O(n) |
| Recommend by Category | O(h + m) |
| Memory Cleanup | O(n + c) |

**Note:** The BST is not self-balancing. Its height is O(log c) when reasonably balanced, but can reach O(c) in the worst case.

Adding a book also rebuilds both sorted indexes, which takes O(n log n) time.

## 10. Memory Management

The program uses dynamic memory allocation through `new` to create book and category nodes.

Memory is released when the program exits.

- The linked list owns the actual Book objects.
- The BST stores non-owning pointers to books.
- The sorted indexes also store non-owning pointers.
- The BST nodes are deleted using `freeTree()`.
- The actual book records are deleted using `freeBooks()`.

This prevents duplicate ownership and avoids deleting the same book object multiple times.

## 11. Limitations

- Book records are stored in RAM only.
- All records are lost when the program exits.
- The BST is not self-balancing.
- Searching supports exact title matches rather than partial-title matches.
- Book IDs must be unique and positive.
- Publication years must be positive integers.

## 12. Future Improvements

- Add file handling or database support for permanent storage.
- Implement book deletion and updating.
- Add partial-title searching.
- Use an AVL Tree or Red-Black Tree for balanced category searching.
- Improve the recommendation system using author, ratings, or multiple categories.
- Add a graphical user interface.

## 13. Conclusion

The Book Recommendation and Search System demonstrates the practical application of four important DSA concepts: Linked List, Binary Search Tree, Searching, and Sorting.

It provides hands-on experience with pointers, dynamic memory allocation, recursion, tree operations, sorting algorithms, and binary search.

The project shows how multiple data structures and algorithms can work together to build an organized and efficient book management application.
