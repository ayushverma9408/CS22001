# CS22001 — Data Structures and Algorithms Lab

C and C++ implementations of the lab exercises for CS22001.

## Repository structure

```text
CS22001/
├── LAB 1/                 # Introductory algorithms and linked-list exercises
├── LAB 2/                 # Linked-list and circular linked-list exercises
├── DSA_Lab_Separate/      # Separate C++ sorting implementations
├── .gitignore
└── README.md
```

## Topics covered

- Basic sorting and algorithm-time exercises
- Singly linked lists: creation, traversal, reversal and operations
- Circular linked lists
- C++ sorting implementations: selection, insertion and bubble sort

## Working with the code

1. Open the required lab folder.
2. Compile the relevant `.c` file with a C compiler, or the `.cpp` file with a C++ compiler.
3. Run the generated executable locally.

Example:

```bash
gcc "LAB 1/1-a-insertion-sort.c" -o insertion_sort
./insertion_sort
```

For a C++ exercise:

```bash
g++ DSA_Lab_Separate/25_selection_sort.cpp -std=c++17 -o selection_sort
./selection_sort
```

## Notes

- Each source file is kept as an independent lab exercise.
- File and folder names retain the original lab numbering for easy matching with coursework.
- Compiled binaries are not committed; build them locally.

## Language

C · C++
