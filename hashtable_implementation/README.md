# C++ hash table

A templated hash table that never rehashes. When the current table gets too full, it links a new one with twice as many buckets and sends new items there. A small in-memory database uses it, together with a binary search tree, to index its rows.

This was a programming assignment for COMP2012 at HKUST. The class interfaces, the hash function and the numbered cases in `main.cpp` came with the assignment. I wrote the implementations in the `.tpp` files, and later added `test.cpp` and fixed the bugs it found.

## How it grows

```text
head                                    current
[ 4 buckets ] -> [ 8 buckets ] -> [ 16 buckets ]
                                    new items go here
```

| Operation | What happens |
| --- | --- |
| `insert` | Checks every table for a duplicate, then adds to the current one. Links a table twice the size if the load factor would reach the limit. |
| `exists` | Looks in one bucket per table, starting at the head. |
| `remove` | Erases the item and unlinks its table if that leaves it empty. The head table always stays. |

Because each table doubles in size, there are only O(log n) of them. No single insert has to move every item, but the price is that a lookup may check several tables instead of one. Collisions within a table use separate chaining.

## The database on top

`Table` stores rows with typed columns. Each column has an index that maps a value to a hash table of the rows containing it, so a filter doesn't have to scan every row:

```cpp
Table table;
table.addPrimitiveColumn<string>("name", "none");
table.addListColumn<string>("tags", {});
table.addEntry(Entry()
    .setPrimitiveField<string>("name", "Ada")
    .addItemToListField<string>("tags", "math"));

Table result = table.filter<string>("tags") == "math";
```

## Build and test

You need `g++` and `make`.

```bash
make test              # self-checking tests
make && echo 9 | ./pa3 # one of the 18 assignment cases
```

On Linux, the build turns on AddressSanitizer, UndefinedBehaviorSanitizer and LeakSanitizer. The tests compare 20,000 random operations with `std::set` and check copying, assignment, tree ranges and filters.

## Files

| File | Contents |
| --- | --- |
| `hashtable.h`, `hashtable.tpp` | The hash table |
| `bst.h`, `bst.tpp` | Search tree with range queries |
| `basefield.h`, `basefield.tpp`, `entry.h` | Typed fields and rows |
| `table.h`, `table.tpp` | Columns, indexes and filters |
| `hash.h` | Hash functions |
| `main.cpp`, `test.cpp` | Assignment cases and tests |
