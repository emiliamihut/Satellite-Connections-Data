# README

## Overview

This program processes satellite data given as frequencies and names, builds a binary tree structure from them, and supports various operations such as printing the tree levels, decoding binary codes into satellite names, encoding satellite names into binary codes, and finding the lowest common ancestor of a set of satellites.

---

## Data Structures and Variables

### SatelliteNode

- Represents a node in the binary tree, either a leaf (a satellite) or an internal node.
- Fields:
  - `frequency` (int): Stores the frequency of the satellite for leaves; sum of children's frequencies for internal nodes.
  - `name` (char array): Stores satellite name for leaves; concatenated names of child nodes for internal nodes.
  - `left` and `right` (SatelliteNode *): Pointers to left and right child nodes.


### heap_t

- Custom min-heap structure tailored for managing pointers to SatelliteNode.
- Fields:
  - `SatelliteNode **arr`: Dynamic array storing pointers to SatelliteNode nodes.
  - `size` (int): Current number of nodes stored in the heap.
  - `capacity` (int): Capacity of the array, doubles as needed during insertion.

### Queue and QueueNode

- Implements a simple linked-list queue to facilitate breadth-first traversal for printing the tree.
- `QueueNode` stores a pointer to a SatelliteNode and a pointer to the next queue node.
- `Queue` keeps track of the front and rear of the queue.
  
Used to process nodes level-by-level when printing.

---

## Variables Used

- `heap`: A pointer to the heap structure managing the SatelliteNode pointers during tree construction.
- `root`: Pointer to the root SatelliteNode of the fully constructed tree.
- `code`: Character array buffer used to build or store binary encoding (code strings).
- `nodes`: Array of SatelliteNode pointers used in LCA queries to hold nodes for which we want to find the common ancestor.
- `freq`, `name`: Variables used during input reading for satellite frequency and name.
- `M`: Number of queries or satellites to process in various command options.

---

### 1. Heap Creation and Management

- Implemented a min-heap specialized for SatelliteNode pointers to sort satellites by frequency ascending.
- Heap operations:
  - `heap_create()`: Initializes the heap with capacity 5 (to save memory initially) and zero elements.
  - `heap_insert()`: Adds a SatelliteNode pointer, resizing array if needed, and fixes heap property upwards.
  - `heap_pop()`: Removes the smallest element (root), replaces it with last element, and fixes heap property downwards.
  - `heap_top()`: Retrieves the smallest element without removal.
- The heap enables efficient retrieval of the two lowest-frequency nodes for merging.

### 2. Creating Tree Nodes

- **Leaf nodes**: Created from input satellites with frequency and name.
- **Parent nodes**: Created by merging two nodes:
  - Frequency is sum of child frequencies.
  - Name is concatenation of child names, ordered first by frequency, then lexicographically by name as tie-breaker.
  
This bottom-up merging process continues until only one node remains in the heap — the root of the complete tree.

### 3. Printing the Tree (`-c1` option)

- Implements BFS traversal using a queue:
  - Enqueue root.
  - While queue not empty, determine number of nodes at current level.
  - Dequeue exactly that many nodes, printing their frequency and name.
  - Enqueue their children if any.
- This produces a level-order representation of the tree structure.

### 4. Decoding Binary Codes to Satellite Names (`-c2` option)

- For each binary code string:
  - Traverse tree: '0' means go left, '1' means go right.
  - When reaching a leaf node, print its name, then reset to root.
- This simulates reading an encoded bitstream and decoding satellite names.

### 5. Encoding Satellite Names to Binary Codes (`-c3` option)

- For each satellite name in input:
  - Recursively search the tree for a leaf node with that name.
  - Build a code string along the path (0 for left, 1 for right).
  - Print the accumulated code string.
- The recursive `find_node()` function optionally builds this code during search.

### 6. Finding Lowest Common Ancestor (`-c4` option)

- Given a set of satellite names:
  - Find their nodes in the tree.
  - Compute the lowest common ancestor (LCA) pairwise for all nodes.
  - Print the name of the LCA node.
- The LCA algorithm is a standard recursive approach checking left and right subtrees for presence of target nodes.

---

## Design Decisions and Notes

- Used the structures/functions provided in the laboratories solved during the semester
- Initial heap capacity of 5 chosen to balance initial memory usage and resizing frequency.
- Error handling done via `DIE` macro, which prints error and exits immediately if a fatal condition occurs.
- Memory allocation carefully checked to avoid leaks or crashes.
- BFS queue implemented via linked list to simplify dynamic sizing and avoid fixed-size arrays.
- The tree is a classic binary tree built by combining nodes with smallest frequencies iteratively.
- The design supports four distinct command modes, facilitating different query types over the same tree structure.

---

## Summary

The program builds a binary tree based on satellite frequency data, then supports:

- Printing the tree by levels,
- Decoding binary strings into satellite names,
- Encoding satellite names into their binary paths,
- Finding common ancestors of satellite sets.


