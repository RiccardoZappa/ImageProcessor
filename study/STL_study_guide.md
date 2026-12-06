# C++ STL Study Guide — Jane Street prep

How to use each section: **read "What to know" → type the code yourself (don't paste) → write down
every `// PREDICT` before running → read the traps → answer the quiz from memory.**

Build & run (Developer PowerShell, in `C:\ImageProcessor\SLAM`):

```
cmake --build out/build/x64-debug; if ($?) { .\out\build\x64-debug\Slam.exe }
```

---

## 0. Master Big-O cheat sheet (learn this table by heart)

| Container | Access / lookup | Insert | Erase | Min / max | Ordered? | Iterators stable? |
|---|---|---|---|---|---|---|
| `vector` | `[i]` O(1); find O(N) | back O(1) amortized; middle O(N) | back O(1); middle O(N) | O(N) | no | **no** (reallocation, shifts) |
| `deque` | `[i]` O(1); find O(N) | front/back O(1); middle O(N) | front/back O(1); middle O(N) | O(N) | no | references yes on front/back push; iterators no |
| `list` | find O(N), no `[i]` | O(1) with iterator | O(1) with iterator | O(N) | no | **yes** (except erased one) |
| `map` / `set` | O(log N) | O(log N) | key O(log N); iterator O(1) amortized | **O(1)** `begin` / `rbegin` | **yes** | **yes** |
| `multiset` / `multimap` | O(log N) | O(log N) | `erase(key)` O(log N + count); iterator O(1) am. | O(1) | yes | yes |
| `unordered_map` / `set` | **O(1) avg**, O(N) worst | O(1) amortized | O(1) avg | O(N) | **no** | references yes; iterators no on rehash |
| `priority_queue` | top only, O(1) | O(log N) | pop top O(log N); arbitrary: **impossible** | top O(1) (one end only) | no | no iterators |
| `stack` / `queue` | top/front O(1) | O(1) | O(1) | — | — | — |

Algorithms: `sort` O(N log N) · `stable_sort` O(N log N) · `nth_element` O(N) avg ·
`lower_bound` on a sorted **vector** O(log N) · `min_element` / `accumulate` / `find_if` O(N) ·
BFS/DFS O(V+E) · Dijkstra O((V+E) log V) · Bellman-Ford O(V·E).

**How to justify a choice in the interview — always this shape:**
> "I need *operation X* to be fast. X needs *property* (lookup by key / ordering / FIFO / stable handle),
> so I use *container*, which gives X in *Big-O*. The trade-off is *cost*."

Sections 1 (`vector`) and 2 (`unordered_map`) are in the chat history; their Big-O is in the table above.

---

## 0b. Which container for which job (read this before every exercise)

### Step 1: the "I need…" table

Read the problem and ask: **which operation happens most, and what property does it need?**

| I need… | Choose | Why (the sentence you say out loud) |
|---|---|---|
| A list of things, access by index, iterate, sort | `vector` | Default. Contiguous memory, so it's cache-friendly, `[i]` is O(1), and `sort` needs random access. |
| Fixed size known up front (26 letters, 4 directions) | `array` / `vector<int>(n)` | No hashing, O(1) index, smallest constant. |
| **Dictionary / fast lookup by key**, order doesn't matter | `unordered_map` | O(1) average find/insert/erase. |
| "Have I seen this before?" / dedupe | `unordered_set` | O(1) average membership test. |
| Lookup by key **and** sorted order / min-max that changes / "closest key ≤ x" / range | `map` / `set` | O(log N) everything, O(1) `begin`, plus `lower_bound`/`upper_bound`. |
| The same, but **duplicates** allowed | `multiset` / `multimap` | Same, and it keeps every copy. |
| Repeatedly take the **smallest/largest**, never remove arbitrary items | `priority_queue` | O(log N) push/pop, O(1) top, simpler and faster than `set`. |
| Process in **arrival order** (FIFO) | `queue` | O(1) push back / pop front. |
| Process the **most recent first** (LIFO): undo, nesting, brackets | `stack` (or `vector` used as a stack) | O(1) push/pop at the top. |
| Add/remove at **both ends** (a sliding window) | `deque` | O(1) at front and back. |
| Remove from the **middle by handle**, other handles must stay valid | `list` + `unordered_map<key, list::iterator>` | O(1) erase/splice, and iterators are never invalidated. |
| Data never changes, many lookups | sorted `vector` + `lower_bound` | O(log N) lookup with better cache use than `map`. |

### Step 2: one card per container

#### `vector`: the default
- **What it is:** a resizable array in one contiguous block.
- **Pick it when:** you need indices, iteration or sorting, or you only add/remove at the back. If unsure, start here.
- **Avoid when:** you insert/erase in the middle or front (O(N) shift), or you store pointers/iterators into it while it grows (they're invalidated on reallocation).
- **Classic problems:**
  - *Merge intervals:* sort by start, then one sweep. `sort` needs random access, so use a vector.
  - *Prefix sums / range-sum queries:* `pre[i+1] = pre[i] + a[i]`, so each query is O(1).
  - *Two pointers on sorted data* (pair with target sum, container with most water).
  - *Graph adjacency list:* `vector<vector<int>>` when nodes are 0..N-1.
  - *DP tables:* `vector<vector<int64_t>> dp(n, vector<int64_t>(m))`.

#### `array<T, N>`
- **What it is:** a fixed-size C array with an STL interface, stored on the stack.
- **Classic problems:** letter counts `array<int, 26>` for anagram checks, which is faster than `unordered_map<char,int>`. Grid directions `array<pair<int,int>,4>`.

#### `unordered_map` / `unordered_set`: dictionary and "seen?"
- **What it is:** a hash table with O(1) average lookup and no ordering.
- **Pick it when:** you look things up by an exact key (id, name, value) and never need "the smallest" or "the next one after x".
- **Avoid when:** you need sorted iteration, min/max or nearest key (use `map`). It also has no hash for `pair<int,int>` out of the box: either write a hash, encode the pair into one `int64_t`, or use `map`.
- **Classic problems:**
  - *Two Sum:* `value → index`. For each x, check whether `target - x` was seen. That turns O(N²) into O(N).
  - *Frequency counting:* first unique character, top-K frequent (count with a map, then use a heap).
  - *Group anagrams:* `sorted word → vector<string>`.
  - *Subarray sum equals K:* `prefix sum → how many times seen`, O(N).
  - *Longest substring without repeats:* `char → last index`.
  - *Longest consecutive sequence:* put everything in an `unordered_set` and only start counting at x when x-1 is absent. O(N).
  - *Your problems:* order id → locator (P1), key → value and value → count (P3).

#### `map` / `set`: ordered dictionary
- **What it is:** a balanced binary search tree (red-black) that keeps keys sorted.
- **Pick it when:** you need any of: the min/max while items come and go, "first key ≥ x" or "last key ≤ x", or iteration in sorted order.
- **Avoid when:** you only do exact lookups (unordered is O(1) instead of O(log N)), or you only ever need the top (a heap is simpler).
- **Classic problems:**
  - *Order book price levels:* best bid is `begin()`, and matching walks levels in price order (P1).
  - *Calendar booking / no overlaps:* `map<start, end>`. Check the neighbours of `lower_bound(start)` (P5, capacity 1).
  - *Max concurrent meetings / capacity K:* `map<time, delta>` with +1 at start and -1 at end, then sweep in order (P5).
  - *Time-based key-value store:* `map<timestamp, value>`. "Value at time t" is `upper_bound(t)` then `prev`.
  - *Leaderboard / ranking:* scores kept sorted while they change.

#### `multiset` / `multimap`: ordered, with duplicates
- **What it is:** like `set`/`map`, but equal keys may appear several times.
- **Pick it when:** you need the ordered behaviour **and** removal of arbitrary values that can repeat.
- **Trap:** `ms.erase(value)` removes **all** copies. Use `ms.erase(ms.find(value))`.
- **Classic problems:**
  - *Sliding-window median* (P4): two multisets, low and high halves. Elements leaving the window must be removed, which a heap can't do.
  - *Sliding-window max/min with arbitrary updates:* `*rbegin()` / `*begin()`.
  - *Stock price with corrections:* `map<time, price>` plus `multiset<price>` for the current max/min.

#### `priority_queue`: always give me the best one
- **What it is:** a binary heap inside a vector. You can only see and remove the top.
- **Pick it when:** you repeatedly take the min or max and items are only added. You never need to remove a specific item or iterate in order.
- **Avoid when:** you need cancel/remove arbitrary or sorted iteration (use `set`, or lazy deletion).
- **Classic problems:**
  - *Dijkstra:* next closest node, O((V+E) log V).
  - *K largest elements:* a **min**-heap of size K, popping when its size exceeds K. O(N log K).
  - *Merge K sorted lists/streams:* heap of the current head of each list. O(N log K).
  - *Meeting rooms II (minimum rooms):* sort by start, keep a min-heap of end times.
  - *Event simulation / task scheduler:* next event by timestamp.
  - *Median of a stream (insert only):* two heaps. Compare with the sliding window above, which needs removal and therefore multisets. Interviewers like this contrast.

#### `deque`: double-ended queue
- **What it is:** a vector you can also push/pop at the **front** in O(1). Internally it's a set of fixed-size blocks plus an index of pointers to them, so growing at either end never moves existing elements. `[i]` is still O(1).
- **Pick it when:** items enter at one end and leave at the other, or you need both ends. In practice that means **a window over time or over indices**.
- **Avoid when:** you insert in the middle (O(N)), or you only use the back (use `vector`, which is faster).
- **Classic problems:**
  - *Sliding window maximum:* a **monotonic deque** of indices. Pop at the back anything ≤ the new value, pop at the front anything out of the window. Front = max. O(N) total.
  - *"Last X seconds" stats* (P4, rate limiter, hit counter): `push_back` new events, `pop_front` while the front is older than `now - window`, and maintain running sums as you go.
  - *0-1 BFS:* edge weight 0 → `push_front`, weight 1 → `push_back`.
  - It's also the default container underneath `std::queue` and `std::stack`.

#### `stack`: most recent first (LIFO)
- **What it is:** an adapter (over `deque` by default) exposing only `push`, `top` and `pop`.
- **Pick it when:** the most recently opened thing must be closed first.
- **Classic problems:**
  - *Valid parentheses:* push openers, pop on a closer and check it matches.
  - *Evaluate an expression / Reverse Polish notation.*
  - *Monotonic stack:* next greater element, daily temperatures, largest rectangle in histogram, O(N).
  - *Iterative DFS.*
  - *Nested transactions / undo* (P3): a stack of undo-log frames. Begin = push, rollback = pop and replay, commit = merge into the frame below. In practice use a `vector` as the stack so you can see all frames.

#### `queue`: arrival order (FIFO)
- **What it is:** an adapter exposing `push` (back), `front` and `pop` (front).
- **Pick it when:** things are processed in the order they arrived or were discovered.
- **Classic problems:**
  - *BFS shortest path on an unweighted graph/grid:* rotting oranges, word ladder, knight moves. FIFO gives the fewest-edges distance.
  - *Kahn's topological sort:* a queue of nodes with in-degree 0.
  - *Producer/consumer buffers.*

#### `list`: stable handles
- **What it is:** a doubly linked list. Each node is allocated separately, so nodes never move.
- **Pick it when:** you hold iterators to elements and must erase/move them in O(1) while the others stay valid.
- **Avoid when:** almost everything else. There's no `[i]`, and iteration is slow because of cache misses.
- **Classic problems:**
  - *LRU cache:* `list<pair<K,V>>` in recency order plus `unordered_map<K, list::iterator>`. `get` = find + `splice` to the front, both O(1).
  - *Order book FIFO queue at one price* (P1): cancel by id in O(1) through the stored iterator.
  - *LFU cache:* one list per frequency.

### Step 3: famous combinations (most hard parts are one of these)

| Problem | Combination | Why each piece is there |
|---|---|---|
| LRU cache | `list` + `unordered_map<key, list::iterator>` | The map finds in O(1); the list reorders and evicts in O(1). |
| Order book (P1) | `unordered_map<id, Locator>` + `map<price, Level{list<Order>}>` | Cancel by id O(1); best price O(1); FIFO in a level with O(1) cancel. |
| Sliding-window median (P4) | `deque` (expiry) + 2 `multiset` | The deque knows what leaves; the multisets give the median with arbitrary removal. |
| Time-window VWAP (P4) | `deque` + running `sum(px*qty)`, `sum(qty)` | Each trade is added once and removed once, so O(1) amortized. |
| Top-K frequent | `unordered_map` count + min-heap of size K | Count in O(N); select in O(N log K). |
| Dijkstra | `vector<vector<pair>>` + `priority_queue` + `vector<dist>` | Adjacency list; next closest; best distance so far. |
| Interval scheduler (P5) | `map<start, end>` or `map<time, delta>` | Neighbour checks / sorted sweep. |
| Nested transactions (P3) | `unordered_map` store + `vector<vector<pair<Key, optional<Value>>>>` | O(1) ops; each frame stores the old values needed to undo. |

**Rule of thumb:** start from `vector` and `unordered_map`. Switch to `map`/`set` the moment you hear "smallest", "largest", "next", "previous", "range" or "in order". Switch to `deque` when you hear "window" or "last N seconds", and to `list` when you hear "cancel/remove by id in O(1)" together with "keep order".

---

## 3. `std::map` / `std::set` / `std::multiset` — the most important section

### What to know
- **Red-black tree** (balanced binary search tree). Height is always O(log N), so every search walks
  O(log N) nodes. Each element is its own heap node.
- Keys are **always sorted**. The tree caches its leftmost and rightmost nodes, so `begin()` (min)
  and `rbegin()` (max) are **O(1)**.
- Nodes never move: iterators/references stay valid until *that* element is erased.
- `set` = only keys. `map` = key → value. `multiset` / `multimap` = duplicate keys allowed.

### Big-O

| Operation | Cost | Why |
|---|---|---|
| `find`, `contains`, `count` (map/set) | O(log N) | walk down the tree |
| `insert`, `emplace`, `try_emplace`, `operator[]` | O(log N) | search + O(1) rotations |
| `erase(key)` | O(log N) | search + unlink |
| `erase(iterator)` | O(1) amortized | no search needed |
| `begin()` / `rbegin()` (min / max) | O(1) | cached |
| `lower_bound`, `upper_bound`, `equal_range` | O(log N) | tree search |
| `++it` / `--it` | O(1) amortized | in-order neighbour |
| Iterate K elements from an iterator | O(K) | |
| `std::distance(a, b)` | **O(K)** | not random access! |

**`map` vs `unordered_map` in one sentence:** use `map` only when you need ordering
(min/max, "next key ≥ x", sorted iteration, ranges); otherwise `unordered_map` is O(1) instead of O(log N).

### lower_bound / upper_bound — memorise
- `lower_bound(x)` → first element **≥ x**
- `upper_bound(x)` → first element **> x**
- largest element **< x** → `it = lower_bound(x); if (it != begin()) --it` (std::prev)
- largest element **≤ x** → `it = upper_bound(x); if (it != begin()) --it`
- Both can return `end()` — **always check before dereferencing**.

### Type this

```cpp
#include <cassert>
#include <cstdint>
#include <functional>
#include <iostream>
#include <iterator>
#include <map>
#include <set>
#include <string>

int main() {
    // --- 1. Always sorted ---
    std::map<int, std::string> m{{30, "c"}, {10, "a"}, {20, "b"}};
    for (const auto& [k, v] : m) std::cout << k << v << " ";
    std::cout << "\n";                                        // PREDICT

    // --- 2. Min and max in O(1) ---
    std::cout << m.begin()->first << " " << m.rbegin()->first << "\n";   // PREDICT

    // --- 3. Descending map: begin() is the MAX (order-book bids) ---
    std::map<int64_t, int64_t, std::greater<int64_t>> bids{{100, 5}, {101, 3}, {99, 7}};
    std::cout << "best bid " << bids.begin()->first << "\n";  // PREDICT
    for (const auto& [px, qty] : bids) std::cout << px << " ";
    std::cout << "\n";                                        // PREDICT

    // --- 4. lower_bound / upper_bound ---
    std::set<int> s{10, 20, 30};
    std::cout << *s.lower_bound(20) << " " << *s.upper_bound(20) << "\n";  // PREDICT
    std::cout << *s.lower_bound(25) << "\n";                  // PREDICT
    std::cout << (s.lower_bound(31) == s.end()) << "\n";      // PREDICT
    std::cout << *s.lower_bound(5) << "\n";                   // PREDICT

    // largest element < 25
    if (auto it = s.lower_bound(25); it != s.begin())
        std::cout << "pred " << *std::prev(it) << "\n";       // PREDICT
    // largest element <= 20
    if (auto it = s.upper_bound(20); it != s.begin())
        std::cout << "floor " << *std::prev(it) << "\n";      // PREDICT

    // --- 5. TRAP: with std::greater the bounds flip meaning ---
    // "first element not before x" in DESCENDING order = first key <= x
    std::cout << bids.lower_bound(100)->first << " "
              << bids.upper_bound(100)->first << "\n";        // PREDICT

    // --- 6. Range loop: keys in [15, 30) ---
    for (auto it = m.lower_bound(15); it != m.end() && it->first < 30; ++it)
        std::cout << it->first << " ";
    std::cout << "\n";                                        // PREDICT

    // --- 7. Erase while iterating ---
    for (auto it = m.begin(); it != m.end(); ) {
        if (it->first == 20) it = m.erase(it);   // erase returns the next iterator
        else ++it;
    }
    assert(m.size() == 2 && !m.contains(20));

    // --- 8. Iterators survive other inserts/erases ---
    auto it10 = m.find(10);
    for (int k = 100; k < 200; ++k) m[k] = "x";
    m.erase(30);
    assert(it10->second == "a");                 // still valid

    // --- 9. multiset: erase(value) vs erase(iterator) ---
    std::multiset<int> ms{5, 5, 5, 7};
    ms.erase(ms.find(5));                        // removes ONE
    std::cout << ms.count(5) << "\n";            // PREDICT
    std::cout << ms.erase(5) << " " << ms.size() << "\n";   // PREDICT

    // --- 10. map of structs: a price level ---
    struct Level { int64_t total_qty = 0; int order_count = 0; };
    std::map<int64_t, Level> asks;
    asks[101].total_qty += 10; asks[101].order_count++;
    asks[101].total_qty += 5;  asks[101].order_count++;
    asks[103].total_qty += 1;  asks[103].order_count++;
    std::cout << "best ask " << asks.begin()->first
              << " qty " << asks.begin()->second.total_qty << "\n";   // PREDICT

    // --- 11. Change a key: you can't modify it, extract + reinsert ---
    std::set<int> keys{1, 2, 3};
    auto node = keys.extract(2);
    node.value() = 20;
    keys.insert(std::move(node));
    assert(keys.contains(20) && !keys.contains(2));
    return 0;
}
```

### Traps
1. Dereferencing `lower_bound` / `upper_bound` / `prev(begin())` without checking → UB.
2. `std::lower_bound(s.begin(), s.end(), x)` on a **set** is **O(N)** (no random access). Use the member `s.lower_bound(x)`.
3. `multiset::erase(value)` removes **all** copies.
4. `std::distance` on map/set iterators is O(K), not O(1).
5. Forgetting to erase an empty price level → `best_bid()` returns a price with 0 volume.
6. Custom comparator must be a strict `<`-style relation: never `<=` (breaks the tree, UB).

### Quiz
1. Why is `begin()` O(1) but `find` O(log N)?
2. Bids in `map<int64_t, Level, std::greater<>>`: what are `begin()` and `bids.lower_bound(100)`?
3. In a `set<int>`, how do you get the largest element ≤ x? What edge case do you check?
4. You need "count of keys in [a, b)" in O(log N). Can a `std::set` do it? (Hint: `distance`.)

---

## 4. `std::list` — stable handles

### What to know
- Doubly linked list: each element is a heap node with `prev` / `next`.
- **No `[i]`**. Finding a value is O(N). But **if you already have an iterator**, insert/erase/move are O(1).
- Iterators never invalidate except for the erased element → you can **store iterators in a hash map**.
  This is *the* trick behind the order book (O(1) cancel) and the LRU cache.
- Slow to iterate (cache misses, pointer chasing) — use only when you need stable handles + O(1) removal.

### Big-O

| Operation | Cost |
|---|---|
| `push_front` / `push_back` / `pop_*` | O(1) |
| `insert(it, x)`, `erase(it)` | O(1) |
| `splice(pos, list, it)` (move one node) | O(1), no copy, `it` stays valid |
| `size()` | O(1) |
| find a value / reach position i | O(N) |
| `list.sort()` (member) | O(N log N) — `std::sort` does **not** compile on a list |

### Type this

```cpp
#include <cassert>
#include <iostream>
#include <iterator>
#include <list>
#include <unordered_map>

int main() {
    std::list<int> l{1, 2, 3};

    // --- 1. Store an iterator, then mutate around it ---
    auto it2 = std::next(l.begin());          // points to 2
    l.push_front(0);
    l.push_back(4);
    l.erase(l.begin());                        // erase 0
    std::cout << *it2 << "\n";                 // PREDICT: still valid?

    // --- 2. erase returns the NEXT iterator ---
    auto after = l.erase(it2);                 // it2 is now INVALID, don't touch it
    std::cout << *after << "\n";               // PREDICT
    for (int x : l) std::cout << x << " ";
    std::cout << "\n";                         // PREDICT

    // --- 3. splice: move a node to the front in O(1) (LRU "touch") ---
    auto it4 = std::prev(l.end());             // points to 4
    l.splice(l.begin(), l, it4);
    for (int x : l) std::cout << x << " ";
    std::cout << "\n";                         // PREDICT
    std::cout << *it4 << "\n";                 // PREDICT: still valid after splice?

    // --- 4. splice to the back: "lose time priority" in an order book ---
    l.splice(l.end(), l, l.begin());
    for (int x : l) std::cout << x << " ";
    std::cout << "\n";                         // PREDICT

    // --- 5. The O(1) cancel pattern: id -> iterator ---
    std::list<int> fifo;
    std::unordered_map<int, std::list<int>::iterator> where;
    for (int id : {10, 20, 30}) {
        fifo.push_back(id);
        where[id] = std::prev(fifo.end());     // iterator to the node just added
    }
    // cancel 20 in O(1)
    if (auto f = where.find(20); f != where.end()) {
        fifo.erase(f->second);
        where.erase(f);
    }
    for (int x : fifo) std::cout << x << " ";
    std::cout << "\n";                         // PREDICT
    assert(fifo.front() == 10 && where.size() == 2);
    return 0;
}
```

### Traps
1. Using an iterator **after** erasing it → UB. Erase from the hash map too, in the same step.
2. `std::prev(fifo.end())` right after `push_back` is the new node; `fifo.begin()` after `push_front`.
3. Erasing from the list but forgetting to update the aggregate (e.g. level `total_qty`) → state out of sync.

### Quiz
1. Why can't the order book use `vector<Order>` per price level + `unordered_map<id, index>` for O(1) cancel?
2. What does `splice` cost, and does it copy the element?
3. LRU cache `get(key)`: which two containers, and what is the Big-O of each step?

---

## 5. `std::deque`, `std::stack`, `std::queue`

### What to know
- `deque`: blocks of contiguous memory + a map of block pointers. O(1) push/pop at **both** ends and O(1) `[i]`.
- `stack` (LIFO) and `queue` (FIFO) are **adapters** over a `deque`: restricted interface, nothing new.
- `pop()` returns **void**: read `top()` / `front()` first, then pop.
- Main interview use: **sliding windows** (expire old items from the front, add new ones at the back),
  **monotonic deque** (window min/max), BFS queue.

### Big-O

| Operation | Cost |
|---|---|
| `deque` push/pop front/back | O(1) |
| `deque[i]` | O(1) (slightly slower than vector) |
| `deque` insert/erase in middle | O(N) |
| `stack.push/pop/top`, `queue.push/pop/front/back` | O(1) |
| monotonic deque over N elements | O(N) total → **O(1) amortized** per element |

### Monotonic deque — why O(1) amortized
For a window **max**: keep indices whose values are **decreasing** front→back.
New value x: pop from the back every value ≤ x (they can never be the max again while x is in the window),
then push x. Pop the front if its index has left the window. Max = front.
Every element is pushed once and popped at most once → O(N) total.

### Type this

```cpp
#include <cassert>
#include <deque>
#include <iostream>
#include <queue>
#include <stack>
#include <vector>

int main() {
    // --- 1. deque both ends ---
    std::deque<int> d;
    d.push_back(2); d.push_back(3); d.push_front(1);
    std::cout << d.front() << d.back() << d[1] << "\n";   // PREDICT
    d.pop_front();
    assert(d.front() == 2);

    // --- 2. stack ---
    std::stack<int> st;
    for (int i : {1, 2, 3}) st.push(i);
    std::cout << st.top() << "\n";                        // PREDICT
    st.pop();                                             // returns void
    std::cout << st.top() << " size " << st.size() << "\n";   // PREDICT

    // --- 3. queue ---
    std::queue<int> q;
    for (int i : {1, 2, 3}) q.push(i);
    std::cout << q.front() << " " << q.back() << "\n";    // PREDICT
    q.pop();
    std::cout << q.front() << "\n";                       // PREDICT

    // --- 4. Time-window expiry (pattern for P4) ---
    struct Tick { long long ts; long long px; };
    std::deque<Tick> window;
    const long long window_ms = 100;
    for (Tick t : {Tick{0, 10}, Tick{50, 12}, Tick{120, 11}, Tick{160, 9}}) window.push_back(t);
    long long now = 160;
    while (!window.empty() && window.front().ts <= now - window_ms) window.pop_front();
    std::cout << "ticks in (60,160]: " << window.size() << "\n";   // PREDICT

    // --- 5. Monotonic deque: max of every window of size k ---
    std::vector<int> v{1, 3, -1, -3, 5, 3, 6, 7};
    const int k = 3;
    std::deque<int> idx;                       // indices, values decreasing
    for (int i = 0; i < (int)v.size(); ++i) {
        if (!idx.empty() && idx.front() <= i - k) idx.pop_front();        // left the window
        while (!idx.empty() && v[idx.back()] <= v[i]) idx.pop_back();     // dominated
        idx.push_back(i);
        if (i >= k - 1) std::cout << v[idx.front()] << " ";
    }
    std::cout << "\n";                         // PREDICT (trace it by hand first!)
    return 0;
}
```

### Traps
1. `top()` / `front()` / `pop()` on an empty stack/queue → UB. Check `empty()`.
2. In the monotonic deque, store **indices or timestamps**, not just values — otherwise you can't tell when to expire.
3. Window boundary: is it `(now - w, now]` or `[now - w, now)`? Read the spec; that decides `<=` vs `<`.

### Quiz
1. Why is a monotonic deque O(1) amortized and not O(k) per step?
2. For a window **min**, which comparison changes?
3. Why does `queue::pop()` return void instead of the element?

---

## 6. `std::priority_queue` — binary heap

### What to know
- A heap stored inside a `vector`. Gives you the **top** (max by default) in O(1); push/pop are O(log N).
- **Default is a MAX-heap.** For a min-heap: `std::priority_queue<T, std::vector<T>, std::greater<T>>`.
- You can only see/remove the top. **No find, no erase of arbitrary elements, no decrease-key.**
  Workaround: **lazy deletion** — push a new entry, and when a stale entry reaches the top, pop and skip it.
- `pair` / `tuple` compare lexicographically: first field, then second.
- Comparator meaning: `cmp(a, b) == true` means **a has lower priority** (a sinks below b).
  So `a > b` gives a min-heap. It feels backwards — memorise it.

### Heap vs `set` — a classic justification
| | `priority_queue` | `set` / `multiset` |
|---|---|---|
| top / min | O(1) | O(1) |
| insert | O(log N), cache-friendly | O(log N), heap node |
| erase arbitrary element | **impossible** (lazy delete) | O(log N) |
| both min and max | no | yes |

> "If I only ever need the best element, a heap is simpler and faster. If I need to cancel arbitrary
> elements or read both ends, I use a `set`/`map`."

### Type this

```cpp
#include <cstdint>
#include <functional>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

int main() {
    // --- 1. Max-heap (default) ---
    std::priority_queue<int> maxh;
    for (int x : {5, 1, 9, 3}) maxh.push(x);
    std::cout << maxh.top() << "\n";                  // PREDICT

    // --- 2. Min-heap ---
    std::priority_queue<int, std::vector<int>, std::greater<int>> minh;
    for (int x : {5, 1, 9, 3}) minh.push(x);
    while (!minh.empty()) { std::cout << minh.top() << " "; minh.pop(); }
    std::cout << "\n";                                // PREDICT

    // --- 3. Pairs: compares .first, then .second ---
    std::priority_queue<std::pair<int, std::string>> ph;
    ph.push({2, "b"}); ph.push({2, "z"}); ph.push({1, "a"});
    std::cout << ph.top().first << ph.top().second << "\n";   // PREDICT

    // --- 4. Custom struct + lambda comparator ---
    struct Task { std::string name; int prio; int64_t seq; };
    // smallest prio first; tie -> smallest seq first (FIFO)
    auto cmp = [](const Task& a, const Task& b) {
        if (a.prio != b.prio) return a.prio > b.prio;
        return a.seq > b.seq;
    };
    std::priority_queue<Task, std::vector<Task>, decltype(cmp)> tasks(cmp);
    tasks.push({"x", 2, 0}); tasks.push({"y", 1, 1}); tasks.push({"z", 1, 2});
    while (!tasks.empty()) { std::cout << tasks.top().name << " "; tasks.pop(); }
    std::cout << "\n";                                // PREDICT

    // --- 5. Lazy deletion ---
    std::priority_queue<int> h;
    std::unordered_set<int> cancelled;
    for (int x : {10, 20, 30}) h.push(x);
    cancelled.insert(30);                             // "remove" 30 without touching the heap
    while (!h.empty() && cancelled.contains(h.top())) h.pop();
    std::cout << "real max " << h.top() << "\n";      // PREDICT

    // --- 6. k smallest with a MAX-heap of size k: O(N log k) ---
    std::vector<int> v{7, 2, 9, 4, 1, 8};
    const std::size_t k = 3;
    std::priority_queue<int> keep;                    // holds the k smallest seen so far
    for (int x : v) {
        keep.push(x);
        if (keep.size() > k) keep.pop();              // drop the largest
    }
    std::cout << "3rd smallest " << keep.top() << "\n";   // PREDICT

    // --- 7. Build from a range in O(N) ---
    std::priority_queue<int> fast(v.begin(), v.end());
    std::cout << fast.top() << "\n";                  // PREDICT
    return 0;
}
```

### Traps
1. Forgetting it's a max-heap by default (Dijkstra with a max-heap = wrong answers).
2. Comparator direction (`>` for min-heap).
3. Needing to cancel/modify elements → a heap is the wrong tool (or use lazy deletion and say so).

### Quiz
1. Why is building a heap from N elements O(N), but pushing them one by one O(N log N)?
2. Top-k smallest of a stream: max-heap or min-heap, and why O(N log k)?
3. Why would you **not** use a `priority_queue` for an order book's price levels?

---

## 7. `<algorithm>` and `<numeric>`

### Big-O

| Algorithm | Cost | Requirement |
|---|---|---|
| `sort` | O(N log N) | random-access iterators (vector, deque, array) |
| `stable_sort` | O(N log N) | keeps the order of equal elements |
| `nth_element` | O(N) average | k-th element / median without full sort |
| `lower_bound` / `upper_bound` / `binary_search` / `equal_range` | O(log N) | **range must be sorted** |
| `min_element` / `max_element` / `find` / `find_if` / `count_if` / `any_of` | O(N) | |
| `accumulate`, `partial_sum`, `iota` | O(N) | |
| `unique` | O(N) | only removes **adjacent** duplicates → sort first |
| `reverse` | O(N) | |

### Type this

```cpp
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

int main() {
    // --- 1. sort with a lambda: age desc, then name asc ---
    std::vector<std::pair<std::string, int>> people{{"bob", 30}, {"al", 25}, {"cy", 30}};
    std::sort(people.begin(), people.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });
    for (const auto& [n, a] : people) std::cout << n << a << " ";
    std::cout << "\n";                                        // PREDICT

    // --- 2. Binary search on a sorted vector ---
    std::vector<int> v{1, 3, 3, 3, 7, 9};
    auto lo = std::lower_bound(v.begin(), v.end(), 3);
    auto hi = std::upper_bound(v.begin(), v.end(), 3);
    std::cout << (lo - v.begin()) << " " << (hi - v.begin()) << " count=" << (hi - lo) << "\n";  // PREDICT
    std::cout << (std::lower_bound(v.begin(), v.end(), 10) == v.end()) << "\n";                   // PREDICT

    // --- 3. min / max element return ITERATORS ---
    auto mx = std::max_element(v.begin(), v.end());
    std::cout << *mx << " at index " << (mx - v.begin()) << "\n";   // PREDICT

    // --- 4. accumulate: the type of the initial value decides the sum type ---
    std::vector<int> big(3, 2'000'000'000);
    int64_t good = std::accumulate(big.begin(), big.end(), int64_t{0});
    std::cout << good << "\n";                                // PREDICT
    // std::accumulate(big.begin(), big.end(), 0) -> sums in int -> overflow (UB)

    // --- 5. Deduplicate: sort + unique + erase ---
    std::vector<int> d{3, 1, 3, 2, 1};
    std::sort(d.begin(), d.end());
    d.erase(std::unique(d.begin(), d.end()), d.end());
    for (int x : d) std::cout << x << " ";
    std::cout << "\n";                                        // PREDICT

    // --- 6. find_if / count_if / any_of ---
    std::vector<int> w{4, 8, 15, 16, 23, 42};
    auto odd = std::find_if(w.begin(), w.end(), [](int x) { return x % 2 == 1; });
    std::cout << *odd << " "
              << std::count_if(w.begin(), w.end(), [](int x) { return x > 10; }) << " "
              << std::any_of(w.begin(), w.end(), [](int x) { return x == 42; }) << "\n";  // PREDICT

    // --- 7. Prefix sums: sum of any range [l, r) in O(1) ---
    std::vector<int64_t> a{2, 4, 6, 8};
    std::vector<int64_t> pre(a.size() + 1, 0);               // pre[i] = sum of first i elements
    for (std::size_t i = 0; i < a.size(); ++i) pre[i + 1] = pre[i] + a[i];
    std::cout << "sum[1,3) = " << pre[3] - pre[1] << "\n";   // PREDICT

    // --- 8. nth_element: median in O(N) average ---
    std::vector<int> m{9, 1, 8, 2, 7};
    std::nth_element(m.begin(), m.begin() + m.size() / 2, m.end());
    std::cout << "median " << m[m.size() / 2] << "\n";        // PREDICT

    // --- 9. iota + reverse ---
    std::vector<int> r(5);
    std::iota(r.begin(), r.end(), 1);
    std::reverse(r.begin(), r.end());
    for (int x : r) std::cout << x;
    std::cout << "\n";                                        // PREDICT
    return 0;
}
```

### Traps
1. Comparator with `<=` → violates strict weak ordering → `sort` can crash.
2. Binary search on an **unsorted** range → wrong answers silently.
3. `accumulate(..., 0)` on large values → int overflow. Use `int64_t{0}` / `0LL`.
4. `unique` without `sort` first; `unique` without the `erase` (size doesn't change).
5. Prefix-sum off-by-one: use the size N+1 convention above, sum of `[l, r)` = `pre[r] - pre[l]`.

### Quiz
1. Median of an unsorted vector: what is faster than sorting, and what's its Big-O?
2. How many 3s are in a sorted vector, in O(log N)?
3. Why does `sort` need random-access iterators, and what do you use for a `list`?

---

## 8. Vocabulary types and modern C++ you'll write in every answer

### What to know
- `std::optional<T>`: "a T or nothing". Return it instead of magic values like `-1`.
  `has_value()`, `*opt`, `opt.value_or(def)`, compare `opt == 100` (false if empty).
- Structured bindings: `auto [it, inserted] = m.try_emplace(k, v);`, `for (const auto& [k, v] : m)`.
- `enum class Side { BUY, SELL };` — scoped, no implicit int conversion.
- `bool operator==(const T&) const = default;` (C++20) — free equality for test asserts.
- `using Price = int64_t;` — readable types, easy to change later.
- `std::string_view` — read-only view of a string, no copy (don't store it if the string may die).
- Use `int64_t` for prices/quantities/sums: `int` overflows at ~2.1 billion.

### Type this

```cpp
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

using Price = int64_t;
enum class Side { BUY, SELL };

struct Trade {
    int64_t buy_id;
    int64_t sell_id;
    Price price;
    int64_t qty;
    bool operator==(const Trade&) const = default;
};

std::optional<Price> best(const std::vector<Price>& prices) {
    if (prices.empty()) return std::nullopt;
    Price b = prices[0];
    for (Price p : prices) b = std::max(b, p);
    return b;
}

std::string_view side_name(Side s) {
    switch (s) {
        case Side::BUY:  return "BUY";
        case Side::SELL: return "SELL";
    }
    return "?";
}

int main() {
    // --- 1. optional ---
    auto none = best({});
    auto some = best({3, 9, 4});
    std::cout << none.has_value() << " " << *some << " " << none.value_or(-1) << "\n";  // PREDICT
    assert(some == 9);
    assert(none != 9);                         // empty optional compares unequal

    if (auto b = best({5}); b) std::cout << "got " << *b << "\n";

    // --- 2. enum class + switch ---
    Side s = Side::SELL;
    std::cout << side_name(s) << "\n";         // PREDICT
    // int x = s;  // uncomment: compile error, why?

    // --- 3. defaulted == makes test vectors comparable ---
    std::vector<Trade> got{{1, 2, 100, 5}};
    std::vector<Trade> want{{1, 2, 100, 5}};
    assert(got == want);

    // --- 4. limits and overflow ---
    std::cout << std::numeric_limits<int>::max() << "\n";
    int64_t px = 2'000'000'000, qty = 3;
    std::cout << px * qty << "\n";             // PREDICT (int64_t, fine)
    return 0;
}
```

### Traps
1. `*opt` on an empty optional → UB. Check first, or `value_or`.
2. Returning `std::string_view` to a local `std::string` → dangling.
3. Mixing `int` and `int64_t` in products: `int a, b; int64_t c = a * b;` overflows **before** the conversion.

### Quiz
1. Why return `std::optional<Price>` from `get_best_bid()` instead of `0` or `-1`?
2. What does `= default` on `operator==` compare?

---

## 9. Graphs: BFS, DFS, topological sort, Dijkstra, Bellman-Ford

### What to know
- Representation: **adjacency list** `std::vector<std::vector<int>> adj(n)` (or with `pair<int, double>` for weights).
  If nodes are strings ("USD"), map them to ints first: `unordered_map<string, int> id;` + `vector<string> name;`.
- Space O(V + E).

### Big-O and when to use

| Algorithm | Cost | Use when |
|---|---|---|
| BFS (queue) | O(V + E) | shortest path with **unweighted** edges; levels |
| DFS (recursion/stack) | O(V + E) | reachability, components, cycle detection |
| Topological sort (Kahn) | O(V + E) | ordering a DAG (dependencies) |
| Dijkstra (min-heap) | O((V + E) log V) | shortest path, weights **≥ 0** |
| Bellman-Ford | O(V · E) | **negative weights**; detect negative cycles |

### Currency problem (P2): the key insight — and a mistake in your PDF
- Best rate path = **maximise the product** r1·r2·…·rk. Take `w = -log(r)`: maximising the product
  = minimising the **sum** of w. So it's a shortest-path problem.
- An **arbitrage** cycle has product > 1 → sum of `-log(r)` < 0 → a **negative cycle** → Bellman-Ford.
- ⚠️ The workbook says to use **Dijkstra** for Part 2. That's only correct if every rate ≤ 1.
  Any rate > 1 (e.g. USD→JPY = 150) gives `-log(150) < 0`, a negative edge, and **Dijkstra is wrong
  with negative edges**. Use Bellman-Ford for Part 2 too (no negative cycles assumed → it's correct).
  Saying this in the interview is a strong signal.
- Floating point: compare with an epsilon (`< -1e-9`), never `== 0`.

### Type this

```cpp
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

// BFS: distances in edges from src, -1 if unreachable
std::vector<int> bfs(const std::vector<std::vector<int>>& adj, int src) {
    std::vector<int> dist(adj.size(), -1);
    std::queue<int> q;
    dist[src] = 0;
    q.push(src);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (dist[v] == -1) { dist[v] = dist[u] + 1; q.push(v); }
        }
    }
    return dist;
}

// DFS cycle detection in a DIRECTED graph: 0 = unvisited, 1 = on the stack, 2 = done
bool has_cycle_from(int u, const std::vector<std::vector<int>>& adj, std::vector<int>& state) {
    state[u] = 1;
    for (int v : adj[u]) {
        if (state[v] == 1) return true;                       // back edge -> cycle
        if (state[v] == 0 && has_cycle_from(v, adj, state)) return true;
    }
    state[u] = 2;
    return false;
}

// Kahn's topological sort: empty result if there is a cycle
std::vector<int> topo(const std::vector<std::vector<int>>& adj) {
    const int n = (int)adj.size();
    std::vector<int> indeg(n, 0), order;
    for (const auto& out : adj) for (int v : out) ++indeg[v];
    std::queue<int> q;
    for (int i = 0; i < n; ++i) if (indeg[i] == 0) q.push(i);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);
    }
    if ((int)order.size() != n) return {};
    return order;
}

// Dijkstra: non-negative weights only
std::vector<double> dijkstra(const std::vector<std::vector<std::pair<int, double>>>& adj, int src) {
    const double INF = std::numeric_limits<double>::infinity();
    std::vector<double> dist(adj.size(), INF);
    using State = std::pair<double, int>;                    // {dist, node}: dist first!
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;                           // stale entry (lazy deletion)
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) { dist[v] = dist[u] + w; pq.push({dist[v], v}); }
        }
    }
    return dist;
}

// Bellman-Ford over ALL nodes at once (dist = 0 everywhere) -> finds a negative cycle anywhere.
struct Edge { int u; int v; double w; };
std::vector<int> find_negative_cycle(int n, const std::vector<Edge>& edges) {
    std::vector<double> dist(n, 0.0);
    std::vector<int> parent(n, -1);
    int last = -1;
    for (int i = 0; i < n; ++i) {                            // n rounds; a change in round n => cycle
        last = -1;
        for (const auto& [u, v, w] : edges) {
            if (dist[u] + w < dist[v] - 1e-12) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                last = v;
            }
        }
    }
    if (last == -1) return {};
    for (int i = 0; i < n; ++i) last = parent[last];         // step back n times -> surely inside the cycle
    std::vector<int> cycle{last};
    for (int v = parent[last]; v != last; v = parent[v]) cycle.push_back(v);
    cycle.push_back(last);                                   // close it
    std::reverse(cycle.begin(), cycle.end());                // parents point backwards
    return cycle;
}

int main() {
    std::vector<std::vector<int>> g{{1, 2}, {3}, {3}, {}};   // 0->1, 0->2, 1->3, 2->3
    for (int d : bfs(g, 0)) std::cout << d << " ";
    std::cout << "\n";                                        // PREDICT

    std::vector<int> state(g.size(), 0);
    std::cout << "cycle? " << has_cycle_from(0, g, state) << "\n";   // PREDICT
    for (int v : topo(g)) std::cout << v << " ";
    std::cout << "\n";                                        // PREDICT (one valid order)

    // Currencies: 0=USD 1=EUR 2=GBP. Product USD->EUR->GBP->USD = 0.9 * 0.9 * 1.3 = 1.053 > 1
    std::vector<Edge> e;
    auto add = [&](int a, int b, double rate) { e.push_back({a, b, -std::log(rate)}); };
    add(0, 1, 0.9); add(1, 2, 0.9); add(2, 0, 1.3);
    for (int v : find_negative_cycle(3, e)) std::cout << v << " ";
    std::cout << "\n";                                        // PREDICT: which cycle?
    return 0;
}
```

### Traps
1. Dijkstra heap with `{node, dist}` instead of `{dist, node}` → orders by node id.
2. Dijkstra with negative edges (see the P2 note above).
3. Forgetting the stale-entry `continue` → still correct but much slower.
4. Disconnected graph: Bellman-Ford from a single source misses cycles elsewhere → initialise all dist to 0.
5. Recursive DFS on a huge graph → stack overflow; mention you'd switch to an explicit stack.

### Quiz
1. Why does `-log(rate)` turn "max product" into "shortest path"?
2. Why does a change in Bellman-Ford's V-th round prove a negative cycle?
3. Why is Dijkstra wrong with negative edges? (Think: a node is "final" when popped.)

---

## 10. Patterns for the hard parts of your 5 problems

These are the ideas, invariants and pitfalls — **not** the solutions. Implement them yourself.

### P1 Order book — data layout that survives all 3 parts
- `unordered_map<OrderId, Locator>` where `Locator = {Side, Price, std::list<Order>::iterator}`
  → cancel / modify find the order in **O(1)**.
- `std::map<Price, Level, std::greater<Price>> bids;` and `std::map<Price, Level> asks;`
  where `Level = { std::list<Order> orders; Quantity total; }`
  → best bid/ask = `begin()` in **O(1)**, FIFO inside a level = list order.
- Matching (Part 3): while incoming qty > 0 and the best opposite level crosses the price:
  fill against `level.orders.front()`, emit a Trade at the **resting** price, decrease both,
  pop filled resting orders (and erase their ID), erase the level if empty. Then rest the remainder.
- Modify: decrease → change in place (keeps priority). Increase → `splice` to the back of the list.
  Always update `level.total` too.
- Invariant to assert: sum of order qty in each level == `level.total`, no empty levels, ID map size == number of resting orders.
- Big-O: add = O(log P) to find/create the level + O(K) per trade; cancel O(1) avg
  (erase by iterator; erasing an empty level by iterator is O(1) amortized).

### P3 Transactional KV store — undo log
- `unordered_map<Key, Value> data;` + `unordered_map<Value, int64_t> count;` (erase counts at 0).
- Write two **private** helpers that change `data` and `count` together without logging: `raw_set`, `raw_erase`.
- Transactions: `std::vector<std::vector<std::pair<Key, std::optional<Value>>>> frames;`
  Each entry is "the value this key had **before** the change" (`nullopt` = it didn't exist).
- `set` / `del` inside a transaction: push the old value into the **top** frame, then apply.
- `rollback`: walk the top frame **in reverse**, restore each old value with `raw_set`/`raw_erase`, pop the frame. O(M).
- `commit` nested: append the top frame's entries to the parent frame (in order), pop. Outermost: just pop.
- Pitfall: rolling back must also restore `count`, which is automatic if you only use the raw helpers.
- Pitfall: `del` of a missing key should not log anything.

### P4 Sliding-window analytics — expiry + two multisets for the median
- Keep a `deque` of trades in arrival order; on every query evict from the front while `ts <= now - window`.
  Every eviction must update **everything**: running sums (VWAP numerator/denominator), both monotonic
  deques, and the median structure.
- VWAP: keep `sum_pq` (Σ price·qty) and `sum_q` (Σ qty) as `int64_t` (or `double` if they can overflow).
- Min/max: two monotonic deques of `{ts, price}`; when evicting, pop their front if it's the same trade's ts
  (careful with equal timestamps → store a sequence number instead of ts).
- Median with removals: `std::multiset<Price> lower, upper;`
  Invariants: every element of `lower` ≤ every element of `upper`; `lower.size() == upper.size()` or `+1`.
  - Insert: if `lower` empty or `p <= *lower.rbegin()` → lower, else upper. Then rebalance.
  - Remove expired `p`: if `p <= *lower.rbegin()` erase `lower.find(p)` (one copy!), else from upper. Rebalance.
  - Rebalance: move `*lower.rbegin()` to upper if lower too big; move `*upper.begin()` to lower if upper bigger.
  - Median: odd → `*lower.rbegin()`; even → `(*lower.rbegin() + *upper.begin()) / 2.0`.
- Why multisets and not two heaps: heaps can't erase an arbitrary expired price.

### P5 Resource scheduler — intervals and sweep line
- Part 1 (capacity 1): `std::map<Timestamp, Timestamp> start_to_end;`
  New `[s, e)` overlaps iff the next booking starts before `e` or the previous booking ends after `s`:
  `auto nx = m.lower_bound(s);` check `nx != end && nx->first < e`; check `nx != begin && prev(nx)->second > s`. **O(log N)**.
  Half-open: `[10,20)` and `[20,30)` don't overlap → strict `<` / `>`.
- Part 2 (capacity K): `std::map<Timestamp, int64_t> delta;` +1 at start, -1 at end.
  Usage at time t = sum of deltas for keys ≤ t (sweep from `begin()`).
  To book `[s, e)`: compute the peak usage over `[s, e)` **without mutating** (sweep keys < e; track
  the running sum; the value at `s` counts, then every key in `(s, e)`). Book only if peak < K. Then add the deltas.
  Erase a key when its delta becomes 0. Keep `unordered_map<BookingId, pair<s, e>>` for cancel.
  Honest Big-O: the sweep from `begin()` is O(N); say so — it's the expected solution.
- Part 3: same sweep, restricted to `[qs, qe)`. Free intervals = maximal stretches where the running sum is 0.
  Pitfall: start the running sum with everything **before** `qs`.

### P2 Currency — see Section 9
- Strings → ints mapping; `-log(rate)` weights; Bellman-Ford for best conversion (not Dijkstra) and
  for arbitrage (all dist = 0); epsilon in comparisons; reconstruct the cycle via `parent`.

### General method for every part of every problem
1. Restate the requirement and **ask about edge cases** (duplicates, zero, empty, ties).
2. Say the data structures + Big-O **before** coding (use the justification sentence from Section 0).
3. Code the simplest correct version.
4. Write 3–5 asserts: empty, single element, duplicate, boundary, the example from the spec.
5. Ask yourself: "what does Part 2 probably add?" — keep the design open to it.
