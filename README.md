# Visa Service Center (v1)

A C++ console application that manages the citizens, employees and services of a visa center. Built as university coursework around a hand-written AVL tree and stack.

A later version replaces the tree with a priority queue: [visa-center-priority-queue-V2](https://github.com/mymona-muhisen/visa-center-priority-queue-V2).

## Features

- Add and search for citizens and employees by ID
- Print citizens or employees in order of ID
- List the services of the center and their duration
- Log each add operation with its time, then show the last five or all of them

## Data structures

| Structure | File | Used for |
|---|---|---|
| AVL tree (template) | `AVL.h` | Citizens and employees, with O(log n) insert and search |
| Stack (linked list) | `Stack.h` | Log of procedures, newest first |

The AVL tree handles all four rotation cases (LL, RR, LR and RL). The same template stores both `Citizen` and `Employee`.

## Run locally

Windows only, because the code uses `localtime_s` and `ctime_s`.

1. Clone the repository:
   ```bash
   git clone https://github.com/mymona-muhisen/visa-center-cpp.git
   ```
2. Open `last_HW_Visa.sln` in Visual Studio 2022 with the C++ desktop workload.
3. Build and run with `Ctrl + F5`.

The program adds sample data with short pauses, so the menu takes a few seconds to appear.

## Known limitations

- Option 11 (Exit) does not close the menu yet. Option 6 (delete employee) ends it instead.
- Option 12 (procedures performed at this hour) is listed but not connected to the menu.
- Records entered in the menu are not saved. The files written at the end contain fixed sample data.

## Author

**Mymona Muhisen** · [GitHub](https://github.com/mymona-muhisen) · [LinkedIn](https://www.linkedin.com/in/mymona-muhisen-812384263)
