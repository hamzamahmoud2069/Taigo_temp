# Hamza's CP templates

Every template I use in contests, one idea per file, sorted by topic. Drop a file in, or copy the part you need.

Some files are fragments and start with `// fragment: paste inside main()`: those go inside `main()`, not at the top.

## Structure

```text
Taigo_temp
├── README.md
└── Src
    ├── big-integer
    │   └── big_int.h
    ├── data-structures
    │   ├── 2d_prf_dif.h
    │   ├── 2dpref.h
    │   ├── DSU.h
    │   ├── binary_trie.h
    │   ├── fenwick_tree.h
    │   ├── lazy_seg_tree.h
    │   ├── merge_sort_tree.h
    │   ├── monotonicstack.h
    │   ├── mos_algorithm.h
    │   ├── orderedMultiset.h
    │   ├── orderedSet.h
    │   ├── rollbackdsu.h
    │   ├── sack_algorithm.h
    │   ├── seg_tree.h
    │   ├── spa_table.h
    │   └── trie.h
    ├── geometry
    │   ├── Geo.h
    │   └── geo.cpp
    ├── graph
    │   ├── LCA.h
    │   └── floyd.h
    ├── math
    │   ├── ModularOperations.h
    │   ├── binaryToDecimal.h
    │   ├── combinatorics.h
    │   ├── dSum.h
    │   ├── decimalToBinary.h
    │   ├── factorial.h
    │   ├── fastPower.h
    │   ├── fastPowerMod.h
    │   ├── fixMod.h
    │   ├── int128.h
    │   ├── primeChecker.h
    │   ├── primeFactorization.h
    │   ├── randomNumber.h
    │   ├── sieve.h
    │   ├── smallestPrimeFactor.h
    │   ├── solveEQU.h
    │   ├── splitmix.h
    │   └── summition.h
    ├── misc
    │   ├── assertion.h
    │   ├── bitmaskrules.md
    │   ├── dxdy.h
    │   ├── fast_scanner.h
    │   ├── inout.h
    │   ├── leet.cpp
    │   ├── mpCompare.h
    │   ├── runtime.h
    │   ├── tc.cpp
    │   └── temp.cpp
    └── strings
        ├── Z_function.h
        ├── double_hashing.h
        ├── kmp_build_prefix.h
        ├── manacher.h
        ├── rotateString.h
        └── single_hashing.h
```

## Catalog

