# Roommate Finder System

### Overview
A C++ based console application designed to solve the common problem of finding compatible roommates for university students. The system features a dual-interface architecture (User & Admin) and utilizes advanced **Data Structures** to efficiently manage user data, calculate compatibility scores, and facilitate matching.

**Tech Stack:** C++, STL, File Handling (Persistence)

---

### Technical Highlights (Data Structures & Algorithms)
*This project was built to demonstrate practical applications of core CS concepts:*

* **Priority Queue (Max-Heap):** Used in the matching algorithm to suggest the "Top 10 Compatible Roommates" in $O(N \log N)$ time, ensuring the best matches are always surfaced first.
* **Binary Search Tree (BST):** Implemented a custom BST to maintain an alphabetically sorted directory of users, enabling efficient traversal and display.
* **Graph (Adjacency List):** Constructed a compatibility network where users are nodes and edge weights represent compatibility scores, allowing for complex relationship analysis.
* **Queue (FIFO):** Utilized for the Admin "Pending Approval" system to ensure fair, first-come-first-served processing of new user registrations.
* **Hash Map (`unordered_map`):** Implemented for $O(1)$ email lookups during registration to prevent duplicate accounts instantly.

---

### Key Features

#### Student Portal (`user_system.cpp`)
* **Smart Matching Algorithm:** Calculates compatibility based on weighted parameters:
    * Social Level (35%)
    * Cleanliness (25%)
    * Sleep Schedule (20%)
    * Study Habits (20%)
* **User Authentication:** Secure login/registration with file-based persistence.
* **Match Requests:** Send, view, accept, or reject roommate requests.
* **Profile Management:** Edit personal details and preferences.

#### Admin Portal (`admin_system.cpp`)
* **Application Review:** Approve or reject student registrations using a queue-based workflow.
* **System Analytics:** View system-wide statistics (Average age, user distribution).
* **Compatibility Graph:** Visualizes the network of user connections and potential strong matches.

---

### 📂 Project Structure

```text
├── data/                   # Persistent storage for the system
│   ├── users.txt           # Database of registered users
│   ├── match_requests.txt  # Log of all pending/active requests
│   └── matches.txt         # Registry of confirmed roommate pairs
├── admin_system.cpp        # Admin module (Approvals, Analytics, Graphs)
├── user_system.cpp         # User module (Matching, BST Browsing, Requests)
└── common.h                # Shared utilities, constants, and data models
```
### How to Run
Compile the System:

### Bash
g++ user_system.cpp -o user_app
g++ admin_system.cpp -o admin_app
Initialize Data Directory: Ensure a folder named data exists in the root directory before running.

### Bash
mkdir data
Run the Portals:

Run ./user_app to register as a student and find matches.

Run ./admin_app (Credentials: admin / admin123) to approve users and view analytics.

### Future Improvements
* ** Dijkstra’s Algorithm: To find "friends of friends" or connection paths in the compatibility graph. **

* ** GUI Integration: Migrating from CLI to a Qt or Web-based interface. **

* ** Secure Hashing: Implementing SHA-256 for password storage instead of plain text. **
