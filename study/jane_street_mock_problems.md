# Jane Street–style mock problems (self-run)

Eight problems, one per pattern. Each has 3 parts that build on each other.

## How to run a mock without an interviewer

1. Set a **60-minute timer**. Open **only Part 1**. Parts 2 and 3 are folded; open each one only when the previous part is done and tested.
2. **Before coding**, write down at the top of the file:
   - the clarifying questions you'd ask (then open "Interviewer's answers" and compare)
   - your data structures, **why**, and the **Big-O** of every operation
3. Code in `SLAM/src/main.cpp`. Paste the **asserts** for that part and make them pass. Add 2 of your own edge cases.
4. **Say everything out loud** as if someone were listening. That's half the grade.
5. When a new part arrives, first ask yourself: *does my design bend, or does it break?* Change as little as possible.
6. Afterwards, compare with "Key ideas" (folded at the end of each problem) and with the pattern list in `jane_street_patterns.md`.

Target pace: Part 1 ≈ 15 min · Part 2 ≈ 20 min · Part 3 ≈ 20 min. Not finishing Part 3 is normal.

In VS Code, open the Markdown preview (Ctrl+Shift+V) so the folded sections work.

---

## Problem 1: Connect Four (pattern: grid game state)

### Part 1

Implement the game state for **Connect Four**. The board has 6 rows and 7 columns. Two players take turns, and player 1 goes first.
A move is a column number: the piece falls to the lowest empty cell in that column. After each move, the game must know whether the
player who moved **won** (4 in a row horizontally, vertically or diagonally), whether it's a **draw**, or whether play continues.
Illegal moves must be handled.

```cpp
ConnectFour g;
assert(g.play(0) == Result::Continue);  // P1
assert(g.play(1) == Result::Continue);  // P2
assert(g.play(0) == Result::Continue);
assert(g.play(1) == Result::Continue);
assert(g.play(0) == Result::Continue);
assert(g.play(1) == Result::Continue);
assert(g.play(0) == Result::Win);       // P1 vertical
assert(g.play(3) == Result::Illegal);   // game over
ConnectFour h;
assert(h.play(7) == Result::Illegal && h.currentPlayer() == 1);
// add: horizontal win, both diagonals, full column, draw
```

<details><summary>Interviewer's answers to typical questions</summary>

- API: `Result play(int col)`, where `Result` is an `enum class { Continue, Win, Draw, Illegal }`.
- Columns are 0..6. Illegal = column out of range, column full, or the game is already over.
- An illegal move changes nothing, and the same player moves again.
- Draw = board full with no winner.
- `int currentPlayer() const` returns 1 or 2.
- Performance: the win check should not scan the whole board.
</details>

<details><summary>Part 2 (open after Part 1 passes)</summary>