| Topic | Files | What is in it |
| --- | --- | --- |
| [Big integers](#big-integers) | 1 | Numbers that do not fit in `long long`. |
| [Data structures](#data-structures) | 16 | Range queries, tries, DSU, and offline tricks. |
| [Geometry](#geometry) | 2 | Points, vectors, lines, and polygons. |
| [Graph](#graph) | 2 | Shortest paths and tree queries. |
| [Math](#math) | 18 | Primes, powers, modular arithmetic, and combinatorics. |
| [Misc](#misc) | 10 | Templates, fast I/O, and small helpers. |
| [Strings](#strings) | 6 | Hashing, KMP, Z, and palindromes. |
| **Total** | **55** | |

### Big integers

`Src/big-integer/`

| File | What it does |
| --- | --- |
| [`big_int.h`](Src/big-integer/big_int.h) | Arbitrary-precision integer on top of `string`: signed add, subtract, multiply, divide, compare, and print. |

### Data structures

`Src/data-structures/`

| File | What it does |
| --- | --- |
| [`2d_prf_dif.h`](Src/data-structures/2d_prf_dif.h) | 2D difference array: apply `q` rectangle updates, then rebuild the grid with a 2D prefix pass. |
| [`2dpref.h`](Src/data-structures/2dpref.h) | Build a 2D prefix-sum grid in two linear passes. |
| [`DSU.h`](Src/data-structures/DSU.h) | Disjoint set union with path compression, union by rank/size, and a live set count. |
| [`binary_trie.h`](Src/data-structures/binary_trie.h) | Binary trie over 31-bit integers: insert and count. |
| [`fenwick_tree.h`](Src/data-structures/fenwick_tree.h) | Fenwick tree (BIT): point add, prefix sum, range sum. |
| [`lazy_seg_tree.h`](Src/data-structures/lazy_seg_tree.h) | Generic segment tree with lazy propagation: range update plus range query, driven by merge/apply lambdas. |
| [`merge_sort_tree.h`](Src/data-structures/merge_sort_tree.h) | Merge sort tree: count elements `<= k` inside a range. |
| [`monotonicstack.h`](Src/data-structures/monotonicstack.h) | Monotonic stack: next and previous smaller/greater index for every element in one pass. |
| [`mos_algorithm.h`](Src/data-structures/mos_algorithm.h) | Mo's algorithm skeleton with the block sort and empty `add`/`rem` hooks to fill in. |
| [`orderedMultiset.h`](Src/data-structures/orderedMultiset.h) | GNU `pb_ds` ordered multiset: `order_of_key`, `find_by_order`, and erase-by-value. |
| [`orderedSet.h`](Src/data-structures/orderedSet.h) | GNU `pb_ds` ordered set: order statistics with erase-by-value. |
| [`rollbackdsu.h`](Src/data-structures/rollbackdsu.h) | DSU with rollback, for offline and segment-tree-over-time problems. |
| [`sack_algorithm.h`](Src/data-structures/sack_algorithm.h) | DSU on tree (small-to-large) template with the `add` hook left open. |
| [`seg_tree.h`](Src/data-structures/seg_tree.h) | Generic segment tree: point update, range query, merge supplied as a lambda. |
| [`spa_table.h`](Src/data-structures/spa_table.h) | Sparse table for idempotent range queries: min, max, gcd, bitwise and. |
| [`trie.h`](Src/data-structures/trie.h) | Lowercase-letter trie: insert a word, count words sharing a prefix. |

### Geometry

`Src/geometry/`

| File | What it does |
| --- | --- |
| [`Geo.h`](Src/geometry/Geo.h) | Full geometry toolkit: points and vectors, angles, lines, segment/ray intersection and distance, polygon area, point-in-polygon, convexity. |
| [`geo.cpp`](Src/geometry/geo.cpp) | Short geometry scratch file: dot, cross, sign, perpendicularity, and orientation helpers. |

### Graph

`Src/graph/`

| File | What it does |
| --- | --- |
| [`LCA.h`](Src/graph/LCA.h) | Binary lifting LCA with kth ancestor and distance between nodes. |
| [`floyd.h`](Src/graph/floyd.h) | Floyd-Warshall all-pairs shortest paths. |

### Math

`Src/math/`

| File | What it does |
| --- | --- |
| [`ModularOperations.h`](Src/math/ModularOperations.h) | Tourist's `Modular` class: full modular arithmetic with inverse and fast power. |
| [`binaryToDecimal.h`](Src/math/binaryToDecimal.h) | Binary string to integer. |
| [`combinatorics.h`](Src/math/combinatorics.h) | `nCr` and `nPr` in `O(r)` with 64-bit integers, no precomputation. |
| [`dSum.h`](Src/math/dSum.h) | Digit sum of a number. |
| [`decimalToBinary.h`](Src/math/decimalToBinary.h) | Integer to binary string. |
| [`factorial.h`](Src/math/factorial.h) | Precompute factorials and inverse factorials, then answer `nCr`/`nPr` mod `MOD`. |
| [`fastPower.h`](Src/math/fastPower.h) | Binary exponentiation (recursive). |
| [`fastPowerMod.h`](Src/math/fastPowerMod.h) | Modular binary exponentiation. |
| [`fixMod.h`](Src/math/fixMod.h) | Modulo that always comes back non-negative. |
| [`int128.h`](Src/math/int128.h) | Fast read and print for `__int128`. |
| [`primeChecker.h`](Src/math/primeChecker.h) | Primality test in `O(sqrt n)`. |
| [`primeFactorization.h`](Src/math/primeFactorization.h) | Trial-division factorization into a map of prime powers. |
| [`randomNumber.h`](Src/math/randomNumber.h) | `mt19937_64` random integer in a range. |
| [`sieve.h`](Src/math/sieve.h) | Sieve of Eratosthenes: all primes up to `N`. |
| [`smallestPrimeFactor.h`](Src/math/smallestPrimeFactor.h) | Smallest-prime-factor sieve, ready for `O(log n)` factorization. |
| [`solveEQU.h`](Src/math/solveEQU.h) | Roots of a quadratic equation. |
| [`splitmix.h`](Src/math/splitmix.h) | SplitMix64 hash for `custom_hash`, the fix for anti-hash tests. |
| [`summition.h`](Src/math/summition.h) | Closed-form sums of `k`-th powers up to `n` in `__int128`. |

### Misc

`Src/misc/`

| File | What it does |
| --- | --- |
| [`assertion.h`](Src/misc/assertion.h) | `Assert(condition, code)` that prints a code and exits. |
| [`bitmaskrules.md`](Src/misc/bitmaskrules.md) | Notes in Arabic on bitwise identities and the bit tricks that keep showing up in problems. |
| [`dxdy.h`](Src/misc/dxdy.h) | `dx`/`dy` arrays for the 8 grid directions. |
| [`fast_scanner.h`](Src/misc/fast_scanner.h) | Buffered fast integer reader. |
| [`inout.h`](Src/misc/inout.h) | `freopen` file I/O for `$1.in` / `$1.out`. |
| [`leet.cpp`](Src/misc/leet.cpp) | LeetCode boilerplate: `class Solution` plus a `main` that runs it. |
| [`mpCompare.h`](Src/misc/mpCompare.h) | Comparator that sorts pairs by their second element. |
| [`runtime.h`](Src/misc/runtime.h) | Chrono timer that prints the elapsed runtime to `stderr`. |
| [`tc.cpp`](Src/misc/tc.cpp) | Main template with the `int tt; while (tt--)` test-case loop. |
| [`temp.cpp`](Src/misc/temp.cpp) | Empty `main` template with fast I/O. |

### Strings

`Src/strings/`

| File | What it does |
| --- | --- |
| [`Z_function.h`](Src/strings/Z_function.h) | Z-array of a string or vector. |
| [`double_hashing.h`](Src/strings/double_hashing.h) | Double polynomial hashing with random bases and `O(1)` substring hashes. |
| [`kmp_build_prefix.h`](Src/strings/kmp_build_prefix.h) | KMP prefix function (the `pi` array). |
| [`manacher.h`](Src/strings/manacher.h) | Manacher: odd palindromes and all palindromes. |
| [`rotateString.h`](Src/strings/rotateString.h) | `<<=` and `>>=` operators that rotate a string. |
| [`single_hashing.h`](Src/strings/single_hashing.h) | Single 64-bit polynomial hashing with a random base. |
