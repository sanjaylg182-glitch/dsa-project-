# Book Recommendation & Search System — C++ Edition

**Assignment:** Serial No. 41  
**Language:** C++  
**DSA concepts:** Singly Linked List, Binary Search Tree (BST), Binary Search, Sorting

## Features
1. Add book records (ID, title, author, category, publication year).
2. Display all books alphabetically by title.
3. Search by unique ID using Binary Search.
4. Search by exact title using case-insensitive Binary Search.
5. Recommend/list books from a selected category using a BST.

## How the DSA concepts are used
- **Singly Linked List:** Owns and stores the book records dynamically.
- **BST:** Stores category names. Each category node holds pointers to books in that category.
- **Binary Search:** Searches sorted pointer indexes by ID or exact title.
- **Sorting:** `std::sort()` rebuilds the indexes after each book is added.

Binary Search requires sorted data. The program therefore rebuilds the indexes after insertion. The linked-list book records are not copied.

## Compile and run on Linux Mint
```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o book_system
./book_system
```

## Notes
- IDs must be positive and unique.
- Title search is an exact match but ignores letter case.
- Category matching ignores letter case.
- This version stores data in memory only. Records are cleared when the program exits.
- The project uses standard C++17 and does not require external libraries.