The product team wants variants:
1. The board size **R×C** and the number in a row **K** are given in the constructor (Connect K). Defaults: 6, 7, 4.
2. Add `bool undo()`, which takes back the last move (repeatable down to an empty board; returns false if there's nothing to undo).
   After undoing a winning move, the game is in progress again.

Interviewer's follow-up: *"What's the cost of a move now? If K = 1000 on a 5000×5000 board, is your win check still OK?"*

```cpp
ConnectFour g(3, 3, 3);                 // 3x3, three in a row
g.play(0); g.play(1); g.play(0); g.play(1);
assert(g.play(0) == Result::Win);
assert(g.undo());
assert(g.currentPlayer() == 1);
assert(g.play(2) == Result::Continue);
ConnectFour e;
assert(!e.undo());
```
</details>

<details><summary>Part 3 (open after Part 2 passes)</summary>

**Infinite board.** Columns are any `int64_t` (negative too), and columns have no height limit. There's no draw.
1. Make `play(int64_t col)` work on the infinite board, using memory proportional to the number of pieces played, not the board size.
2. Add `std::optional<int64_t> winningMove() const`: a column where the **current** player wins immediately, if one exists.
   Interviewer's follow-up: which columns do you actually need to try, and why?

```cpp
InfiniteConnect g(4);
g.play(1'000'000); g.play(-5); g.play(1'000'001); g.play(-5); g.play(1'000'002);
g.play(-5);
auto m = g.winningMove();               // P1 has 3 in a row on the bottom
assert(m && (*m == 999'999 || *m == 1'000'003));
```
</details>

<details><summary>Key ideas (open only after you've finished)</summary>

- Keep `heights[col]` so a drop is O(1). Check the win **only around the last move**: 4 directions (horizontal, vertical, 2 diagonals), counting in both senses with `dr/dc`. That's O(K) per move.
- Undo: a `std::vector<int>` (or stack) of the columns played. Pop it, decrement the height, clear the cell, switch player, reset the status.
- Infinite board: `std::unordered_map<int64_t, std::vector<int8_t>>` (column → pieces bottom-up), or a hash map keyed on `(col, row)` encoded into one key. A missing cell = empty.
- winningMove: only columns within K−1 of an occupied column can make a line. Try each one: simulate, check, undo. O(pieces · K²) worst case. A smarter version only checks columns next to the current player's pieces.
</details>

---

## Problem 2: Interpreter (pattern: parsing + stack + hash map)

### Part 1

Write an interpreter for a tiny language. A program is a `std::vector<std::string>` of lines. Each line is either
`<name> = <expr>` or `print <expr>`. An expression is integers and variable names joined by `+` and `-`.
Tokens are separated by single spaces. `run(program)` returns the printed values as strings.

```cpp
auto out = run({"x = 5", "y = x + 3", "print y - 1", "print z", "x = x + x", "print x"});
assert((out == std::vector<std::string>{"7", "error", "10"}));
```

<details><summary>Interviewer's answers</summary>

- Integers fit in `int64_t`; no negative literals (`0 - 5` instead).
- Reading an undefined variable: that line produces the output `"error"` instead, and execution continues.
- Variable names are lowercase letters.
- Precedence doesn't matter yet (only + and -, evaluated left to right).
</details>

<details><summary>Part 2</summary>

Add `*`, `/` and parentheses, with normal precedence (`*` `/` before `+` `-`). Tokens are still space-separated, including parentheses: `( 1 + 2 ) * 3`.
Division truncates toward zero. Division by zero gives `"error"` for that line.
Interviewer's follow-up: *"How would you extend this to unary minus, or to tokens with no spaces?"*

```cpp
auto out = run({"a = 2 + 3 * 4", "print a", "print ( 2 + 3 ) * 4", "print 7 / 2", "print 1 / 0", "print ( ( 1 ) )"});
assert((out == std::vector<std::string>{"14", "20", "3", "error", "1"}));
```
</details>

<details><summary>Part 3</summary>

Add blocks with scope. A line `{` opens a scope, and `}` closes it.
- `let <name> = <expr>` declares a variable in the **current** scope (shadowing any outer one).
- `<name> = <expr>` assigns to the **nearest** scope where the name exists; if it exists nowhere, it creates it in the current scope.
- When a scope closes, its variables disappear.

```cpp
auto out = run({"x = 1", "{", "let x = 2", "x = x + 10", "print x", "y = 5", "}", "print x", "print y",
                "{", "x = 100", "}", "print x"});
assert((out == std::vector<std::string>{"12", "1", "error", "100"}));
```
</details>

<details><summary>Key ideas</summary>

- Split into tokens first (`std::istringstream`), then evaluate. Keep parsing separate from executing.
- Part 1: a left-to-right fold over `term (op term)*`.
- Part 2: recursive descent: `expr = term (('+'|'-') term)*`, `term = factor (('*'|'/') factor)*`, `factor = number | name | '(' expr ')'`. Use an index into the token vector, passed by reference. Errors: throw a small exception type and catch it per line, or return `std::optional`.
- Part 3: `std::vector<std::unordered_map<std::string, int64_t>>` as a stack of scopes. Lookup walks from the back to the front. Cost is O(depth) per lookup; mention that.
</details>

---

## Problem 3: Text editor (pattern: stack, undo/redo, string)

### Part 1

Implement a text editor with a cursor:
`void insert(const std::string& s)` inserts at the cursor and moves the cursor after it;
`void backspace(int k)` deletes up to k characters before the cursor;
`void left(int k)` and `void right(int k)` move the cursor (clamped to the text);
`std::string text() const`; `int cursor() const`.

```cpp
Editor e;
e.insert("hello"); e.left(2); e.insert("XY");
assert(e.text() == "helXYlo" && e.cursor() == 5);
e.backspace(10);
assert(e.text() == "lo" && e.cursor() == 0);
e.right(100);
assert(e.cursor() == 2);
```

<details><summary>Interviewer's answers</summary>

- The cursor starts at 0 on empty text. Moving past either end clamps.
- `backspace` with k larger than what's available deletes what it can.
- ASCII only. Assume short texts for now.
</details>

<details><summary>Part 2</summary>

Add `bool undo()` and `bool redo()`. Undo reverts the last **edit** (insert or backspace) and restores the cursor to where it was before that edit.
Cursor moves are not edits. A new edit clears the redo history.

```cpp
Editor e;
e.insert("abc"); e.left(1); e.backspace(1);   // "ac", cursor 1
assert(e.undo() && e.text() == "abc" && e.cursor() == 2);
assert(e.undo() && e.text() == "" && e.cursor() == 0);
assert(!e.undo());
assert(e.redo() && e.text() == "abc");
e.insert("!");
assert(!e.redo());
```
</details>

<details><summary>Part 3</summary>

*"Users now open 50 MB log files and type in the middle."* Find the flaw in your design and fix it, so that `insert`, `backspace` and cursor
moves cost **O(size of the change / move)**, not O(document size). Undo/redo must keep working.
Also add `std::string around(int k) const`: up to k characters on each side of the cursor (used to render the view).
</details>

<details><summary>Key ideas</summary>

- Part 1 with a single `std::string` and `insert`/`erase` is O(N) per edit. Fine for Part 1; say so.
- Undo: a stack of edit records `{type, position, text, cursorBefore}`. Undo applies the inverse and moves the record to the redo stack. New edits clear redo (command pattern).
- Part 3: two stacks / gap buffer. `std::string left` (text before the cursor, end = cursor) and `std::string right` (text after the cursor, stored **reversed**, so its end = cursor). Insert = append to left. Backspace = pop from left. Moving = transfer characters between the ends. All O(k).
</details>

---

## Problem 4: Memo → LRU cache (pattern: unordered_map + list)

### Part 1

Write `class Memo` that wraps an expensive function `std::function<int64_t(int64_t)>`. `int64_t get(int64_t x)` returns `f(x)`,
calling `f` only the first time a given `x` is requested.

```cpp
Memo m([](int64_t x) { return x * x; });
assert(m.get(3) == 9 && m.get(3) == 9 && m.get(4) == 16);
assert(m.calls() == 2);
```

<details><summary>Interviewer's answers</summary>

- `f` is pure (same input → same output).
- Add `size_t calls() const` (how many times `f` really ran) for testing.
- No memory limit yet.
</details>

<details><summary>Part 2</summary>

Memory is limited: the constructor takes a `capacity`. When a new value must be stored and the cache is full, evict the
**least recently used** entry (a `get` hit counts as a use). `get` must stay O(1).

```cpp
Memo m([](int64_t x) { return x + 1; }, 2);
m.get(1); m.get(2); m.get(1);   // 1 is now most recent
m.get(3);                       // evicts 2
size_t c = m.calls();
m.get(1); assert(m.calls() == c);       // hit
m.get(2); assert(m.calls() == c + 1);   // was evicted
```
</details>

<details><summary>Part 3</summary>

1. Entries expire: the constructor also takes `ttl`, and `get(x, now)` takes the current time. An entry computed at time t is valid while `now < t + ttl`. Expired entries are recomputed.
2. *"Your eviction picks the LRU entry, but expired entries waste capacity."* When the cache is full, evict an **expired** entry if there is one, before evicting the LRU. Discuss the cost of doing that, and propose a structure that makes it efficient.
</details>

<details><summary>Key ideas</summary>

- Part 2: `std::list<std::pair<int64_t, int64_t>>` (most recent at the front) plus `std::unordered_map<int64_t, list::iterator>`. Hit: `splice` to the front, O(1). Miss when full: erase `back()` from both, O(1).
- Part 3: store `expiresAt` in the node. To find an expired entry fast: with a constant TTL, insertion order = expiry order, so a second list or queue ordered by insertion time works (O(1) amortized). With varying TTLs, use a min-heap with lazy deletion or a `std::set<{expiresAt, key}>` (O(log N)).
</details>

---

## Problem 5: Order book / matching engine (pattern: map + FIFO list + unordered_map)

### Part 1

Implement a limit order book for one instrument. `std::vector<Trade> add(int64_t id, Side side, int64_t price, int64_t qty)`.
An incoming order matches against the opposite side at the **best price first**, and **oldest first** at the same price.
It trades while prices cross (buy price ≥ ask price). Partial fills are allowed. Any remaining quantity rests in the book.
A `Trade` is `{buyId, sellId, price, qty}`, and the trade price is the **resting** order's price.

```cpp
Book b;
assert(b.add(1, Side::Sell, 101, 5).empty());
assert(b.add(2, Side::Sell, 100, 5).empty());
auto t = b.add(3, Side::Buy, 101, 7);
assert(t.size() == 2);
assert(t[0].sellId == 2 && t[0].price == 100 && t[0].qty == 5);
assert(t[1].sellId == 1 && t[1].price == 101 && t[1].qty == 2);
assert(b.bestAsk() == 101 && !b.bestBid());
```

<details><summary>Interviewer's answers</summary>

- IDs are unique (you may assert it). Prices are integer ticks. Quantity > 0.
- Add `std::optional<int64_t> bestBid() const` and `bestAsk() const`.
- Thousands of price levels and millions of orders: say the Big-O.
</details>

<details><summary>Part 2</summary>

Add `bool cancel(int64_t id)` (false if unknown or already filled) and `bool modify(int64_t id, int64_t newQty)`.
Reducing quantity **keeps** time priority; increasing it **loses** priority (moves to the back of its level). `newQty == 0` cancels.
Cancel and modify must not scan the book.

```cpp
Book b;
b.add(1, Side::Buy, 99, 5); b.add(2, Side::Buy, 99, 5);
assert(b.modify(1, 10));              // 1 loses priority
auto t = b.add(3, Side::Sell, 99, 5);
assert(t.size() == 1 && t[0].buyId == 2);
assert(b.cancel(1) && !b.cancel(1) && !b.bestBid());
```
</details>

<details><summary>Part 3</summary>

1. Market orders: `addMarket(id, side, qty)` matches at any price; any unfilled remainder is discarded (it never rests).
2. `std::vector<std::pair<int64_t,int64_t>> depth(Side s, int n) const`: the top n price levels as `{price, totalQty}`, best first.
   Interviewer: *"depth is called after every event and some levels hold 100k orders."* Make sure it doesn't iterate over orders.
</details>

<details><summary>Key ideas</summary>

- `std::map<int64_t, Level, std::greater<>> bids;` and `std::map<int64_t, Level> asks;` so `begin()` is the best price. `Level { std::list<Order> fifo; int64_t total; }`.
- `std::unordered_map<int64_t, Locator>` where `Locator = {side, price, list::iterator}` gives O(1) cancel/modify plus an O(log P) level lookup (and erasing the level when it's empty).
- Keep `total` updated on every fill, cancel and modify, so `depth` is O(n).
- Watch out: don't hold an iterator into a list or map entry that you've just erased while matching.
</details>

---

## Problem 6: Merkle tree (pattern: tree + recursion + hashing)

### Part 1

Build a Merkle tree over a list of data blocks (`std::vector<std::string>`). A leaf's hash = `H(block)`. An internal node's hash =
`H(leftHash, rightHash)`. Expose `uint64_t root() const`.
Use `H(s) = std::hash<std::string>{}(s)` and `H(a, b) = std::hash<std::string>{}(std::to_string(a) + ":" + std::to_string(b))`.

```cpp
Merkle a({"a", "b", "c", "d"}), b({"a", "b", "c", "d"}), c({"a", "b", "c", "x"});
assert(a.root() == b.root() && a.root() != c.root());
Merkle odd({"a", "b", "c"}), dup({"a", "b", "c", "c"});
assert(odd.root() == dup.root());       // consequence of the odd rule
```

<details><summary>Interviewer's answers</summary>

- At least 1 block.
- If a level has an odd number of nodes, the last one is paired with **itself**.
- Tests compare roots between trees, not exact numbers.
</details>

<details><summary>Part 2</summary>

`void update(size_t i, const std::string& block)` changes one block. It must cost **O(log N)** hash computations, not a rebuild.

```cpp
Merkle a({"a", "b", "c", "d"}), c({"a", "b", "c", "x"});
a.update(3, "x");
assert(a.root() == c.root());
```
</details>

<details><summary>Part 3</summary>

1. `std::vector<size_t> diff(const Merkle& other) const`: the indices of blocks that differ (same number of blocks). Visit only subtrees whose hashes differ. What's the cost when d blocks differ?
2. `std::vector<uint64_t> proof(size_t i) const`: the sibling hashes from leaf i up to the root, and a **static**
   `bool verify(const std::string& block, size_t i, const std::vector<uint64_t>& proof, uint64_t root)` that checks it without the tree.
</details>

<details><summary>Key ideas</summary>

- Store levels as `std::vector<std::vector<uint64_t>> levels;` (level 0 = leaves). It's simpler than nodes with pointers, and parent/child are index arithmetic: parent of i = i/2, children of i = 2i and 2i+1.
- Update: recompute the leaf, then go up one level at a time: O(log N).
- Diff: recursive from the root, descending only where the hashes differ. O(d log N).
- Proof: at each level take the sibling `i ^ 1` (itself if it's missing). Verify recomputes upward, combining in the right order depending on `i % 2`.
</details>

---

## Problem 7: Snake (pattern: deque + hash set, then BFS over states)

### Part 1

Implement Snake on an R×C grid. The snake starts with length 1 at (0,0). `int move(char dir)` with `'U' 'D' 'L' 'R'` moves the head.
Food appears one piece at a time, from a given list of positions, in order. Eating food grows the snake by 1, and the next food appears.
`move` returns the score (food eaten), or `-1` once the game is over (hit a wall or its own body). After game over, every move returns -1.

```cpp
Snake s(3, 3, {{1, 2}, {0, 1}});
assert(s.move('R') == 0);
assert(s.move('D') == 0);
assert(s.move('R') == 1);   // ate (1,2)
assert(s.move('U') == 1);
assert(s.move('L') == 2);   // ate (0,1)
assert(s.move('U') == -1);  // wall
```

<details><summary>Interviewer's answers</summary>

- Moving into the cell the tail is leaving **in the same move** is allowed (unless the snake grows on this move).
- Food never appears on the snake's body.
- R, C up to 10^4, so a move must be O(1), not O(length).
</details>

<details><summary>Part 2</summary>

1. Obstacles: the constructor takes a list of blocked cells. Hitting one ends the game.
2. Wrap-around mode (a constructor flag): leaving one edge brings you back on the opposite edge instead of ending the game.
3. Interviewer: *"Where in your code did you need to change things? Could you make the board rules pluggable?"*
</details>

<details><summary>Part 3</summary>

`int minMovesToFood() const`: the minimum number of moves for the snake in its **current** state to reach the current food, without dying.
The body moves as the snake moves. Return -1 if it's impossible. Assume length ≤ 4 and R·C ≤ 100.
</details>

<details><summary>Key ideas</summary>

- `std::deque<std::pair<int,int>> body` (front = head) plus a hash set (or `std::vector<char>` grid) of occupied cells. Move: compute the new head; if it isn't eating, pop the tail **first** (that's the tail-cell rule); then check collision; then push the head. All O(1).
- Part 2: isolate a `nextCell(head, dir) -> std::optional<cell>` and a `blocked(cell)`. The rules live there.
- Part 3: BFS over **states** (the whole body), not cells. Encode the body as a key (e.g. a string or an `int64_t` built from cell indices), with an `unordered_set` of visited states. The first time the head reaches the food = the minimum. Explain why a simple grid BFS from the head is wrong.
</details>

---

## Problem 8: Circular buffer (pattern: fixed array + indices, then windowed stats)

### Part 1

Implement a fixed-capacity FIFO ring buffer of `int64_t`: `bool push(int64_t)` (false when full), `std::optional<int64_t> pop()`,
`size()`, `empty()`, `full()`. Everything O(1), with **no allocation after construction**.

```cpp
Ring r(2);
assert(r.push(1) && r.push(2) && !r.push(3) && r.full());
assert(r.pop() == 1);
assert(r.push(3));
assert(r.pop() == 2 && r.pop() == 3 && !r.pop() && r.empty());
```

<details><summary>Interviewer's answers</summary>

- Capacity ≥ 1, given at construction.
- Don't use `std::deque` or `std::queue`: build it on a `std::vector` sized once.
</details>

<details><summary>Part 2</summary>

1. Make it a template `Ring<T>`.
2. Overwrite mode (a constructor flag): pushing when full overwrites the **oldest** element.
3. `const T& operator[](size_t i) const`, where i = 0 is the oldest element.
</details>

<details><summary>Part 3</summary>

The buffer stores the last N prices (overwrite mode). Add `double average() const` and `int64_t max() const`, both **O(1)** (amortized is OK for max).
Interviewer: *"One thread pushes prices and another thread reads them. What breaks, and what's the simplest correct fix?"* (Discussion only.)
</details>

<details><summary>Key ideas</summary>

- `head` (next to pop), `count`, and `capacity`; the tail is `(head + count) % cap`. Using `count` avoids the full/empty ambiguity of a two-index design.
- Average: a running sum. Add on push, subtract the overwritten or popped value.
- Max: a monotonic deque of `{value, sequenceNumber}`. On push, pop from its back while the value ≤ the new value; drop from its front when the sequence number has left the window.
- Threads: a data race. The simplest fix is a `std::mutex` around every operation. Single producer / single consumer can use `std::atomic` head/tail indices (mention acquire/release).
</details>
