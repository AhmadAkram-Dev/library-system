# Library Management System (C++ OOP Project)

## 📌 Overview
This is a console-based Library Management System built using C++ and Object-Oriented Programming (OOP) concepts.
It manages books, members, and borrowing operations through a file-based persistence system, with separate login portals for librarians and members.

---

## ⚙️ Features

**Librarian Mode:**
- Secure login with PIN-based authentication (default admin: ID `adm-1`, PIN `24623`)
- Add new books with auto-generated IDs and multiple copy tracking
- Delete specific book copies or entire books (blocked if copies are borrowed)
- View all books, specific book copies, and their availability status
- Search books by title, author, or ID
- Register new members with auto-generated IDs
- View all members or specific member details with their borrow history
- Remove members (blocked if they have unreturned books)

**Member Mode:**
- Secure login with member ID and PIN
- Search books by title or author
- Borrow available books (max 3 books per member)
- View currently borrowed books
- Return borrowed books with automatic copy status update

**System-wide:**
- File-based data persistence using fixed-width tab-delimited records
- Input validation for strings, contact numbers, and PINs
- Edge-case handling: prevents returning books borrowed by others, prevents deleting borrowed copies
- In-place file updates using `seekg`/`seekp` for copy status changes
- Temporary file rewrite for record deletion operations

---

## 🧠 Concepts Used
- **Object-Oriented Programming** — `Book`, `Member`, and `Librarian` classes with inheritance (`Librarian` → `Member` → `Book`)
- **File Handling** — `fstream`, `seekg`/`seekp`, binary mode for in-place updates, temp-file rewrite for deletions
- **Template Functions** — `isInputValid`, `getSpecificEntity`, `generateID` for generic parsing
- **String Manipulation** — `stringstream`, padding, trimming, case-insensitive comparison
- **Input Validation** — empty checks, length limits, character restrictions, tab prevention
- **Defensive Programming** — file handle cleanup before re-open, edge-case guards, stale handle prevention

> **Note on OOP Design:** The inheritance chain here (`Librarian` → `Member` → `Book`) was used primarily for **code reuse** — sharing file-handling methods, search utilities, and validation helpers across classes — rather than modeling true "is-a" relationships. A `Librarian` is not a `Member`, and a `Member` is not a `Book`. This breaks core OOP principles (Liskov Substitution, Single Responsibility) and is acknowledged as a design limitation. In a cleaner architecture, these would be separate classes with composed utility objects or a shared helper class, not an inheritance hierarchy.

---

## 🚀 How to Run
1. Open the project in any C++ compiler (Code::Blocks / Dev C++ / VS Code / g++)
2. Compile the `Library_Management_System.cpp` file
3. Run the program
4. Select **Librarian Mode** or **Member Mode** from the main menu
5. Follow on-screen instructions

---

## 📁 Project Structure
- `Library_Management_System.cpp` → Contains full source code

> **Runtime-generated files (created automatically on first run):**
> - `bookFile.txt` → Master book records (title, author, ID, category, copies, status)
> - `bookcopies.txt` → Individual copy tracking (book ID, copy ID, availability)
> - `MembersFile.txt` → Member details (ID, name, contact, PIN)
> - `MembersRecordFile.txt` → Borrow records (member ID, copy ID, book details, borrow count)
> - `librarianFile.txt` → Librarian credentials (auto-created on first run)

---

## 👨‍💻 Author
Ahmad Akram
