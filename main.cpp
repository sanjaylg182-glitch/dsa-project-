#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <limits>

using namespace std;

struct Book {
    int id;
    string title;
    string author;
    string category;
    int year;
    Book* next;
};

struct CategoryNode {
    string category;
    vector<Book*> books;
    CategoryNode* left;
    CategoryNode* right;

    explicit CategoryNode(const string& name)
        : category(name), left(nullptr), right(nullptr) {}
};

Book* bookHead = nullptr;
CategoryNode* categoryRoot = nullptr;
vector<Book*> idIndex;
vector<Book*> titleIndex;

string toLowerCopy(const string& value) {
    string result = value;
    transform(result.begin(), result.end(), result.begin(),
              [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    return result;
}

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Please enter a valid integer.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

void printBook(const Book* book) {
    cout << "\nID: " << book->id
         << "\nTitle: " << book->title
         << "\nAuthor: " << book->author
         << "\nCategory: " << book->category
         << "\nYear: " << book->year << "\n";
}

Book* findBookByIdLinear(int id) {
    for (Book* current = bookHead; current != nullptr; current = current->next) {
        if (current->id == id) {
            return current;
        }
    }
    return nullptr;
}

// ---------- Category Binary Search Tree ----------

CategoryNode* findCategory(CategoryNode* root, const string& category) {
    string target = toLowerCopy(category);

    while (root != nullptr) {
        string current = toLowerCopy(root->category);

        if (target == current) {
            return root;
        }
        root = (target < current) ? root->left : root->right;
    }
    return nullptr;
}

CategoryNode* insertCategory(CategoryNode* root, const string& category) {
    if (root == nullptr) {
        return new CategoryNode(category);
    }

    string newName = toLowerCopy(category);
    string currentName = toLowerCopy(root->category);

    if (newName < currentName) {
        root->left = insertCategory(root->left, category);
    } else if (newName > currentName) {
        root->right = insertCategory(root->right, category);
    }

    return root;
}

void addBookToCategory(Book* book) {
    categoryRoot = insertCategory(categoryRoot, book->category);
    CategoryNode* node = findCategory(categoryRoot, book->category);

    if (node != nullptr) {
        node->books.push_back(book);
    }
}

void recommendByCategory() {
    string category = readText("Enter a category (e.g., Science, Fiction, History): ");
    CategoryNode* node = findCategory(categoryRoot, category);

    if (node == nullptr || node->books.empty()) {
        cout << "No books found in that category.\n";
        return;
    }

    cout << "\nBooks recommended in category: " << node->category << "\n";
    for (Book* book : node->books) {
        printBook(book);
    }
}

// ---------- Binary Search indexes ----------

void rebuildIndexes() {
    idIndex.clear();
    titleIndex.clear();

    for (Book* current = bookHead; current != nullptr; current = current->next) {
        idIndex.push_back(current);
        titleIndex.push_back(current);
    }

    sort(idIndex.begin(), idIndex.end(),
         [](const Book* a, const Book* b) {
             return a->id < b->id;
         });

    sort(titleIndex.begin(), titleIndex.end(),
         [](const Book* a, const Book* b) {
             string titleA = toLowerCopy(a->title);
             string titleB = toLowerCopy(b->title);

             if (titleA != titleB) {
                 return titleA < titleB;
             }
             return a->id < b->id;
         });
}

Book* binarySearchById(int id) {
    int low = 0;
    int high = static_cast<int>(idIndex.size()) - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (idIndex[mid]->id == id) {
            return idIndex[mid];
        }
        if (idIndex[mid]->id < id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return nullptr;
}

Book* binarySearchByTitle(const string& title) {
    string target = toLowerCopy(title);
    int low = 0;
    int high = static_cast<int>(titleIndex.size()) - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        string middleTitle = toLowerCopy(titleIndex[mid]->title);

        if (middleTitle == target) {
            // Return the first matching title if duplicate titles exist.
            while (mid > 0 &&
                   toLowerCopy(titleIndex[mid - 1]->title) == target) {
                --mid;
            }
            return titleIndex[mid];
        }

        if (middleTitle < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return nullptr;
}

// ---------- Linked-list book storage ----------

void addBook() {
    int id = readInt("Enter unique positive book ID: ");

    if (id <= 0 || findBookByIdLinear(id) != nullptr) {
        cout << "ID must be positive and unique. Book was not added.\n";
        return;
    }

    string title = readText("Enter title: ");
    string author = readText("Enter author: ");
    string category = readText("Enter category: ");
    int year = readInt("Enter publication year: ");

    if (title.empty() || author.empty() || category.empty()) {
        cout << "Title, author and category cannot be empty. Book was not added.\n";
        return;
    }

    Book* newBook = new Book{id, title, author, category, year, bookHead};
    bookHead = newBook;

    addBookToCategory(newBook);
    rebuildIndexes();

    cout << "Book added successfully.\n";
}

void displayAllBooks() {
    if (titleIndex.empty()) {
        cout << "No books are currently stored.\n";
        return;
    }

    cout << "\n========== ALL BOOKS (SORTED BY TITLE) ==========\n";
    for (const Book* book : titleIndex) {
        printBook(book);
    }
}

void searchBook() {
    int choice = readInt(
        "\n1. Search by ID (Binary Search)\n"
        "2. Search by exact title (Binary Search)\n"
        "Choose: ");

    Book* result = nullptr;

    if (choice == 1) {
        int id = readInt("Enter book ID: ");
        result = binarySearchById(id);
    } else if (choice == 2) {
        string title = readText("Enter exact book title: ");
        result = binarySearchByTitle(title);
    } else {
        cout << "Invalid search option.\n";
        return;
    }

    if (result != nullptr) {
        cout << "\nBook found:";
        printBook(result);
    } else {
        cout << "Book not found.\n";
    }
}

// ---------- Memory cleanup ----------

void freeCategoryTree(CategoryNode* root) {
    if (root == nullptr) {
        return;
    }

    freeCategoryTree(root->left);
    freeCategoryTree(root->right);
    delete root;
}

void freeAllBooks() {
    Book* current = bookHead;

    while (current != nullptr) {
        Book* nextBook = current->next;
        delete current;
        current = nextBook;
    }

    bookHead = nullptr;
}

int main() {
    int choice;

    cout << "=============================================\n";
    cout << "       BOOK RECOMMENDATION & SEARCH SYSTEM\n";
    cout << "=============================================\n";

    do {
        cout << "\n--------------- MAIN MENU ----------------\n";
        cout << "1. Add a book\n";
        cout << "2. Display all books (sorted by title)\n";
        cout << "3. Search a book (Binary Search)\n";
        cout << "4. Recommend books by category (BST)\n";
        cout << "5. Exit\n";
        cout << "------------------------------------------\n";

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                displayAllBooks();
                break;
            case 3:
                searchBook();
                break;
            case 4:
                recommendByCategory();
                break;
            case 5:
                cout << "Thank you for using the system.\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 5);

    // The indexes contain non-owning pointers, so clear them before deleting books.
    idIndex.clear();
    titleIndex.clear();
    freeCategoryTree(categoryRoot);
    categoryRoot = nullptr;
    freeAllBooks();

    return 0;
}
