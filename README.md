# Hamza's CP templates

VS Code snippets as source files. `prefix` is what he types in the editor.

## Src/math

- `primeFactorization.h` - prefix `primeFactorization`
- `primeChecker.h` - prefix `primeChecker`
- `sieve.h` - prefix `sieve` (paste inside main)
- `smallestPrimeFactor.h` - prefix `smallestPrimeFactor` (paste inside main)
- `fastPower.h` - prefix `fastPower`
- `fastPowerMod.h` - prefix `fastPowerMod`
- `fixMod.h` - prefix `fixMod`
- `ModularOperations.h` - prefix `ModularOperations`
- `combinatorics.h` - prefix `combinatorics`
- `factorial.h` - prefix `factorial`
- `summition.h` - prefix `summition`
- `binaryToDecimal.h` - prefix `binaryToDecimal`
- `decimalToBinary.h` - prefix `decimalToBinary`
- `dSum.h` - prefix `dSum`
- `solveEQU.h` - prefix `solveEQU`
- `int128.h` - prefix `int128`
- `randomNumber.h` - prefix `randomNumber`
- `splitmix.h` - prefix `splitmix`

## Src/data-structures

- `seg_tree.h` - prefix `seg_tree`
- `lazy_seg_tree.h` - prefix `lazy_seg_tree`
- `spa_table.h` - prefix `spa_table`
- `fenwick_tree.h` - prefix `fenwick_tree`
- `merge_sort_tree.h` - prefix `merge_sort_tree`
- `orderedSet.h` - prefix `orderedSet`
- `orderedMultiset.h` - prefix `orderedMultiset`
- `trie.h` - prefix `trie`
- `binary_trie.h` - prefix `binary_trie`
- `DSU.h` - prefix `DSU`
- `rollbackdsu.h` - prefix `rollbackdsu`
- `mos_algorithm.h` - prefix `MO's_Algorithm`
- `sack_algorithm.h` - prefix `sack_algorithm`
- `monotonicstack.h` - prefix `monotonicstack`
- `2dpref.h` - prefix `2dpref` (paste inside main)
- `2d_prf_dif.h` - prefix `2d_prf_dif` (paste inside main)

## Src/graph

- `floyd.h` - prefix `floyd`
- `LCA.h` - prefix `LCA`

## Src/strings

- `kmp_build_prefix.h` - prefix `kmp_build_prefix`
- `Z_function.h` - prefix `Z_function`
- `manacher.h` - prefix `manacher`
- `single_hashing.h` - prefix `single_hashing`
- `double_hashing.h` - prefix `hashing`
- `rotateString.h` - prefix `rotateString`

## Src/geometry

- `Geo.h` - prefix `Geo`
- `geo.cpp` - prefix `geo`

## Src/big-integer

- `big_int.h` - prefix `big_int`

## Src/misc

- `tc.cpp` - prefix `tc`
- `dxdy.h` - prefix `dxdy`
- `mpCompare.h` - prefix `mpCompare`
- `leet.cpp` - prefix `leet`
- `inout.h` - prefix `inout` (paste inside main)
- `runtime.h` - prefix `runtime` (paste inside main)
- `assertion.h` - prefix `assertion`
- `fast_scanner.h` - prefix `fast_scanner`
- `bitmaskrules.md` - prefix `bitmaskrules` (notes, not code)
- `temp.cpp` - prefix `temp`

## Notes

Six snippets are statement fragments, not headers: sieve, smallestPrimeFactor, 2dpref, 2d_prf_dif, inout, runtime. Paste them inside main().
Two of them were cut off in the original file and are repaired here: sieve was missing its closing brace, and 2d_prf_dif was missing its opening (the diff array and the query loop), rebuilt as a plain 2D difference array.
Four files still contain the editor tab stop `$1` where a value has to be filled in: ModularOperations, smallestPrimeFactor, leet, inout.
