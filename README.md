# Tree-Indexed VectorStore (CO2003 - Assignment 2)

A C++ implementation of self-balancing tree data structures (**AVL Tree** and **Red-Black Tree**) designed from scratch to construct a dual-indexed in-memory **VectorStore** (vector database) for high-dimensional semantic search and accelerated nearest neighbor queries. Developed as Assignment 2 for the **Data Structures and Algorithms (CO2003)** course at Ho Chi Minh City University of Technology (HCMUT - VNU-HCM), Semester 251.

## Overview

Modern vector search engines often suffer from the "curse of dimensionality" during exhaustive linear scans. This project designs a coordinated dual-tree indexing mechanism that dramatically prunes the search space using metric bounds and norm filtering:

### 1. AVL Tree (`AVLTree<K, T>`) — Primary Distance Index
- **Balance Invariant**: Guarantees that the height difference between subtrees (balance factors: `LH = -1`, `EH = 0`, `RH = 1`) never exceeds 1.
- **Operations**: $O(1)$ single/double rotations (`rotateLeft`, `rotateRight`), $O(\log n)$ insertion, rebalancing on node deletion, and in-order traversal by distance.
- **Primary Role**: Indexes `VectorRecord` entries by their Euclidean distance relative to a designated `referenceVector`. The tree is centered around a `rootVector` whose distance is closest to the average distance of all vectors in the store.

### 2. Red-Black Tree (`RedBlackTree<K, T>`) — Secondary Norm Index
- **Color Invariants**: Strict maintenance of 5 Red-Black properties, black-height invariants, and case-by-case rebalancing (Cases 1–4 for insertion, Cases 1–5 for double-black deletion).
- **Operations**: $O(\log n)$ search, insert, delete, and logarithmic range boundaries (`lowerBound`, `upperBound`).
- **Secondary Role**: Indexes vectors by their Euclidean norm ($\|\vec{v}\|$), enabling efficient interval queries on vector magnitudes.

### 3. Coordinated VectorStore Search Engine (`VectorStore`)
- **Two-Stage Top-$k$ Nearest Neighbor Search (`topKNearest`)**:
  - **Stage 1 (Candidate Pre-Filtering)**: Computes the query norm $n_q = \|\vec{q}\|$ and estimates a search radius $D$ via `estimateD_Linear(query, k)`. Queries the Red-Black Tree with `lowerBound(nq - D)` and `upperBound(nq + D)` to extract a candidate subset of size $m$ ($m \ll n$).
  - **Stage 2 (Exact Distance Evaluation & Ranking)**: Computes exact pairwise metric distances (Cosine, Euclidean, or Manhattan) only on the $m$ candidates and selects the top-$k$ nearest neighbors in $O(\log n + m \cdot d + m \log k)$ time complexity.
- **Multi-Type Range & Spatial Queries**:
  - `rangeQueryFromRoot`: Distance window `[minDist, maxDist]` relative to the reference vector in $O(k)$ time.
  - `rangeQuery`: Radius search under arbitrary metrics in $O(n \cdot d)$.
  - `boundingBoxQuery`: High-dimensional bounding box query in $O(n)$.
- **Dynamic Re-rooting & Tree Reconstruction**:
  - Automatically identifies new root vectors when the mean distance shifts.
  - Recursively rebuilds a globally balanced AVL tree in $O(n \log n)$ time whenever `setReferenceVector` is invoked.

## Project Structure

```text
.
├── include/
│   ├── main.h                                  # Allowed standard library includes
│   ├── utils.h                                 # Exception classes & helper definitions
│   └── VectorStore.h                           # Header & template declarations for AVLTree, RedBlackTree, VectorStore
├── src/
│   ├── main.cpp                                # Test runner & verification entry point
│   └── VectorStore.cpp                         # Implementation of VectorStore methods & algorithms
├── specs/
│   ├── _251_CO2003___DSA__Assignment_2_EN.pdf  # Assignment specification (English)
│   └── _251_CO2003___DSA__Assignment_2_VI.pdf  # Assignment specification (Vietnamese)
├── .gitignore                                  # Git ignore rules
├── LICENSE                                     # MIT License
├── README.md                                   # Project documentation
└── run.sh                                      # Build and run script
```

## Getting Started

### Prerequisites

- A C++ compiler supporting **C++17** (e.g., `g++` or `clang++`).

### Build & Run

Compile and execute the program using `g++`:

```bash
g++ -o main src/main.cpp src/VectorStore.cpp -I include -std=c++17
./main
```

Or execute the provided shell script:

```bash
bash run.sh
```

## License

This project is licensed under the [MIT License](LICENSE).
