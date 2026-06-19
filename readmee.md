# Deep Ocean Submersible Simulation

> **ITM Skills University** · B.Tech Computer Science & Engineering (2025–29)  
> **Course:** Data Structures & Algorithms — Semester II · Case Study Project

![Language](https://img.shields.io/badge/Language-C%2B%2B11-blue?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Cross--Platform-lightgrey?style=flat-square)
![Type](https://img.shields.io/badge/Type-Console%20Application-green?style=flat-square)
![Status](https://img.shields.io/badge/Status-Complete-brightgreen?style=flat-square)

---

## Table of Contents

1. [Project Overview](#project-overview)
2. [Problem Statement & Motivation](#problem-statement--motivation)
3. [Data Structures & Algorithms](#data-structures--algorithms)
4. [System Architecture](#system-architecture)
5. [Getting Started](#getting-started)
6. [Module Reference](#module-reference)
7. [Sample Sessions](#sample-sessions)
8. [Preloaded Data](#preloaded-data)
9. [Project Structure](#project-structure)
10. [Design Rationale](#design-rationale)

---

## Project Overview

**Deep Ocean Submersible Simulation** is a console-based C++ application that models the core operational systems of a deep-sea submarine. The simulation covers maintenance record management, emergency procedure logging, sonar signal processing, pilot authorization, dive-hour-based servicing prioritization, acoustic beacon networking, low-noise route optimization, and mission-critical resource allocation.

Each feature of the system is deliberately mapped to a specific data structure or algorithm, demonstrating how theoretical computer science concepts translate into practical, real-world engineering solutions.

> **Academic Objective:** Apply eight fundamental data structures and two canonical algorithms to model a coherent, domain-specific simulation in standard C++11 — without reliance on external libraries.

---

## Problem Statement & Motivation

Traditional submarine management systems suffer from several operational inefficiencies. This project addresses each problem with a targeted algorithmic solution:

| # | Operational Problem | Solution Employed | Complexity Gain |
|---|---|---|---|
| 1 | Maintenance records are slow to query manually | `std::unordered_map` (hash table) | O(n) → **O(1)** avg. lookup |
| 2 | Emergency steps replayed in incorrect order | `std::stack` (LIFO) | Deterministic reverse-order replay |
| 3 | Sonar data processed out of arrival sequence | `std::queue` (FIFO) | Guaranteed in-order processing |
| 4 | Pilot authorization requires full list scan | `std::list` (linked list) | O(1) structural insert/delete |
| 5 | No systematic way to rank submarines for servicing | `std::vector` + `std::sort` | O(n²) → **O(n log n)** |
| 6 | Beacon communication topology is undocumented | Adjacency list graph | Memory-efficient sparse graph |
| 7 | No method to compute the quietest signal route | Dijkstra's Algorithm | Optimal shortest-path guarantee |
| 8 | Critical systems receive resources arbitrarily | `std::priority_queue` (max-heap) | O(log n) priority extraction |

---

## Data Structures & Algorithms

### 1. `std::unordered_map<string, string>` — Maintenance Tracker

| Property | Detail |
|---|---|
| **Type** | Hash Table |
| **Insert / Lookup** | O(1) average |
| **Use Case** | Map part names to their maintenance status |
| **Function** | `maintenanceTracker()` |

The hash table eliminates the need to scan all records on every query. Key–value pairs are stored as `{ part_name → status_string }`, enabling instant retrieval regardless of dataset size.

---

### 2. `std::stack<string>` — Emergency Log

| Property | Detail |
|---|---|
| **Type** | LIFO Stack |
| **Push / Top / Pop** | O(1) |
| **Use Case** | Record emergency steps and replay in reverse (most recent first) |
| **Function** | `emergencyLog()` |

Emergency review procedures require examining the most recently recorded action first. The stack's LIFO ordering enforces this naturally. A temporary copy of the stack is used to display steps non-destructively.

---

### 3. `std::queue<string>` — Sonar Line

| Property | Detail |
|---|---|
| **Type** | FIFO Queue |
| **Enqueue / Dequeue** | O(1) |
| **Use Case** | Buffer and process sonar signals in arrival order |
| **Function** | `sonarLine()` |

Sonar signals must be analyzed in the exact sequence they were received to preserve temporal accuracy. The queue's FIFO discipline guarantees this ordering with minimal overhead.

---

### 4. `std::list<string>` — Pilot Check

| Property | Detail |
|---|---|
| **Type** | Doubly-Linked List |
| **Traversal** | O(n) |
| **Insert / Delete (any position)** | O(1) |
| **Use Case** | Maintain and search the authorized pilot roster |
| **Function** | `pilotCheck()` |

A linked list is appropriate for a roster that may have pilots added or removed at arbitrary positions. The preloaded roster — `{ John, David, Sarah, Alex }` — is traversed linearly to verify authorization.

---

### 5. `std::vector<Submarine>` + `std::sort` — Usage Sorter

| Property | Detail |
|---|---|
| **Type** | Dynamic Array + Comparison Sort |
| **Sort Complexity** | O(n log n) — Introsort (STL implementation) |
| **Use Case** | Rank submarines by dive hours for maintenance scheduling |
| **Function** | `usageSorter()` |

Submarines accumulating the most dive hours require priority servicing. A custom lambda comparator (`diveHours` descending) is passed to `std::sort`, demonstrating idiomatic modern C++.

---

### 6. Adjacency List (`vector<pair<int,int>> graph[20]`) — Beacon Network

| Property | Detail |
|---|---|
| **Type** | Undirected Weighted Graph (Adjacency List) |
| **Space Complexity** | O(V + E) |
| **Use Case** | Model acoustic beacon communication links with noise costs |
| **Function** | `beaconNetwork()` |

Each beacon (node) stores a list of `(neighbor_beacon_id, noise_cost)` pairs. Edges are bidirectional, reflecting symmetric signal propagation. This representation is memory-efficient for sparse networks compared to a full adjacency matrix.

---

### 7. Dijkstra's Algorithm — Noise Optimizer

| Property | Detail |
|---|---|
| **Type** | Greedy Single-Source Shortest Path |
| **Time Complexity** | O((V + E) log V) with a min-heap priority queue |
| **Use Case** | Compute the minimum-noise communication route between two beacons |
| **Function** | `noiseOptimizer()` |

The algorithm treats cumulative noise cost as "distance." A `std::priority_queue` configured as a min-heap efficiently extracts the unvisited beacon with the lowest known cost at each step, guaranteeing an optimal path on non-negative weighted graphs.

---

### 8. `std::priority_queue<pair<int,string>>` — Resource Allocator

| Property | Detail |
|---|---|
| **Type** | Max-Heap Priority Queue |
| **Insert / Extract-Max** | O(log n) |
| **Use Case** | Allocate onboard resources to systems in descending priority order |
| **Function** | `resourceAllocator()` |

Onboard systems such as life support, navigation, and propulsion compete for limited resources. The max-heap ensures the highest-priority system is always served first, with no manual sorting required.

---

## System Architecture

```
┌─────────────────────────────────────────────────────────┐
│              Deep Ocean Submersible Simulation          │
│                        main.cpp                         │
├─────────────────┬───────────────────────────────────────┤
│   Module        │   Data Structure / Algorithm          │
├─────────────────┼───────────────────────────────────────┤
│ Maintenance     │ unordered_map<string, string>         │
│ Emergency Log   │ stack<string>                         │
│ Sonar Line      │ queue<string>                         │
│ Pilot Check     │ list<string>                          │
│ Usage Sorter    │ vector<Submarine> + std::sort         │
│ Beacon Network  │ vector<pair<int,int>> graph[20]       │
│ Noise Optimizer │ Dijkstra's + priority_queue (min-heap)│
│ Resource Alloc. │ priority_queue<pair<int,string>>      │
└─────────────────┴───────────────────────────────────────┘
```

All modules share global state managed within a single `do-while` menu loop in `main()`.

---

## Getting Started

### Prerequisites

- A C++11-compliant compiler (e.g., `g++ 4.8+`, `clang++ 3.3+`)
- No external libraries or package managers required

### Compilation

```bash
g++ main.cpp -o main -std=c++11
```

### Execution

```bash
# macOS / Linux
./main

# Windows
main.exe
```

Upon launch, the main menu is displayed immediately. Enter a number (1–8) to access a module, or `0` to exit.

---

## Module Reference

### Menu Overview

| Option | Module | Data Structure Used | Core Operation |
|:---:|---|---|---|
| `1` | Maintenance Tracker | `unordered_map` | Add / retrieve part status |
| `2` | Emergency Log | `stack` | Record & reverse-replay steps |
| `3` | Sonar Line | `queue` | In-order signal processing |
| `4` | Pilot Check | `list` | Authorization verification |
| `5` | Usage Sorter | `vector` + `sort` | Ranked servicing schedule |
| `6` | Beacon Network | Adjacency list graph | Define communication topology |
| `7` | Noise Optimizer | Dijkstra's Algorithm | Minimum-noise route |
| `8` | Resource Allocator | `priority_queue` | Priority-based allocation |
| `0` | Exit | — | Terminate the program |

---

### Module 1 · Maintenance Tracker

Manages submarine component maintenance records using a hash map.

- **Add Record (`1`):** Provide a part name and status string. The record is stored in O(1).
- **Retrieve Record (`2`):** Provide a part name. The status is returned in O(1), or an error is reported if the part is unregistered.

---

### Module 2 · Emergency Log

Records a sequence of emergency response steps and displays them in reverse order.

- Enter the total number of steps, then input each step sequentially.
- Output is printed from most recent to earliest, supporting last-in-first-reviewed emergency protocols.

---

### Module 3 · Sonar Line

Buffers incoming sonar data and processes it in strict arrival order.

- Input `n` sonar readings; they are enqueued upon entry.
- All readings are dequeued and printed in FIFO order, preserving the original signal sequence.

---

### Module 4 · Pilot Check

Verifies whether a given pilot name appears in the authorized roster.

- **Preloaded Roster:** `John`, `David`, `Sarah`, `Alex`
- Returns `Authorized` or `NOT Authorized` after a linear traversal of the linked list.

---

### Module 5 · Usage Sorter

Generates a maintenance priority list by sorting submarines from highest to lowest dive hours.

- Input submarine count, then each submarine's name and dive hours.
- Sorted output (descending by `diveHours`) serves as the recommended servicing schedule.

---

### Module 6 · Beacon Network

Constructs an undirected weighted graph of acoustic beacon communication links.

- Input the number of connections, then for each: source ID, destination ID, and noise cost.
- The graph is stored as a global adjacency list and consumed by the Noise Optimizer.

> **Note:** Build the beacon network (Module 6) before running the Noise Optimizer (Module 7).

---

### Module 7 · Noise Optimizer

Computes the minimum cumulative noise cost route between two beacons using Dijkstra's algorithm.

- Input a start beacon ID and a destination beacon ID.
- Outputs the minimum route cost, or `No Route Found` if the beacons are disconnected.

---

### Module 8 · Resource Allocator

Allocates onboard resources to submarine systems in descending priority order.

- Input the number of systems, then each system's name and integer priority value.
- Systems are extracted from the max-heap and displayed highest-priority first.

---

## Sample Sessions

### Session 1 — Maintenance Tracker (Option 1)

```
=====================================
 DEEP OCEAN SUBMERSIBLE SIMULATION
=====================================
Enter Choice: 1

--- Maintenance Tracker ---
1. Add Record
2. Retrieve Record
Enter Choice: 1
Enter Part Name: Propeller
Enter Maintenance Status: Scheduled for overhaul — 10 days
Record Added Successfully!

Enter Choice: 1
--- Maintenance Tracker ---
Enter Choice: 2
Enter Part Name: Propeller
Status: Scheduled for overhaul — 10 days
```

---

### Session 2 — Emergency Log (Option 2)

```
--- Emergency Log ---
How many steps to record? 3
Step 1: Seal all hull compartments
Step 2: Activate emergency oxygen reserves
Step 3: Transmit distress beacon signal

Recorded Emergency Steps:
Transmit distress beacon signal
Activate emergency oxygen reserves
Seal all hull compartments
```

> Steps are displayed in reverse — most recently recorded step appears first.

---

### Session 3 — Pilot Check (Option 4)

```
--- Pilot Check ---
Enter Pilot Name: Sarah
Pilot is Authorized.

Enter Pilot Name: Marcus
Pilot is NOT Authorized.
```

---

### Session 4 — Usage Sorter (Option 5)

```
--- Usage Sorter ---
Enter Number of Submarines: 3

Submarine 1 — Name: Neptune  | Dive Hours: 340
Submarine 2 — Name: Titan    | Dive Hours: 510
Submarine 3 — Name: Abyss    | Dive Hours: 220

Maintenance Priority List:
Titan   - 510 Hours
Neptune - 340 Hours
Abyss   - 220 Hours
```

---

### Session 5 — Noise Optimizer (Option 7)

```
# Network: Beacon 1→2 (noise: 4), Beacon 2→3 (noise: 2), Beacon 1→3 (noise: 9)

--- Noise Optimizer ---
Start Beacon: 1
Destination Beacon: 3
Minimum Noise Route Cost = 6
```

> Path `1 → 2 → 3` (cost 4 + 2 = **6**) is preferred over the direct edge `1 → 3` (cost **9**).

---

### Session 6 — Resource Allocator (Option 8)

```
--- Resource Allocator ---
Enter Number of Systems: 3

System Name: Navigation   | Priority: 5
System Name: Life Support | Priority: 10
System Name: Lighting     | Priority: 2

Resource Allocation Order:
Life Support  (Priority 10)
Navigation    (Priority 5)
Lighting      (Priority 2)
```

---

## Preloaded Data

| Module | Preloaded Values |
|---|---|
| **Pilot Check** | `John`, `David`, `Sarah`, `Alex` |
| **All other modules** | Empty — populated interactively at runtime |

---

## Project Structure

```
dsa_finalproject/
├── main.cpp        # Complete source code — single translation unit
├── main            # Compiled binary (macOS / Linux)
├── readme.md       # Reference README (MintChain project)
└── readmee.md      # This document
```

---

## Design Rationale

| Decision | Justification |
|---|---|
| **Single-file architecture** | Maximizes portability and simplifies compilation for an academic submission |
| **Global data structure state** | Allows all menu-driven functions to operate on shared simulation state without parameter threading |
| **Dijkstra with `priority_queue` min-heap** | Achieves O((V+E) log V), outperforming the O(V²) linear-scan variant for larger beacon networks |
| **`std::sort` with lambda comparator** | Demonstrates idiomatic C++11 over a manual O(n²) sort; clearly separates comparison logic from sort mechanics |
| **`std::list` for pilot roster** | Chosen for O(1) positional insert/delete; structurally appropriate for a roster that changes during a mission |
| **No external dependencies** | Ensures the project compiles cleanly on any standard-compliant C++11 toolchain with zero setup |

---

*Deep Ocean Submersible Simulation — DSA Case Study · ITM Skills University · B.Tech CSE 2025–29*
