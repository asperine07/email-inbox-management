<div align="center">
  <img src="icon.png" alt="Email Inbox Management System Icon" width="140" />
  <h1>Email Inbox Management System</h1>
</div>

> **Course Project:** Data Structures and Algorithms (ASD3) — Project 14
> **Language:** C
> **Core Data Structure:** Dynamic Singly Linked List
> **Architecture:** Decoupled `src/backend` + `src/tui` with `include/inbox.h`

---

## 👥 Team Members

| GitHub Username | Role |
|---|---|
| <img src="https://github.com/asperine07.png" width="24" height="24" style="border-radius:50%; vertical-align:middle; margin-right:4px;"> **[asperine07](https://github.com/asperine07)** | CEO of the project & Backend Developer |
| <img src="https://github.com/abd07ou-cs.png" width="24" height="24" style="border-radius:50%; vertical-align:middle; margin-right:4px;"> **[abd07ou-cs](https://github.com/abd07ou-cs)** | Report Leader & PPT Creator |
| <img src="https://github.com/ycmd5.png" width="24" height="24" style="border-radius:50%; vertical-align:middle; margin-right:4px;"> **[ycmd5](https://github.com/ycmd5)** | Report Writer |
| <img src="https://github.com/zazU-ux.png" width="24" height="24" style="border-radius:50%; vertical-align:middle; margin-right:4px;"> **[zazU-ux](https://github.com/zazU-ux)** | Frontend Developer (TUI) |

---

## 📌 Architecture Overview

The system strictly decouples the data structure and business logic (Back-end) from the user interface (TUI) via a shared header contract:

<div align="center">
<pre>
┌──────────────────────────────────────────────────────────────────┐
│                      TUI PRESENTATION LAYER                      │
│                     Location: src/tui/tui.c                      │
│       • ncurses-driven split-pane interface                      │
│       • Test Case Scenario Switcher (Tab / Hotkeys)              │
└─────────────────────────────────┬────────────────────────────────┘
 │
 ▼
┌──────────────────────────────────────────────────────────────────┐
│                SHARED CONTRACT: include/inbox.h                  │
│       • Models: date, Email, inbox (Node)                        │
│       • Multi-scenario list: test_case / head_pack               │
│       • Full Back-end API Declarations                           │
└─────────────────────────────────┬────────────────────────────────┘
 │
 ▼
┌──────────────────────────────────────────────────────────────────┐
│                       BACK-END ENGINE LAYER                      │
│                     Location: src/backend/                       │
│       • foundation.c : Traversal, Unread Filter & Memory Cleanup │
│       • insertion.c  : Insertion & Deletion (6 operations)       │
│       • search.c     : Search by Sender/Subject, Edit, Mark Read │
│       • sort.c       : Chronological Merge Sort (Asc & Desc)     │
│       • history.c    : Test-Case Stack & Scenario Management     │
└──────────────────────────────────────────────────────────────────┘
</pre>
</div>

---

## 🧱 Data Structures

### Core Types (`include/inbox.h`)

```c
typedef struct date {
    int year, month, day;
    int hour, minute, second;
} date;

typedef struct Email {
    int id;
    char s_name[32];
    char subject[32];
    char body[256];
    struct date r_date;
    bool r_status;      // true = read, false = unread
} Email;

typedef struct inbox {
    Email email;
    struct inbox *next;
} inbox;

typedef struct head_pack {
    int total_emails;
    inbox *main_head;
} head_pack;

typedef struct test_case {
    char test_case_name[32];
    head_pack *cases;
    struct test_case *next;
} test_case;
```

---

## 👷 Team Roles & Responsibilities

| Member | Focus / Role | File Location | Key Functions |
|---|---|---|---|
| **asperine07** | **Foundation & Memory** | `src/backend/foundation.c` | `create_empty_list`, `is_empty`, `unread_messages`, `count_messages`, `count_unread`, `free_memory` |
| **asperine07** | **Insertion & Deletion** | `src/backend/insertion.c` | `add_message`, `insert_at_end`, `insert_at_id`, `delete_at_head`, `delete_at_end`, `delete_at_id` |
| **asperine07** | **Search & Modification** | `src/backend/search.c` | `search_by_sender`, `search_by_subject`, `edit_by_id`, `mark_read_by_id` |
| **asperine07** | **Sorting & History** | `src/backend/sort.c`, `src/backend/history.c` | `sort_by_date_asc`, `sort_by_date_desc`, `push`, `pop`, `add_case`, `delete_case`, `free_all` |
| **zazU-ux** | **TUI / Presentation** | `src/tui/tui.c` | Split panels, keyboard navigation, scenario switcher |

---

## 📁 Repository Structure

```text
.
├── Makefile                     # Cross-platform build system (Linux & Windows/MSYS2)
├── README.md                    # Project documentation
├── include/                     # Public header files
│   └── inbox.h                  # Core data structures & full backend API
└── src/                         # Source code
    ├── backend/                 # Core singly linked list operations
    │   ├── foundation.c         # Traversal, unread filter & memory management
    │   ├── insertion.c          # All insertion & deletion operations
    │   ├── search.c             # Search, edit & mark-as-read
    │   ├── sort.c               # Chronological merge sort (asc / desc)
    │   └── history.c            # Test-case stack & scenario management
    └── tui/                     # Interactive terminal UI
        └── tui.c                # ncurses split-screen implementation
```

---

## ⚙️ Requirements & Installation

### 🐧 Linux

| Requirement | Purpose | Install Command |
|---|---|---|
| `git` | Version control (clone repo) | `sudo apt install git` / `sudo dnf install git` |
| `gcc` | C compiler | `sudo apt install gcc` *(Debian/Ubuntu)* / `sudo dnf install gcc` *(Fedora)* |
| `make` | Build tool | `sudo apt install make` / `sudo dnf install make` |
| `libncurses-dev` | ncurses TUI library | `sudo apt install libncurses-dev` *(Debian/Ubuntu)* |
| `ncurses-devel` | ncurses TUI library | `sudo dnf install ncurses-devel` *(Fedora/RHEL)* |

**One-liner (Debian/Ubuntu):**
```bash
sudo apt update && sudo apt install git gcc make libncurses-dev
```

**One-liner (Fedora/RHEL):**
```bash
sudo dnf install git gcc make ncurses-devel
```

**One-liner (Arch Linux):**
```bash
sudo pacman -S git gcc make ncurses
```

---

### 🪟 Windows (via MSYS2)

MSYS2 provides a Unix-like environment and package manager (`pacman`) on Windows, which lets you build and run ncurses applications natively.

| Requirement | Purpose |
|---|---|
| [MSYS2](https://www.msys2.org/) | Unix-like build environment for Windows |
| `git` | Version control (clone repo) |
| `mingw-w64-ucrt-x86_64-gcc` | UCRT64 C compiler |
| `mingw-w64-ucrt-x86_64-make` | GNU Make for Windows |
| `mingw-w64-ucrt-x86_64-ncurses` | ncurses library for Windows |

**Step-by-step:**

1. **Download and install MSYS2** from [https://www.msys2.org/](https://www.msys2.org/)

2. **Open the MSYS2 UCRT64 shell** (search "MSYS2 UCRT64" in the Start menu)

3. **Update the package database:**
   ```bash
   pacman -Syu
   ```
   *(Restart the shell if prompted, then run `pacman -Su` to finish)*

4. **Install the required tools:**
   ```bash
   pacman -S git mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-make mingw-w64-ucrt-x86_64-ncurses
   ```

5. **Clone the repository** (inside the MSYS2 UCRT64 shell):
   ```bash
   git clone https://github.com/<your-org>/email-inbox-management.git
   cd email-inbox-management
   ```

6. **Build and run** using the same commands as Linux (see below).

> **Note:** Always use the **MSYS2 UCRT64** shell, not the standard Windows Command Prompt or PowerShell, as those don't have access to the installed tools.

---

## 🔨 Building and Running

The same commands work on **both Linux and Windows (MSYS2 UCRT64)**:

### Build
```bash
make
```

### Run
```bash
make run
# or directly:
./email_inbox        # Linux
./email_inbox.exe    # Windows (MSYS2)
```

### Clean build artifacts
```bash
make clean
```

---

## 📄 License

This project is licensed under the **MIT License**.

```
MIT License

Copyright (c) 2026 asperine07, abd07ou-cs, ycmd5, zazU-ux

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```
