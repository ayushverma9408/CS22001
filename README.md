# CS22001 — Data Structures and Algorithms Laboratory

<p align="center">
  <strong>National Institute of Technology Silchar</strong><br>
  B.Tech. Computer Science and Engineering · Third Semester
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Course-CS22001-blue?style=for-the-badge" alt="Course code">
  <img src="https://img.shields.io/badge/Repository-Laboratory%20Work-informational?style=for-the-badge" alt="Laboratory repository">
  <img src="https://img.shields.io/badge/Status-In%20Progress-orange?style=for-the-badge" alt="In progress">
</p>

## About

This repository contains laboratory assignments, practical implementations, explanations, and experiment results for **Data Structures and Algorithms Laboratory (CS22001)**.

**Repository focus:** Implementing fundamental data structures, tree and graph algorithms, sorting, searching, and algorithmic problem-solving through lab exercises.

**L–T–P–C:** `0-0-3-1.5`  
**Prerequisite:** Not specified in the published syllabus excerpt  
**Implementation in this repository:** C++17 for Lab 2 onward; original Lab 1 C files retained

## Official syllabus (NIT Silchar)

The published third-semester Professional Core Laboratory syllabus specifies the following learning areas:

- Design and implement linear data structures: singly, doubly, and circular linked lists with standard operations.
- Implement stacks and queues using arrays and linked lists.
- Construct and traverse tree and graph data structures using recursive and non-recursive techniques.
- Work with balanced trees and multiway trees.
- Apply Insertion, Selection, Merge, Quick, Heap, Counting, and Bucket sort.

## Repository practice coverage

The lab index below documents the assignments and practice work currently organized in this repository, including BST/AVL/B-Tree operations, graph traversals, MST algorithms, and sorting implementations. This practical index is kept separate from the official syllabus summary.

## Repository structure

The repository is organized according to its existing lab folders and practical groupings.

```text
CS22001/
├── LAB 1/ ... LAB 12/
│   ├── question-wise source files
│   └── README.md
└── README.md
```

## Lab index

| [Lab 1](./LAB%201) | Introductory algorithms, sorting and linked-list exercises | Original C source files retained |
| [Lab 2](./LAB%202) | Singly linked-list deletion; circular linked-list water-tank system | C++ solutions |
| [Lab 3](./LAB%203) | Polynomial addition using SLL; doubly linked-list operations | C++ solutions |
| [Lab 4](./LAB%204) | Infix-to-postfix conversion; postfix evaluation | C++ solutions |
| [Lab 5](./LAB%205) | Circular queue; min-priority queue | C++ solutions |
| [Lab 6](./LAB%206) | BST traversals and height; ordered-set application | C++ solutions |
| [Lab 7](./LAB%207) | AVL insertion/deletion and rank-based application | C++ solutions |
| [Lab 8](./LAB%208) | Array reversal in groups; shifted QR algorithm | C++ solutions |
| [Lab 9](./LAB%209) | B-Tree insertion, deletion, borrowing, merging and root contraction | Practice template; verify against official sheet |
| [Lab 10](./LAB%2010) | Minimum spanning trees: Prim's and Kruskal's algorithms | C++ solutions and explanations |
| [Lab 11](./LAB%2011) | Heap Sort, Randomized Quick Sort and Merge Sort | C++ solutions and traces |
| [Lab 12](./LAB%2012) | BFS and DFS with edge classification | C++ solutions and traversal traces |
| Labs 13 onward | To be added from original lab sheets | Pending source questions |

## What each lab folder contains

Where relevant to the experiment, lab documentation includes:

- Original problem statement and question numbering.
- Complete, readable, and runnable source files.
- Step-by-step explanation of the approach and important concepts.
- Sample input/output, observations, or screenshots of results.
- Diagrams, plots, or visualizations where they improve understanding.
- Time and space complexity for algorithmic programs.
- Common mistakes, edge cases, and viva questions with answers.

## Setup and running programs

```bash
g++ -std=c++17 -Wall -Wextra -pedantic path/to/file.cpp -o program
./program
```

## Repository conventions

- C++17 is the standard for Lab 2 onward; Lab 1's original C files are retained.
- Each question is kept in an independent source file wherever practical.
- Lab 9's B-Tree practice template is explicitly marked for confirmation against the original assignment sheet.
- Original lab numbering and question framing are preserved.

- Preserve original assignment numbering and wording wherever possible.
- Keep each question or experiment in a separate file when practical.
- Document assumptions whenever an assignment sheet leaves implementation details unspecified.
- Do not mark an experiment complete until its source, explanation, and result have been checked.

## Author

**Ayush Verma**  
B.Tech. Computer Science and Engineering · NIT Silchar

---

<p align="center">
  <sub>CS22001 · Laboratory coursework · NIT Silchar</sub>
</p>
