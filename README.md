# Email Inbox Management System

> **Course Project:** Data Structures and Algorithms (ASD3) — Project 14  
> **Language:** C  
> **Core Data Structure:** Dynamic Singly Linked List  
> **Target Audience:** Academic Project (Team of 4 Junior Developers)

---

## 📌 Project Overview
The objective of this project is to develop an interactive console application (CLI) in C that simulates an email inbox. Messages are dynamically allocated and managed in memory using a **singly linked list**.

Each email record includes:
- **Identifier (`id`)**: Unique auto-incremented integer
- **Sender (`sender`)**: Sender's email/name string
- **Subject (`subject`)**: Topic/subject line string
- **Date Received (`date`)**: Format `YYYY-MM-DD` (for accurate alphabetical sorting)
- **Read Status (`read_status`)**: `0` for Unread, `1` for Read

---

## 👥 Team Roles & Responsibilities

| Member | Focus / Role | Assigned Code Files & Tasks | Report Contribution |
|---|---|---|---|
| **Member A** | **The Skeleton Builder** | Data structure definition (`inbox.h`), list initialization, `isEmpty`, `displayAll`, `displayUnread`, `countMessages`, `countUnread`, `freeMemory` (`foundation.c`) | Preliminaries, **Chapter 1** (Introduction), **Conclusion**, Report integration |
| **Member B** | **The Builder & Destroyer** | Memory allocation & node creation, `addMessage` (insert at head), `insertAtEnd`, `insertAtPosition`, and `deleteMessage` with edge-case handling (`insertion.c`) | **Chapter 2** (Requirements Analysis & Specification) |
| **Member C** | **The Detective & UI** | `searchBySender`, `searchBySubject`, `markAsRead`, `modifyMessage`, interactive loop `mainMenu` (`search.c`, `main.c`) | **Chapter 3** (Solution Design, Flowcharts & Pseudocode) |
| **Member D** | **The Strategist & Quality** | Sorting algorithms `sortByDateAsc`, `sortByDateDesc`, `sortByDate` (`sort.c`) | **Chapter 4** (Implementation), **Chapter 5** (Testing), **Chapter 6** (Time Complexity Analysis) |

---

## 📁 Repository Structure

```text
.
├── Makefile             # Build automation script
├── README.md            # Project guide, role definitions, and specs
├── inbox.h              # Shared header file (data structures & function contracts)
├── main.c               # Program entry point (runs the interactive CLI loop)
├── foundation.c         # Member A: Basic list management & traversal
├── insertion.c          # Member B: Insertion (head/end/position) & deletion
├── search.c             # Member C: Search, modification, and main menu
└── sort.c               # Member D: Chronological sorting (ascending / descending)
```

---

## ⚙️ Building and Running

### Prerequisites
- GCC compiler (`gcc`)
- Make utility (`make`)

### Compile
Run the following in the repository root:
```bash
make
```
Or manually with GCC:
```bash
gcc -Wall -Wextra -std=c99 -o email_inbox main.c foundation.c insertion.c search.c sort.c
```

### Run
```bash
./email_inbox
```

### Clean Build Files
```bash
make clean
```

---

## 🤝 Development Conventions & Interface Contract

1. **Date Format:** Strictly use `YYYY-MM-DD` (e.g., `2026-10-29`). This enables straightforward chronological comparisons via `strcmp()`.
2. **Memory Safety:** Every `malloc` must be verified (`NULL` check), and all nodes must be deallocated via `freeMemory()` upon exit (verified clean under Valgrind).
3. **Identifier Integrity:** Message IDs auto-increment and cannot be modified by user inputs after creation.
4. **Header Agreement:** Do not alter `inbox.h` without team consensus.
