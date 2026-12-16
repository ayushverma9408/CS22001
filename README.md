# CS22001 — Data Structures and Algorithms Lab

> Coursework repository for the CS22001 Data Structures and Algorithms laboratory.

This repository contains the C lab exercises currently organised by lab sheet. The original lab numbering is preserved so that programs remain easy to match with the course material.

## Repository layout

```text
CS22001/
├── LAB 1/
│   ├── 1-a-insertion-sort.c
│   ├── 1-b-algo-time.c
│   └── 2-*.c                 # Singly linked-list exercises
├── LAB 2/
│   ├── 1-*.c                 # Linked-list operations
│   └── 2-*.c                 # Circular linked-list operations
├── .gitignore
└── README.md
```

## Topics

| Lab | Topics |
|---|---|
| Lab 1 | Insertion sort, algorithm timing, singly linked lists, list reversal |
| Lab 2 | Linked-list operations and circular linked lists |

## Compile and run

A C compiler such as GCC is required. Run commands from the repository root:

```bash
gcc "LAB 1/1-a-insertion-sort.c" -std=c11 -Wall -Wextra -o insertion_sort
./insertion_sort
```

Compile another exercise by replacing the source-file path and executable name. On Windows, run the generated `.exe` file.

## Repository conventions

- Keep each lab question in its own source file.
- Preserve the original lab/question numbering.
- Use descriptive names for any newly added files.
- Do not commit compiled executables or temporary IDE files.
- Add a short comment describing each new exercise.

## Status

This repository contains the exercises currently committed to Labs 1 and 2. More exercises can be added as the course progresses.

## Language and tools

- **Language:** C
- **Compiler:** GCC / any C11-compatible compiler
