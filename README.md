# 📚 Book Recommendation & Search System

A **console-based Book Recommendation and Search System** developed in C++ using fundamental Data Structures and Algorithms (DSA).

The project demonstrates how multiple data structures can work together to store, organize, search, and recommend books efficiently.

## 📌 Project Overview

The Book Recommendation & Search System allows users to maintain a collection of books and perform various operations, including adding new books, displaying all available books, searching by book ID or title, and recommending books based on their categories.

The project combines three important DSA concepts:

- **Singly Linked List:** Stores book records dynamically.
- **Binary Search Tree (BST):** Organizes books according to their categories.
- **Binary Search:** Enables efficient searching using sorted indexes.

Instead of maintaining multiple copies of book records, the system uses pointers to connect different data structures to the same book objects.

## ✨ Features

1. **Add a Book**
   - Add a new book with its ID, title, author, category, and publication year.
   - Ensures book IDs are positive and unique.
   - Prevents empty titles, author names, and categories.

2. **Display All Books**
   - Displays all stored books.
   - Automatically sorts books alphabetically by title.

3. **Search Books**
   - Search using a unique book ID.
   - Search using an exact book title.
   - Uses Binary Search for efficient retrieval.
   - Supports case-insensitive title searching.

4. **Category-Based Recommendations**
   - Organizes categories using a Binary Search Tree.
   - Retrieves all books belonging to a selected category.
   - Supports case-insensitive category searching.

5. **Memory Management**
   - Uses dynamic memory allocation.
   - Releases allocated memory when the program exits.
   - Prevents unnecessary duplication of book records.

## 🧠 Data Structures Used

### 1. Singly Linked List

The linked list acts as the primary storage structure for all book records.

Each node contains:

- Book ID
- Book title
- Author name
- Category
- Publication year
- Pointer to the next book

New books are inserted at the beginning of the linked list.

**Purpose:** Dynamic storage and traversal of book records.

### 2. Binary Search Tree (BST)

A separate BST maintains the different book categories.

Each category node contains:

- Category name
- Vector of pointers to books belonging to that category
- Pointer to the left child
- Pointer to the right child

Categories are organized alphabetically:

- Smaller category names are inserted into the left subtree.
- Larger category names are inserted into the right subtree.
- Existing categories are reused instead of creating duplicates.

**Purpose:** Efficient category searching and organization.

### 3. Binary Search

Two sorted vectors are maintained for searching:

| Index | Sorting criteria |
|---|---|
| `idIndex` | Book ID (ascending) |
| `titleIndex` | Book title (alphabetical) |

Both vectors contain pointers to existing Book objects rather than duplicate records.

**Purpose:** Efficient book searching and alphabetical display.

## ⚙️ How the System Works

The system follows this general execution flow:

1. The program starts and displays the main menu.
2. The user selects an operation.
3. If a book is added:
   - The program validates the book ID.
   - A new Book object is dynamically allocated.
   - The book is inserted into the linked list.
   - Its category is inserted or located in the BST.
   - Its pointer is added to the category's book vector.
   - Both binary search indexes are rebuilt and sorted.
4. If the user searches for a book, the appropriate sorted index is searched using Binary Search.
5. If the user requests recommendations, the BST is searched for the specified category.
6. The program continues until the user selects Exit.
7. Dynamically allocated memory is released before termination.

## 🛠️ Technologies Used

- **Programming Language:** C++
- **Standard:** C++11 or later
- **Compiler:** GCC (g++)
- **Development Environment:** Linux / Windows / macOS

### C++ Standard Libraries

| Header | Purpose |
|---|---|
| `<iostream>` | Input and output |
| `<string>` | String handling |
| `<vector>` | Dynamic arrays |
| `<algorithm>` | Sorting and transformations |
| `<cctype>` | Character conversion |
| `<limits>` | Input buffer management |

## 🚀 Installation and Execution

### Step 1: Clone the repository

```bash
git clone <repository-url>
```

### Step 2: Navigate to the project directory

```bash
cd Book-Recommendation-System
```

### Step 3: Compile the program

```bash
g++ -std=c++11 -Wall -Wextra main.cpp -o book_system
```

### Step 4: Run the program

On Linux:

```bash
./book_system
```

On Windows:

```bash
book_system.exe
```

## 📋 Main Menu

The program provides the following menu:

```text
=============================================
       BOOK RECOMMENDATION & SEARCH SYSTEM
=============================================

--------------- MAIN MENU ----------------
1. Add a book
2. Display all books (sorted by title)
3. Search a book (Binary Search)
4. Recommend books by category (BST)
5. Exit
------------------------------------------

Enter your choice:
```

## 📊 Time Complexity Analysis

Let `n` represent the total number of books and `h` represent the height of the category BST.

| Operation | Time Complexity |
|---|---|
| Insert book into linked list | O(1) |
| Check duplicate book ID | O(n) |
| Insert category into BST | O(h) |
| Search category in BST | O(h) |
| Add book to category vector | Amortized O(1) |
| Rebuild and sort indexes | O(n log n) |
| Search book by ID | O(log n) |
| Search book by title | O(log n) normally |
| Display all books | O(n) |

**Note:** The BST is not self-balancing. Its worst-case height can be O(n). Also, title searching may take additional time when multiple books have identical titles.

## 🔗 Memory Management

The system uses dynamic memory allocation through the `new` operator.

Each book is created dynamically and managed through the linked list.

The BST and search indexes store non-owning pointers to these book objects.

Before the program terminates:

1. The binary search index vectors are cleared.
2. All BST nodes are deleted using postorder traversal.
3. All linked-list book nodes are deleted.
4. The root and head pointers are reset to `nullptr`.

This ensures that dynamically allocated memory is properly released.

## 🎯 Learning Objectives

This project demonstrates practical implementation and integration of:

- Structures and pointers in C++.
- Dynamic memory allocation using `new` and `delete`.
- Singly Linked Lists.
- Binary Search Trees.
- Recursive insertion in BSTs.
- Binary Search algorithms.
- STL vectors and sorting.
- Lambda expressions and custom comparators.
- String manipulation and case-insensitive searching.
- Time complexity analysis.
- Memory management.

## 🔮 Future Improvements

Possible extensions include:

- Search books by author.
- Implement partial-title searching.
- Add book deletion and updating functionality.
- Introduce user ratings and personalized recommendations.
- Add file handling to preserve book records between executions.
- Implement a self-balancing BST such as AVL Tree.
- Develop a graphical user interface.

## 👨‍💻 Conclusion

The Book Recommendation & Search System demonstrates how different data structures can be integrated into a single practical application.

The linked list provides dynamic book storage, the Binary Search Tree organizes books by category, and Binary Search enables efficient book retrieval through sorted indexes.

The project provides practical experience in C++ programming, data structure implementation, algorithm design, pointer management, and memory allocation.

---

**Project:** Book Recommendation & Search System  
**Language:** C++  
**Domain:** Data Structures and Algorithms (DSA)
