# GIKI Campus Navigator

**CS-214 Data Structures & Algorithms – Semester Project (BS CS, Batch 35)**
Instructor: Dr. Qamar Abbas  |  Language: C++ (console application)  |  Individual project

GIKI Campus Navigator helps students find places on the GIKI campus and the best walking
route between them. A **Student** can search, sort and filter places, find the shortest route
(with distance and estimated walking time) and send feedback. An **Admin** keeps the campus
map up to date, manages users and handles student requests.

> The default campus data (15 places and 20 roads) is **sample data**. Edit `places.txt` and
> `roads.txt` (created on first run) or use the Admin menu to match the real campus.

---

## How to build and run

The code is standard C++ (works with C++98, C++11 and newer). No external libraries.

**Linux / macOS / MinGW / WSL (with `make`)**
```
make
./campus
```

**Any system with g++ (including Windows PowerShell with MinGW)**
```
g++ -Wall -Wextra src/main.cpp src/CampusNavigator.cpp src/StudentMenu.cpp src/AdminMenu.cpp -o campus
./campus          (Windows: campus.exe)
```

**Code::Blocks / Dev-C++ / Visual Studio:** create a new console project and add all files from
the `src` folder (`.cpp` and `.h`). Run it from a folder where the program may create text files.

The program reads and writes its data files (`users.txt`, `places.txt`, `roads.txt`,
`requests.txt`) in the **current folder**. If they do not exist they are created automatically.

### Default login
| Role  | Username | Password   |
|-------|----------|------------|
| Admin | `admin`  | `admin123` |

Students create their own account with *Register* on the front screen.
(Change the admin password after the first login: Admin menu, option 14.)

---

## Features and where they are in the code

| # | Feature | Data structure / algorithm | File |
|---|---------|----------------------------|------|
| 1 | User Registration and Login | Hash table with chaining (array of linked lists) | `HashTable.h`, `CampusNavigator.cpp` |
| 2 | Campus Places Management | Singly linked list (with tail pointer), classes, `new`/`delete` | `Place.h` |
| 3 | Fast Place Search | Binary Search Tree, recursion, in-order traversal | `BST.h` |
| 4 | Sorted Listing of Places | Arrays, Merge Sort, Insertion Sort, linear and binary search | `Sorting.h` |
| 5 | Shortest Route Finder | Weighted graph (adjacency list + matrix), Dijkstra, binary min-heap | `Graph.h`, `Heap.h` |
| 6 | Fewest-Stops Route and Connectivity Check | BFS (array queue), recursive DFS | `Graph.h` |
| 7 | Recent Search History | Stack (array implementation) | `HistoryStack.h` |
| 8 | Feedback and Route Requests | Queue (linked-list implementation) | `RequestQueue.h` |
| 9 | Admin Management Panel | List + BST + graph + hash table updated together, role-based access | `AdminMenu.cpp` |
| 10 | Data Persistence | File handling (`ifstream` / `ofstream`) | `FileHandler.h` |

Most functions carry a comment such as `Req 3.4`, which points to the numbered
requirement in the project documentation (Section 3, *Requirements Breakdown*).

## Project structure
```
GIKI-Campus-Navigator/
├── README.md
├── Makefile
├── .gitignore
└── src/
    ├── main.cpp              starts the program
    ├── Utils.h               constants, safe keyboard input, text helpers
    ├── Place.h               Place class + linked list of places        (Feature 2)
    ├── HashTable.h           user accounts                              (Feature 1)
    ├── BST.h                 binary search tree of place names          (Feature 3)
    ├── Sorting.h             merge sort, insertion sort, searches       (Feature 4)
    ├── Heap.h                binary min-heap (priority queue)           (Feature 5)
    ├── Graph.h               campus map, Dijkstra, BFS, DFS             (Features 5, 6)
    ├── HistoryStack.h        search history stack                       (Feature 7)
    ├── RequestQueue.h        feedback queue                             (Feature 8)
    ├── FileHandler.h         reading and writing the text files         (Feature 10)
    ├── CampusNavigator.h     main class: owns every data structure
    ├── CampusNavigator.cpp   start-up, load/save, register, login
    ├── StudentMenu.cpp       everything a Student can do
    └── AdminMenu.cpp         everything an Admin can do                 (Feature 9)
```

## Data files (one record per line, fields separated by `|`)
| File | Format |
|------|--------|
| `users.txt` | `username\|password\|full name\|role` |
| `places.txt` | `id\|name\|category\|distance from gate (m)\|description` |
| `roads.txt` | `placeId1\|placeId2\|length (m)` |
| `requests.txt` | `username\|type\|message` |

Place IDs must be between 1 and 50. Categories: Hostel, Academic, Food, Sports, Services.

## Time complexity summary
`n` = places, `V` = places on the map, `E` = roads, `h` = height of the BST, `u` = users.

| Operation | Time |
|-----------|------|
| Login / register (hash table) | O(1) average, O(u) worst case |
| Insert place at end of linked list | O(1) |
| Search / delete in linked list | O(n) |
| BST insert, search, delete | O(h): O(log n) average, O(n) worst case |
| Prefix search (BST) | O(h + k), k = matches |
| Merge sort / insertion sort | O(n log n) / O(n²) |
| Linear search / binary search | O(n) / O(log n) |
| Dijkstra with min-heap | O((V + E) log V) |
| BFS, DFS, connectivity check | O(V + E) |
| Stack push / pop, queue enqueue / dequeue | O(1) |

## Testing done
* Dijkstra and BFS results were compared with an independent implementation for all
  210 ordered pairs of the default places (no differences).
* The BST, hash table, heap, sorting, graph, stack and queue were stress-tested with thousands
  of random operations against the C++ standard library.
* The program was run with AddressSanitizer/UBSan: no memory errors and no memory leaks.
* Invalid input, damaged data files, missing files and Windows line endings were tested.
