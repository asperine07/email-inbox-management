# Email Inbox Management System

> **Course Project:** Data Structures and Algorithms (ASD3) — Project 14  
> **Language:** C  
> **Core Data Structure:** Dynamic Singly Linked List  
> **Architecture:** Decoupled `src/backend` + `src/tui` with `include/inbox.h`

---

## 📌 Architecture Overview

The system strictly decouples the data structure and business logic (Back-end) from the user interface (TUI) via a shared header contract:

```
┌──────────────────────────────────────────────────────────────────┐
│                      TUI PRESENTATION LAYER                      │
│            Location: src/tui/tui.c, include/tui.h                │
│       • ncurses-driven split-pane interface                      │
│       • Test Case Scenario Switcher (Tab / Hotkeys)              │
└─────────────────────────────────┬────────────────────────────────┘
                                  │
                                  ▼
┌──────────────────────────────────────────────────────────────────┐
│                SHARED CONTRACT: include/inbox.h                  │
│       • Models: date, Email, inbox (Node)                        │
│       • Multi-scenario list: test_case                           │
│       • Back-end API Declarations                                │
└─────────────────────────────────┬────────────────────────────────┘
                                  │
                                  ▼
┌──────────────────────────────────────────────────────────────────┐
│                       BACK-END ENGINE LAYER                      │
│                     Location: src/backend/                       │
│       • Member A (foundation.c): Traversal & Memory Cleanup      │
│       • Member B (insertion.c):  Insertion & Deletion            │
│       • Member C (search.c):     Search & Message Modification   │
│       • Member D (sort.c):       Chronological Merge Sort        │
└──────────────────────────────────────────────────────────────────┘
```

---

## 🧱 Data Structures

### 1. Email Message & Node (`include/inbox.h`)
```c
typedef struct date {
    int year;
    int month;
    int day;
} date;

typedef struct Email {
    int id;
    char s_name[32];
    char subject[32];
    char body[256];
    struct date r_date;
    bool r_status; // true = read, false = unread
} Email;

typedef struct inbox {
    Email email;
    struct inbox *next;
} inbox;
```

### 2. Multi-Scenario Test Structure (`test_case`)
A linked list of inboxes allowing on-the-fly switching between test scenarios:
```c
typedef struct test_case {
    int case_id;
    char title[64];
    char description[128];
    inbox *head;
    struct test_case *next;
} test_case;
```

---

## 👥 Team Roles & Responsibilities

| Member | Focus / Role | File Location | Key Functions |
|---|---|---|---|
| **Member A** | **Foundation & Memory** | `src/backend/foundation.c` | `isEmpty`, `displayAll`, `countMessages`, `countUnread`, `freeMemory` |
| **Member B** | **Insertion & Deletion** | `src/backend/insertion.c` | `addMessage`, `insertAtEnd`, `deleteMessageById` |
| **Member C** | **Search & Modification** | `src/backend/search.c` | `searchBySender`, `searchBySubject`, `markAsRead`, `editById` |
| **Member D** | **Sorting Algorithms** | `src/backend/sort.c` | `sortByDateAsc`, `sortByDateDesc` (Merge Sort) |
| **TUI Layer**| **Presentation** | `src/tui/tui.c`, `src/main.c` | Split panels, keyboard navigation, scenario switcher |

---

## 📁 Repository Structure

```text
.
├── Makefile                     # Build system (creates obj/, links -lncurses)
├── README.md                    # Project documentation
├── include/                     # Public header files
│   ├── inbox.h                  # Core data structures and backend contracts
│   └── tui.h                    # TUI definitions and menu signatures
└── src/                         # Source code
    ├── main.c                   # Application entry point
    ├── backend/                 # Core singly linked list operations
    │   ├── foundation.c         # Member A: Traversal & Memory
    │   ├── insertion.c          # Member B: Insertion & Deletion
    │   ├── search.c             # Member C: Search & Edit
    │   └── sort.c               # Member D: Chronological Merge Sort
    └── tui/                     # Interactive UI
        └── tui.c                # ncurses split-screen implementation
```

---

## ⚙️ Building and Running

### Prerequisites
- GCC (`gcc`)
- Make (`make`)
- ncurses development library (`libncurses-dev` or `ncurses-devel`)

### Build
```bash
make
```

### Run
```bash
make run
# or
./email_inbox
```

### Clean
```bash
make clean
```
