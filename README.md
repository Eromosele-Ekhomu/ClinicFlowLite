# ClinicFlow Lite

A walk-in clinic patient manager written in **C**. It uses three classic data structures working together: a **hash table**, a **binary search tree** and a **queue**.

Front-desk staff can register patients, find any patient instantly by ID, list everyone alphabetically, and run a fair first-come, first-served waiting line.

Built as the term project for **SENG1050 – Data Structures** at Conestoga College (Fall 2026).

---

## Features

| Menu option | What it does | Data structure |
|---|---|---|
| 1. Register patient | Adds a patient with a 4-digit ID (1000–9999) and a name | Hash table + BST |
| 2. Look up patient by ID | Finds a patient instantly by ID | Hash table |
| 3. List patients alphabetically | Prints every patient A–Z | Binary search tree |
| 4. Check in patient | Adds a patient to the back of the waiting line | Queue |
| 5. Call next patient | Calls the patient at the front of the line | Queue |
| 6. View waiting line | Shows who is waiting, front to back (read-only) | Queue |
| 7. Exit | Frees all memory and closes | All |

Other behaviour:

- **Input validation:** rejects letters, out-of-range IDs, blank names, names over 30 characters and invalid menu choices without crashing.
- **Duplicate protection:** the same ID can't be registered twice, and a patient can't be checked in while already waiting.
- **Clean memory:** every allocation is freed on exit, and each patient record is freed exactly once.

---

## Data Structures

### Hash table: lookup by ID
- 10 buckets, hash function `ID % 10`.
- Collisions are handled with **separate chaining**: each bucket holds a linked list.
- Lookup only searches one bucket, so it's **O(1) on average**.

### Binary search tree: alphabetical list
- Ordered by name with `strcmp`. Smaller names go left; equal or larger names go right, so two patients can share a name.
- Recursive insert, and a recursive **in-order traversal** (left, node, right) prints names A–Z with no separate sorting step.
- Insert is **O(log N)** on average.

### Queue: waiting line
- Linked queue with `Front` and `Back` pointers.
- Check-in adds at the back and call-next removes from the front: strict **FIFO**, both **O(1)**.

### Shared records
Each patient is allocated **once**. The hash table, the tree and the queue each hold their own small nodes that point to that one record, so data is never copied.

```
          Clinic
   ┌────────┼─────────┐
HashTable  BST      Queue
 [0..9]   (by name)  Front → … → Back
   │        │          │
   └────────┼──────────┘
            ▼
   Patient { ID, Name, IsWaiting }   ← one record per patient
```

- The **hash table owns the records** and is the only structure that frees them. The tree and queue free only their own nodes, so nothing is freed twice.
- An `IsWaiting` flag on each patient makes the "already waiting" check O(1), with no search of the queue.

---

## Project Structure

```
ClinicFlowLite/
├── clinic.h      Structs, constants, status codes, prototypes
├── input.h       Input-layer prototypes
├── main.c        Menu loop and user messages
├── input.c       All keyboard input and validation (fgets + sscanf)
├── hashTable.c   Hash table: init, hash, insert (chaining), search, free
├── bst.c         BST: insert by name, in-order print, free
├── queue.c       Queue: enqueue, dequeue, view, free
└── clinic.c      Ties the structures together: register, check in, call next, free
```

Design rule: **data-structure functions never read from the keyboard.** They take arguments and return status codes, and `main.c` decides what to print. All prompting and validation lives in `input.c`.

---

## Build and Run

### Visual Studio (Windows)
1. Open the project in Visual Studio.
2. **Build → Build Solution**.
3. Run from the command line:
   ```
   cd x64\Debug
   ClinicFlowLite.exe
   ```

### GCC (Linux / macOS / MinGW)
```
gcc -std=c11 -Wall *.c -o clinicflow
./clinicflow
```

---

## Sample Run

```
===== ClinicFlow Lite =====
1. Register patient
2. Look up patient by ID
3. List patients alphabetically
4. Check in patient
5. Call next patient
6. View waiting line
7. Exit
Enter your choice: 1
Enter patient ID (1000-9999): 4521
Enter patient name: Kemi Bello
Patient 4521 (Kemi Bello) registered.

Enter your choice: 2
Enter patient ID (1000-9999): 4521
Found: ID: 4521  Name: Kemi Bello

Enter your choice: 4
Enter patient ID (1000-9999): 4521
Patient 4521 checked in.

Enter your choice: 6
Waiting line (front to back):
  1. ID: 4521  Name: Kemi Bello

Enter your choice: 7
Freeing memory and exiting. Goodbye!
```

---

## Limitations and Next Steps

- Data is kept in memory only; it isn't saved when the program closes.
- Patients can't be edited or removed after registering.
- Name ordering uses `strcmp`, so it's case-sensitive.

Ideas for future versions: save and load patients from a file, add a priority (urgent) queue, and keep a visit history.

---

## What I Learned

- Choosing the right data structure for each job: a hash table for fast lookup, a BST for keeping data ordered, and a queue for fairness.
- Sharing one record between several structures, and deciding which structure **owns** and frees it.
- Manual memory management in C with `malloc` and `free`, with no leaks and no double frees.
- Safe input handling with `fgets` and `sscanf` instead of `scanf`.
- Keeping code modular: a separate input layer, one file per data structure, and status codes instead of printing inside data functions.

---

## Author

**Eromosele Ekhomu**, Software Engineering Technician, Conestoga College
GitHub: [Eromosele-Ekhomu](https://github.com/Eromosele-Ekhomu)

Built for SENG1050 – Data Structures, with AI assistance used as a learning and coding aid (permitted by the course).
