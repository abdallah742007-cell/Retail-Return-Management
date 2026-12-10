# Retail Return Management

**Course:** CS212 - Data Structures | **Project idea:** 69 - Retail Return Management
**University:** Misr University for Science & Technology (MUST) - College of Information Technology
**Semester:** Fall 2026-2027

## Team

| # | Name | University ID |
|---|------|---------------|
| 1 | Abdallah Mohamed Abdallah | 200075853 |
| 2 | Mohamed Alhusseini | 200075080 |
| 3 | Abdelrahman Elwakeel | 200079133 |
| 4 | Hagar Mohamed Hassan | 200082515 |
| 5 | Taghred Mohamed | 200078963 |
| 6 | Martin Mourad | 200076462 |

**Registered practical section CRN:** 7193

## About the project

A console (menu-driven) C++ application for a shop that sells electric devices and handles customer return requests.
A customer submits a return request, the request waits to be inspected, and the inspector approves or rejects it.
Approved devices go back to the restock inventory, and the last processed return can be undone.

All data structures are written manually (no `std::stack`, `std::queue`, `std::list` or `std::map`).

## Data structures

| Data structure | Role in the system |
|----------------|--------------------|
| **Queue** (circular array) | Pending return requests, first come first served (FIFO) |
| **Linked List** (circular, singly linked) | History of all processed returns (approved and rejected) |
| **BST** | Restock inventory of approved devices, sorted by return ID |
| **Stack** (array) | Undo the last processed return (LIFO) |

## How to compile and run

The whole program is in one file: `Source_Code/RetailReturnManagement.cpp`.

You need a C++ compiler (g++ 7 or newer, MinGW/MSYS2 on Windows).

```
cd Source_Code
g++ RetailReturnManagement.cpp -o retail
```

Run it:

- Windows: `.\retail`
- Linux / macOS: `./retail`

No extra libraries or input files are needed.

## Menu

| Option | Description |
|--------|-------------|
| 1 | Submit a return request (enqueue) |
| 2 | Process the next return: approve or reject (dequeue) |
| 3 | Display pending requests |
| 4 | Display processed returns history |
| 5 | Undo the last processed return (pop) |
| 6 | Display restock inventory (inorder, sorted by ID) |
| 7 | Search restock inventory by return ID |
| 8 | Search processed returns history by ID |
| 9 | Display history sorted by price (Bubble Sort) |
| 10 | Display restock inventory (preorder) |
| 11 | Update the reason of a processed return |
| 12 | Show sizes of the structures and their top elements |
| 13 | Exit |

## Quick demo

1. Choose `1` three times to submit three requests (device, reason, price).
2. Choose `2` and approve the first one, reject the second.
3. Choose `4` to see the history, `6` to see the restock inventory.
4. Choose `9` to see the history sorted by price.
5. Choose `5` to undo the last processed return, then `6` again to see it removed.

## Limits

- Queue and stack capacity is 100 elements (`const int n = 100`). The program shows a clear message when they are full.
- Data is kept in memory only; it is lost when the program exits.
