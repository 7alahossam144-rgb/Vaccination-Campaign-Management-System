# Vaccination Campaign Management System

A menu-driven C++ console application that manages a vaccination campaign: registering visitors, serving them first-come-first-served, assigning them to vaccination stations, and keeping a history of completed vaccinations.

**Course:** CS212 – Data Structures
**University:** Misr University for Science and Technology, College of Information Technology
**Idea number:** #15

All four data structures are **implemented from scratch** using pointers and dynamic nodes. No STL containers (`std::stack`, `std::queue`, `std::list`, `std::map`) are used.

---

## Table of Contents

1. [Features](#features)
2. [Data Structures Used](#data-structures-used)
3. [Project Structure](#project-structure)
4. [Setup](#setup)
5. [Compile](#compile)
6. [Run](#run)
7. [Main Functions (Menu Guide)](#main-functions-menu-guide)
8. [Example Workflow](#example-workflow)
9. [Input Validation Rules](#input-validation-rules)
10. [Testing](#testing)
11. [Time Complexity](#time-complexity)
12. [Limitations and Future Improvements](#limitations-and-future-improvements)
13. [Team](#team)

---

## Features

- Register visitors and serve them strictly in arrival order (FIFO).
- Assign visitors to available stations and mark stations busy or available.
- Keep a history of recent vaccinations (newest first) with the ability to undo the latest entry.
- Search visitors by ID, update their data, and delete them from all records at once.
- Display all visitors sorted by ID (BST in-order) or by age (Bubble Sort).
- Add, search, free, and delete vaccination stations.
- Strict input validation so the program does not crash on bad input.

## Data Structures Used

| Data Structure | Class | Role in the System |
|---|---|---|
| Queue (FIFO) | `WaitingQueue` | Holds visitors with status "awaiting" in arrival order |
| Stack (LIFO) | `RecentCompletedVisits` | Holds completed vaccinations, newest first, for review and undo |
| Singly Linked List | `station_list` | Manages stations (A–E and custom ones) and their available/busy status |
| Binary Search Tree | `BST` | Central record of all registered visitors, keyed by unique integer ID |

Each visitor is stored as a `visitor` struct: `id`, `name`, `age`, `status`.

The four structures are kept **in sync**. For example, vaccinating a visitor dequeues them from the queue, marks a station busy, updates their status in the BST, and pushes them onto the stack. Updating or deleting a visitor updates or removes them from every structure that holds them.

---

## Project Structure

```
.
├── main.cpp                      # Program entry point and main menu loop
├── CampaignOp.h / .cpp           # Workflow and validation functions (add, vaccinate, update, delete, sort, menu)
├── Visitor.h / .cpp              # visitor struct and print function
├── WaitingQueue.h / .cpp         # Queue (FIFO) of waiting visitors
├── RecentCompletedVisits.h / .cpp# Stack (LIFO) of vaccination history
├── StationList.h / .cpp          # Singly linked list of stations
├── BST.h / .cpp                  # Binary Search Tree of all registered visitors
└── Tests/                        # Test input scripts
```

---

## Setup

**Requirements**

- A C++ compiler with C++17 support (for example **g++**, via MinGW on Windows, or GCC on Linux/macOS)
- A terminal or command prompt

**Check that g++ is installed:**

```bash
g++ --version
```

**Get the project:**

```bash
git clone https://github.com/7alahossam144-rgb/Vaccination-Campaign-Management-System.git
cd Vaccination-Campaign-Management-System
```

Make sure all `.h` and `.cpp` files are in the same folder.

> Prefer an IDE? You can also open the project folder in CLion, Code::Blocks, or Visual Studio Code and build it from there (add all the `.cpp` files to the project).

## Compile

From the project folder, run:

```bash
g++ -Wall -Wextra -std=c++17 main.cpp CampaignOp.cpp BST.cpp WaitingQueue.cpp RecentCompletedVisits.cpp StationList.cpp Visitor.cpp -o vaccination_campaign
```

All the `.cpp` files must be compiled together. This produces an executable named `vaccination_campaign` (`vaccination_campaign.exe` on Windows).

## Run

**Linux / macOS:**

```bash
./vaccination_campaign
```

**Windows:**

```bash
vaccination_campaign.exe
```

On startup, the system creates **five available stations (Station A to Station E)** and shows the main menu. Type the number of an option and press Enter. Enter `0` to exit.

---

## Main Functions (Menu Guide)

### Visitor Operations

| Option | Function | Description |
|---|---|---|
| 1 | Add visitor | Validates ID, name, and age, then inserts the visitor into the BST (status `awaiting`) and the waiting queue |
| 2 | Vaccinate next visitor | Finds the first available station, dequeues the front visitor, marks the station busy, sets status to `vaccinated`, and pushes the record onto the history stack |
| 3 | Search for a visitor | Finds a visitor by ID using the BST |
| 4 | Update visitor information | Updates name and age in the BST, the queue, and the history stack |
| 5 | Delete visitor from records | Removes the visitor from the BST, queue, and stack |
| 6 | Number of awaiting visitors | Shows how many visitors are in the waiting queue |
| 7 | Waiting visitors queue | Displays the queue from front to rear |
| 8 | Recent vaccinations counts | Shows the number of entries in the history stack |
| 9 | Recent vaccinated visitors | Displays the history from newest to oldest |
| 10 | Latest vaccinated visitor | Shows the top entry of the history stack |
| 11 | Remove most recent history entry | Pops the latest entry (the visitor stays registered as `vaccinated`) |
| 12 | All registered visitors | Displays all visitors sorted by ID (BST in-order traversal) |
| 13 | Display visitors sorted by age | Sorts by age ascending (ID as tie-breaker) using Bubble Sort |

### Station Operations

| Option | Function | Description |
|---|---|---|
| 14 | Add vaccination station | Adds a new station with a unique name |
| 15 | All stations | Lists all stations and their status |
| 16 | Free a station | Sets a busy station back to available |
| 17 | Delete a station | Removes a station (busy stations cannot be deleted) |
| 18 | Search for a station | Case-insensitive search by station name |
| 0 | Exit | Closes the program |

---

## Example Workflow

1. Choose **1** and register a visitor, for example ID `101`, name `Sahar Sameer`, age `19`.
2. Choose **2** to vaccinate the next visitor. The system assigns them to the first available station (for example, Station A) and marks it busy.
3. Choose **9** to see the visitor in the recent vaccination history.
4. Choose **16** and enter `Station A` to free the station for the next visitor.

If all stations are busy when you choose option 2, the system offers an inline prompt: `14` to add a station, `16` to free one, or `0` to cancel (the visitor stays in the queue).

---

## Input Validation Rules

| Input | Rule |
|---|---|
| Menu choice | Must be a number from 0 to 18 |
| Visitor ID | Positive integer, from 1 to 999,999,999; must be unique |
| Name | Letters, spaces, hyphens, and apostrophes only |
| Age | Between 1 and 120 |
| Station name | Must be unique (case-insensitive) |
| Delete station | A busy station cannot be deleted |

Actions on empty structures (empty queue, empty history, no visitors) print a safe message instead of crashing.

---

## Testing

The project was compiled with `g++ -Wall -Wextra -std=c++17` and tested with scripted inputs. All tests passed.

| Test | Category | What it covers |
|---|---|---|
| T1 | Normal | Add, search, update, vaccinate, history, undo, free station |
| T2 | Empty | All operations on an empty system |
| T3 | Invalid | Bad menu input, bad ID, name, and age, duplicate ID and station, deleting a busy station |
| T4 | Boundary | ID 1 and ID 999999999, age 1 and 120, deleting BST nodes, deleting the last station |
| T5 | Integration | 6 visitors with 5 stations, inline recovery, update synced across structures |
| T6 | Algorithm | BST in-order output and age sorting with ID tie-breaker |

## Time Complexity

Let `n` = visitors in the BST, `q` = waiting visitors, `s` = completed visits, `h` = BST height, `m` = stations.

| Component | Operations | Time |
|---|---|---|
| `WaitingQueue` | enqueue, dequeue, get front, size | O(1) |
| `RecentCompletedVisits` | push, pop, top, size | O(1) |
| `station_list` | insert (tail pointer) | O(1) |
| `station_list` | find, delete, first available, display | O(m) |
| `BST` | search, insert, delete, update | O(h): O(log n) average, O(n) worst case |
| `BST` | in-order, extract all records | O(n) |
| `Sort_by_age` | Bubble Sort | O(n²) |
| Update / delete visitor | BST + queue + stack | O(h + q + s) |

---

## Limitations and Future Improvements

**Current limitations**

- The BST is not self-balancing, so sorted ID input degrades it to O(n).
- `Sort_by_age()` uses Bubble Sort (O(n²)).
- Data is stored in memory only and is lost when the program exits; the classes have no destructors.
- The name filter rejects periods, so "Dr." is not accepted.
- No GUI, no database or file storage, no multi-dose scheduling, and no multi-terminal support.

**Possible improvements**

- Replace the BST with an AVL tree.
- Use Merge Sort or Quicksort for age sorting.
- Add CSV load/save for persistence.
- Add class destructors for clean memory release.

---

## Team

| Member | Responsibility |
|---|---|
| Hala Hosaam Ahmed | Sorting, testing, and input validation |
| Sahar Sameer Mohammed | BST module, integration, and report |
| Malak Aref Mahmoud | Stack module |
| Wafaa Alsaeed Sheikh | Queue module and documentation review |
| Yasmen Mohamed Abdelfatah | Linked list and station operations |

**Practical sections (CRN):** 7240, 7236
