# Jane Street SWE: patterns and every reported exercise

Every SWE coding question reported online (PracHub, FastPrep, Aced, programhelp, Glassdoor), grouped by the **pattern** behind it.
For each pattern: how to recognise it, the toolkit, a skeleton, the Big-O, the traps, and a full practice problem in
`jane_street_mock_problems.md`. Then each reported exercise with **what changes** compared to the base pattern.

> **Caveat:** titles and short summaries are what candidates reported. Many full write-ups are paywalled or were never shared.
> Where only a title is known, the description is marked *(interpretation)*. That's my reading of the title, not the real spec.
> In the interview you'd clarify those details by asking.

Priority: ★★★ = reported many times, ★★ = several times, ★ = once or twice.

---

## Pattern map (start here)

| # | Pattern | You'll hear… | Core tools | Mock problem |
|---|---|---|---|---|
| A | Grid game state / simulation ★★★ | board, drop, move, win, turn, illegal | 2D `vector`, `heights[]`, `dr/dc`, `enum class`, undo stack | 1 Connect Four, 7 Snake |
| B | Interpreters / evaluators ★★★ | program, expression, variables, instructions, evaluate | tokenizer, recursive descent, stack machine, `unordered_map`, `variant` | 2 Interpreter |
| C | Editors / cursor / brackets ★★ | text, cursor, undo, redo, braces, fold, collapse | two stacks / gap buffer, command stack, brace-matching stack | 3 Text editor |
| D | Caches / buffers / hot paths ★★ | memoize, expensive, limit, evict, buffer, last N, per second | `unordered_map` + `list`, ring buffer, preallocation | 4 Memo/LRU, 8 Circular buffer |
| E | Trading: books, feeds, trades ★★ | order, bid/ask, match, cancel, trade, feed, ticker | `map` + FIFO `list` + `unordered_map`, heap, `sort` with ties, per-key queues | 5 Order book |
| F | Trees and recursion ★★ | tree, node, subtree, hash, levels, nested | recursion (post-order), level-order BFS, index-based trees | 6 Merkle tree |
| G | Search over states / backtracking ★ | minimum moves, reach target, each at most once | BFS on encoded states, DFS + pruning, memo | 7 Snake (Part 3) |
| H | Streams and sequences, one pass ★ | stream, run, sparse, diff, merge, streak | two pointers, running state, grouping | (warm-ups) |
| I | Design follow-ups ★ | library, API, abstraction, reusable | classes, interfaces, separation of concerns | any Part 3 discussion |
| J | Puzzles / math (mostly quant) ★ | clock, dice, expected value, digits | formula or brute-force simulation | — |
| K | **Complete catalog**: every building block, design pattern and follow-up type, plus gap drills | — | — | 9 short drills |

---

## A. Grid game state / simulation ★★★

**Recognise it:** a board or grid, players taking turns or a piece moving each step, "is there a winner", "illegal move", "return the final board".

**Toolkit**
- Board: `std::vector<std::vector<int8_t>> cells(R, std::vector<int8_t>(C, 0));` (0 = empty, 1/2 = players). Small and fixed: `std::array`.
- `std::vector<int> heights(C)` → a drop is O(1).
- `enum class Result { Continue, Win, Draw, Illegal };`, so you never return magic ints.
- Win check **around the last move only**: for 4 directions `{0,1}, {1,0}, {1,1}, {1,-1}`, count matching pieces forward and backward, then win if `1 + fwd + back >= K`. O(K).
- Undo: a stack of moves (`std::vector<Move>`).
- Unbounded board: sparse `std::unordered_map<Key, int8_t>`. Encode `(row, col)` into one `int64_t` key, or use `std::map<std::pair<…>>`.

**Skeleton**
```
play(col):
  if gameOver or col out of range or column full -> Illegal (state unchanged)
  row = heights[col]++ ; cells[row][col] = player
  if countLine(row, col) >= K -> Win, gameOver
  else if moves == R*C -> Draw
  else switch player -> Continue
```

**Big-O:** move O(1) + win check O(K). Memory O(R·C), or O(pieces) when sparse.

**Traps:** row 0 at the bottom vs at the top (pick one and say it); bounds checks before indexing; switching player on an illegal move;
checking the whole board after every move (O(R·C·K)); forgetting a draw; forgetting to block moves after game over.

**Practice:** Mock Problem 1 (Connect Four) and Problem 7 (Snake).

### Reported exercises

| Exercise | Source | What changes vs. base Connect Four |
|---|---|---|
| **Connect Four core state class**: moves, win/draw, illegal moves, then **undo** | programhelp (Super Day), Aced | The base pattern exactly. Undo = pop the move stack, decrement the height, clear the cell, restore the player and status. |
| **Connect Four → Connect K** | Aced (Senior SWE 2026, screen) | R, C, K as parameters. The direction-count win check already generalises; a hard-coded 4-cell check doesn't (a reason to write it generically from the start). |
| **Inverted-gravity Connect Four, return the final board** | PracHub ★ Easy | Pieces stack from the **top** (or gravity flips mid-game, *interpretation*). Make "where does the piece land" one function: `landingRow(col)`. Returning the board means writing it out as rows of chars. Ask whether play continues after a win. |
| **Connect Four with bottom push-up** | PracHub Medium | Inserting at the bottom **pushes the column up**: every piece in that column changes row. ⚠️ "Check only around the last move" **breaks**, because all shifted pieces can form new lines. Recheck every cell in that column (H cells × 4 directions × K). A column as `std::deque<int8_t>` makes `push_front` O(1). Both players may get a line from one move, so ask what happens then. |
| **Bottom-insertion connect game: first k-in-a-row winner** (half-plane board) | PracHub Medium (Intern) | Push-up rule + unbounded width + "return **which move** first produced a winner". Simulate the moves, check after each, return the index. |
| **Connect-N on an infinite board with gravity** | PracHub Medium (MLE); Glassdoor "infinite width" | Sparse storage: `unordered_map<int64_t col, vector<int8_t>>` (a column grows upward). Lookups for the win check go through the map (missing = empty). Memory O(pieces). |
| **First winning move in a gravity drop game on an unbounded board** | PracHub Medium | Given a move list, return the first move that wins (*interpretation*), **or** find a column that wins immediately. For the latter, only columns within K−1 of an occupied column can matter: simulate, check, undo for each candidate. |
| **Gravity tic-tac-toe 3×3, find the winner** | PracHub Easy | Tiny board: a brute-force check of all 8 lines is fine and clearer. Say why that's OK (constant size). |
| **Board simulation: bottom-insert pieces, detect uniform rows and columns** | PracHub Medium (Intern, MLE) | The win condition is "a whole row/column is one player". Keep counters `rowCount[r][player]` and `colCount[c][player]` for O(1) detection, **but** with push-up the rows shift, so the row counters must be updated for every shifted piece (O(H) per insert). |
| **Tetris** | Aced (intern) | A piece = a list of `(dr, dc)` offsets; rotation = map `(r, c) → (c, −r)` then normalise. Move: "can place?" (bounds + collisions), else lock. Line clear: remove full rows (erase from the board vector, insert an empty row at the top), then score. Separate the rules (`canPlace`, `lock`, `clearLines`) into small functions. |
| **Snake: minimum moves to reach the apple** | PracHub Hard | Simulation (deque body) + **BFS over states**. See pattern G. |
| **Two-Tower strategy game** | FastPrep (Onsite, Hard), title only | *(interpretation)* A two-player game with towers: likely game state plus maybe optimal play via recursion/minimax with memo. Ask for the rules; model the state as a small struct, and moves as functions on the state. |

---

## B. Interpreters / evaluators ★★★

**Recognise it:** "program", "lines", "instructions", "evaluate the expression", "variables", "stack language", "load/store".

**Toolkit**
- **Tokenizer** first: split into tokens (`std::istringstream` if space-separated; otherwise a manual scan: digits → number, letters → name, single char → operator).
- **Recursive descent** for infix with precedence:
  `expr = term (('+'|'-') term)*` · `term = factor (('*'|'/') factor)*` · `factor = number | name | '(' expr ')' | '-' factor`.
  Each rule is a function that takes `size_t& pos` and returns a value.
- **Stack machine** for postfix/instruction languages: `std::vector<Value> stack`, a program counter `pc`, and `switch` on the opcode.
- **Variables:** `std::unordered_map<std::string, int64_t>`. **Scopes:** `std::vector<std::unordered_map<…>>`.
- **Typed values:** `using Value = std::variant<int64_t, std::string>;` then `std::holds_alternative` / `std::get` / `std::visit`.
- **Errors:** a small exception type (`struct EvalError { std::string msg; };`) thrown deep and caught per line, or `std::optional`/`std::expected`-like returns.

**Skeleton (recursive descent)**
```
int64_t expr(pos):  v = term(pos);  while tok[pos] is + or -: op = tok[pos++]; r = term(pos); v = op(v, r)
int64_t term(pos):  same with * and /
int64_t factor(pos): number -> value | name -> lookup (error if missing) | "(" -> v = expr(pos); expect ")"
```

**Big-O:** O(tokens) per line. Variable lookup O(1) average, or O(scope depth) with scopes.

**Traps:** C++ `/` truncates toward zero (floor division needs a fix-up); division by zero; integer overflow; precedence and
left-associativity (`8 - 3 - 2 = 3`); unary minus; mixing parsing with executing (keep them separate); not resetting state per line on error.

Floor division fix: `int64_t q = a / b; if ((a % b != 0) && ((a < 0) != (b < 0))) --q;`

**Practice:** Mock Problem 2 (Interpreter).

### Reported exercises

| Exercise | Source | What changes |
|---|---|---|
| **Expression evaluation with variables**: `+ - * /`, brackets, variables from a dictionary; follow-ups: **floor division with negatives**, division by zero, empty string | programhelp (phone screen 1) | The base recursive descent. Variables are passed in as `unordered_map`. Floor division uses the fix above. Empty input is an error or 0 (ask). |
| **Interpreter for a simple language: integer arithmetic + variable assignment** | PracHub Medium | Lines of `name = expr` / `print`. A state map persists across lines. Mock Problem 2 Part 1–2. |
| **Interpreter for a small language with load, store and arithmetic** | PracHub Medium (Intern); FastPrep phone | Instruction-level: `LOAD x`, `STORE x`, `ADD`… on a stack or accumulator. A loop over instructions with `switch`; memory = map name → value. Errors: empty stack, unknown variable. |
| **Stack machine interpreter with typed int and string values** | PracHub Easy | `std::variant<int64_t, std::string>` on the stack. `ADD` on two ints adds; on strings maybe concatenates; mixed types = error (ask). `std::visit` or `holds_alternative` checks. |
| **Stack language with jumps** ("Instrument Stack Language Jumps", "Run a Stack Language Interpreter") | FastPrep phone | Add a program counter and `JMP`/`JZ label`. **Pre-pass** to build `unordered_map<label, index>`. Guard against infinite loops (step limit; ask). |
| **Evaluate a tokenized arithmetic expression** | PracHub Hard | Tokens already given (no lexer). Hard because of precedence, parentheses, unary minus, maybe exponent/right-associativity. Recursive descent, or shunting-yard (two stacks: values and operators). |
| **Evaluate expressions with strictly positive integer intermediate results** | PracHub Medium (Intern, locked); FastPrep "Positive-Integer Expression Evaluation" | After **every** operation check: result > 0, and division exact (`a % b == 0`); otherwise the expression is invalid. A recursive descent where each op validates. A possible follow-up: search for expressions reaching a target (that's pattern G). |
| **Add two integers given as strings** | FastPrep phone | Big-number addition: from the right, digit by digit with a carry. Handle different lengths, signs if asked, leading zeros. |
| **Sum two bounded signed integers using a supplied sum method** | PracHub Easy | *(interpretation)* Detect or handle overflow at the bounds: check before adding (`a > MAX - b`), or decompose. Talk about two's complement and `int64_t` limits. |
| **Implement a compiler for a custom language** | PracHub Hard (MLE) | Bigger version: tokenizer → parser → AST (`struct Node` with `unique_ptr` children) → evaluate or emit stack-machine code. The value is clean separation of stages. |

---

## C. Editors / cursor / brackets ★★

**Recognise it:** text, cursor, insert/delete, undo/redo, matching braces, folding/collapsing, "render the visible text".

**Toolkit**
- Small text: one `std::string` (insert/erase O(N)). Large text: **two stacks / gap buffer**: `left` (before the cursor) and `right` (after the cursor, reversed). Edits and moves are O(change).
- **Undo/redo:** two stacks of edit records (command pattern): `{type, pos, text, cursorBefore}`. Undo applies the inverse and pushes to redo; a new edit clears redo. Batch undo = a group of records treated as one.
- **Brace matching:** one pass with a stack of open indices → `std::vector<int> match(n, -1)`. Unbalanced = error.
- **Folding:** a set of folded blocks (`std::set<int>` of start lines, or `std::vector<bool>`); rendering skips folded ranges.
  Indentation folding: a block = the following lines with greater indentation, found with a stack of `(indent, line)`.
- **Rope** (balanced tree of string pieces, O(log N) edits): know what it is and when you'd use it; you won't implement one in 60 min.

**Big-O:** two-stack edits O(k); undo O(size of edit); brace matching O(N) once, then O(1) per query.

**Traps:** cursor clamping; undo restoring the cursor too; redo cleared on new edits; off-by-one errors in ranges; reversing the right stack.

**Practice:** Mock Problem 3 (Text editor).

### Reported exercises

| Exercise | Source | What changes |
|---|---|---|
| **Text editor with undo/redo**; follow-ups: **batch undo**, **replace selection**, **command pattern**, **rope for large text** | programhelp (phone screen 2) | Base pattern. Batch undo = record groups (begin/end batch, or merge consecutive typing). Replace selection = delete + insert recorded as **one** command. Rope = discuss the complexity (O(log N) edits vs O(N) for a string). |
| **Parentheses problem extended into a code-editor design** | Glassdoor summary | Start: validate brackets with a stack. Then: where does each bracket's match sit (`match[]`), then which blocks are collapsible, then the editor operations. Keep the bracket logic in its own class so the editor reuses it. |
| **Collapsible code editor: brace matching and toggle** | PracHub Medium (locked); FastPrep "Code Editor Folding" (Onsite) | `match[]` from a stack pass; `toggle(line)` flips a folded flag for the block starting there; `visibleLines()` walks the text and jumps from a folded `{` to its matching `}`. Edits invalidate `match[]`, so recompute (O(N)) or discuss incremental updates. |
| **Code editor with block shrink and expand (code folding by indentation)** | PracHub Medium (MLE) | Blocks by **indentation** instead of braces: a block = the header line + following lines with deeper indent. Compute block ends with a stack of indents. Nested folds: an expanded parent with a folded child. |
| **Maintain editable text around a bounded cursor** | PracHub Hard | *(interpretation)* addText / delete / move with a cursor, and return up to k characters around the cursor. The two-stack/gap buffer makes every operation O(k). Hard because the naive `std::string` is O(N) per op and fails at scale. |

---

## D. Caches / buffers / hot paths ★★

**Recognise it:** "expensive function", "memoize", "limited memory", "evict", "last N", "buffer", "per second", "latency", "millions of updates".

**Toolkit**
- **Memo:** `std::unordered_map<Key, Value>`. Multiple arguments: `std::tuple` key with a custom hash, or encode the arguments into a string or `int64_t`.
- **Recursive memoization (Jane Street's "Memo" example):** a memo wrapper around a recursive function doesn't help if the inner recursive calls call the **raw** function. The recursion must go through the memoized version (pass "self" as a parameter: open recursion).
- **LRU:** `std::list<std::pair<K,V>>` + `std::unordered_map<K, list::iterator>`; `splice` on a hit, `pop_back` to evict. All O(1).
- **Ring buffer:** a `std::vector<T>` sized once + `head` + `count`; index `(head + i) % cap`.
- **Hot paths:** preallocate (`reserve`, or fixed arrays indexed by a dense instrument id), avoid per-update allocation and hashing of strings (map symbols → ints once), update aggregates **incrementally** instead of recomputing.

**Traps:** returning a reference into a map you then modify; LRU forgetting to move on a hit; evicting from the list but not the map;
ring buffer full/empty ambiguity; `operator[]` silently inserting.

**Practice:** Mock Problems 4 (Memo → LRU) and 8 (Circular buffer).

### Reported exercises

| Exercise | Source | What changes |
|---|---|---|
| **Memoization wrapper → functions with parameters → size limit (LRU)** | programhelp (Super Day recursion round); Jane Street blog "Memo"; Glassdoor | Exactly Mock 4. The extra recursion twist: memoize a recursive function (e.g. Fibonacci) so the **inner** calls hit the cache (open recursion). Multi-parameter keys need a hash. |
| **Implement a circular buffer** | PracHub Medium (locked) | Mock 8. Ask: overwrite when full or reject? Template? Iteration? Thread safety (discussion)? |
| **Process one million quote updates per second**: preallocated storage, instrument ownership, current extrema, latency measurement | PracHub Medium (Intern, locked) | Dense ids (`unordered_map<string,int>` once at subscribe time, then `std::vector<Quote>` indexed by id), no allocations on update, track the current best/extrema per instrument incrementally, and measure latency with `std::chrono::steady_clock`. "Ownership" = who owns or updates each instrument (one writer per instrument avoids locks). |
| **Optimize trade PnL table updates** (incremental aggregation, overlapping predicates, caching) | PracHub Hard (locked) | *(interpretation)* Many aggregate views (e.g. by trader, by desk, by symbol) over one trade stream: on each trade, update only the affected aggregates (map from key → running total) instead of recomputing tables. Overlapping predicates = a trade can count in several groups. |

---

## E. Trading: order books, feeds, trades ★★

**Recognise it:** orders, bids/asks, match, cancel, trades, executions, feeds, tickers, "best price", "per symbol".

**Toolkit**
- **Book:** `std::map<Price, Level, std::greater<>>` bids, `std::map<Price, Level>` asks; `Level { std::list<Order>; int64_t total; }`;
  `std::unordered_map<OrderId, Locator{side, price, list::iterator}>` for O(1) cancel.
- **Matching loop:** while the incoming order has quantity and the best opposite level crosses: fill against the front of that level's FIFO, record a trade, pop filled orders, erase empty levels.
- **Sorting with tie-breaks:** a comparator over several fields (`std::tie` with all fields in the same direction, or explicit `if`s).
- **Top K:** min-heap of size K (O(N log K)), or `nth_element` + sort the K (O(N + K log K)), or `partial_sort`.
- **Per-key streams:** `std::unordered_map<Key, std::deque<…>>` (a queue per company/symbol).
- **Grouping/summaries:** `std::map<Ticker, Agg>` (ordered output) or `unordered_map` + sort at the end.

**Traps:** trade price = the resting order's price; partial fills; erasing an empty level while iterating; iterator invalidation on erase;
cancelling an already-filled order; quantity 0; ties in sort order not specified (ask!).

**Practice:** Mock Problem 5 (Order book).

### Reported exercises

| Exercise | Source | What changes |
|---|---|---|
| **Order matching engine: limit orders, market orders, cancels** | PracHub Medium; FastPrep Onsite (Heap/Simulation); FastPrep design "Crypto Order Matching Engine" | Mock 5. FastPrep tags it **heap**: a heap works for "best price" if you use lazy cancellation, but a `map` gives you cancel and depth too. Be ready to compare the two. |
| **Match buy and sell batches and count the backlog** | PracHub Medium | *(interpretation)* Batches of buys and sells arrive; match by price (highest buy with lowest sell while they cross); report how many remain unmatched. Two heaps (max-heap of buys, min-heap of sells), or two maps with counts. Backlog = the sum of what's left. |
| **Sort trade executions into a canonical order** | PracHub Easy; FastPrep "Sort Trades" (Phone + Onsite) | A multi-key comparator (e.g. time, then id, then side). Use `std::stable_sort` if "keep the original order on ties" is required. Clarify every tie-break. |
| **Top K trades** | FastPrep phone (10 reports, one of the most common) | Min-heap of size K by trade value: O(N log K) with O(K) memory, good for streaming. Or `nth_element` if all data is in memory. Ties: ask. Follow-up: top K **per ticker** = `unordered_map<ticker, heap>`. |
| **Streaming equivalence of two trade feeds with per-company ordering** | PracHub Medium (Quant Researcher, Intern) | Two feeds of `(company, trade_id)` must contain the same trades in the **same order per company** (global order may differ). Keep `unordered_map<company, deque<id>>` of the pending items from whichever feed is ahead; when the other feed's item arrives, it must equal the front. Mismatch → not equivalent. O(1) per event. |
| **Biggest daily move and longest rising streak** | FastPrep (OA + Onsite) | One pass over prices: `max(|p[i] − p[i−1]|)` and the current/best streak counters. Watch out for days with no data and equal prices (does that break the streak? ask). |
| **Price deviation alerts** | FastPrep OA | *(interpretation)* Alert when a price deviates more than X from a moving average/window: a sliding window with a running sum (deque), or the previous price. |
| **Trade blotter summary by ticker / transaction fees by instrument / product profit summary** | FastPrep OA (database-tagged) | Group-by: `std::map<ticker, Summary>` accumulating count, volume, notional, fees; output in sorted order. |
| **Detect a currency arbitrage cycle** | PracHub Medium | A graph with weights `−log(rate)`; a negative cycle = arbitrage. **Bellman-Ford** from all-zero distances, then rebuild the cycle via the parent pointers (walk V steps back first to be sure you're inside the cycle). Not Dijkstra (negative edges). |
| **Design exchange and instrument abstractions for quote arbitrage** (stale quotes, uncertain fills) | PracHub Medium (Intern, locked) | Design-heavy: `Exchange`, `Instrument`, `Quote{price, size, timestamp}` classes; staleness = timestamp checks; uncertain fills = order states (`Pending/Filled/Rejected`). See pattern I. |

---

## F. Trees and recursion ★★

**Recognise it:** tree, nodes, children, subtree, levels, nested structure, hash of children, "remove all subtrees that…".

**Toolkit**
- Node: `struct Node { T val; std::unique_ptr<Node> left, right; };`, or `std::vector<std::unique_ptr<Node>> children` for N-ary trees. Traversal functions take `const Node*`.
- **Post-order recursion** when a node's answer depends on its children (pruning, heights, sums, hashes).
- **Level order (BFS + `q.size()` per level)** for anything "per level".
- **Index-based trees** (`levels[d][i]`, parent `i/2`, children `2i`, `2i+1`) when the shape is fixed (Merkle, heaps, segment trees).

**Traps:** a null check first in every recursive function; deep recursion (stack overflow on degenerate trees, so mention an iterative alternative);
modifying the tree while iterating; ownership (`unique_ptr` children, raw non-owning parent pointer).

**Practice:** Mock Problem 6 (Merkle tree).

### Reported exercises

| Exercise | Source | What changes |
|---|---|---|
| **Implement a Merkle tree** | Aced (Senior SWE 2026) | Mock 6: build, update O(log N), diff, proofs. |
| **Prune every subtree of a binary tree that contains no 1** | PracHub Medium | Post-order: `bool containsOne(Node*& n)` prunes the children first, then if `val != 1` and both children are gone, delete the node (`n.reset()` with `unique_ptr`). Returns whether to keep it. O(N). |
| **Maximum-scoring consecutive tree levels** | FastPrep phone | *(interpretation)* Compute each level's sum with BFS, then find the best run of consecutive levels: a maximum-subarray (Kadane) over level sums, or a fixed window of size k (prefix sums). |
| **Tree selection and visibility** | FastPrep phone, title only | *(interpretation)* A UI tree (folders) where nodes can be selected/collapsed; "visible" = every ancestor is expanded. DFS passing an `ancestorsExpanded` flag. Selecting a parent may select its subtree (propagate down) and update the parents' partial state (propagate up). |
| **Decode an encrypted paragraph tree** | PracHub Hard | *(interpretation)* A tree whose nodes hold encoded text fragments; decode recursively and concatenate in traversal order. Ask for the encoding rule. The structure is a DFS with string building (pass an output `std::string&`). |
| **Layered example: interval scheduler / tree walk → overlaps → cyclic → removal** | techinterview.org | A tree walk becomes a graph walk once cycles appear: add a `visited` set. Removal = maintain parent links or rebuild. |

---

## G. Search over states / backtracking ★

**Recognise it:** "minimum number of moves" where the **state is more than a position**; "using each number at most once"; "all ways"; "can we reach".

**Toolkit**
- **BFS over states:** state = a struct or an encoded key (`std::string`, or `int64_t` built from small fields). `std::unordered_set<Key> seen`. The first time the goal appears = the minimum moves.
- **Backtracking:** DFS that chooses, recurses, then un-chooses; prune early (bounds, sorting); memoize `(index, remaining)` when sub-results repeat.
- **Enumeration:** when the space is small (dates, digits), just generate and test. Say the size out loud to justify it.

**Traps:** state explosion (estimate the size: e.g. snake body positions); forgetting to undo in backtracking; BFS where the state doesn't include everything that affects future moves (e.g. ignoring the snake's body).

**Practice:** Mock Problem 7 Part 3 (Snake min moves).

### Reported exercises

| Exercise | Source | What changes |
|---|---|---|
| **Snake game: minimum moves to reach the apple** | PracHub Hard | State = the entire body (the tail moves too). BFS over encoded bodies. Grid BFS from the head is **wrong** because cells free up as the snake moves. |
| **Reach a target using each number at most once** | PracHub Hard | *(interpretation)* Subset sum / "make the target with + − * /" from a list. Backtracking with a `used` mask; memo on `(mask, value)` if values repeat. With only + over positive ints: DP over sums, O(N·target). |
| **Count palindromes of a given length** | FastPrep phone | Count = choices for the first half only: with alphabet A and length L, `A^ceil(L/2)` (careful with leading zeros if they're numbers). Or enumerate and test for small L. |
| **Next date with all different digits / day of the week years later** | FastPrep phone | Enumerate day by day (the space is small) with a correct leap-year rule; or `std::chrono` calendar types (C++20) for date arithmetic. |
| **Fewest bills to pay every amount** | FastPrep phone | *(interpretation)* Choose bill denominations so every amount 1..N is payable, minimising the count. A greedy powers-of-two style argument, or DP. Ask for the exact rules. |
| **Smallest and largest numbers with a given digit product** | FastPrep phone | Smallest: factor the product greedily by digits 9→2, then sort ascending. Largest with a fixed length: arrange descending, filling with 1s. Product 0 and 1 are edge cases. |
| **Count the 2s from 1 to n** | FastPrep phone (Hard) | Digit DP / per-position counting: for each power of 10, count from the higher part, the current digit and the lower part. O(log n). Brute force O(n log n) first, then optimise (a classic "find the flaw" follow-up). |
| **Digit orders divisible by 15** | FastPrep phone | Divisible by 15 = by 3 (digit sum, independent of order) **and** by 5 (last digit 0 or 5). Count permutations ending in 0/5, handling duplicate digits and leading zeros. |

---

## H. Streams and sequences, one pass ★

**Recognise it:** stream, runs, sparse/dense, diff, merge, "in linear time", "single pass".

**Toolkit:** running state variables; **two pointers** over two sorted sequences; grouping by key into a map; output built as you go
(`reserve` the output vector).

**Traps:** forgetting to flush the last run at the end; off-by-one errors in position adjustments; huge inputs mean no O(N²).

### Reported exercises

| Exercise | Source | What changes |
|---|---|---|
| **Transform a sparse stream: compress zero runs into negative counts, square non-zero tokens** | PracHub Easy | One pass: count consecutive zeros; on a non-zero (or at the end), flush `-count` if count > 0, then emit `x*x`. Don't forget the final flush. Overflow on squaring → `int64_t`. |
| **Transform a sparse time-code stream into dense rows** (lexicographically ordered columns) | PracHub Easy (New Grad) | Group events by time (`std::map<time, std::map<code, value>>`); the column set = all codes, sorted (`std::set<std::string>`); emit one row per time with blanks/defaults for missing codes. |
| **Merge two insertion diffs in linear time** | PracHub Medium | Two lists of `(position, value)` insertions, sorted by position, each relative to the same base: two-pointer merge, where the positions from one list are **shifted** by the number of insertions already taken from the other at or before that point. Define the tie rule (ask). O(N + M). |
| **Merge-style follow-ups: order out-of-sequence trades** | PracHub | `stable_sort` by a canonical key; or a min-heap if the records arrive as a stream with bounded disorder. |

---

## I. Design follow-ups ★

**Recognise it:** "make this reusable", "turn it into a library/API", "abstractions for…", "message flow", "how would you test it".

**What they look for:** clear class boundaries (rules vs. state vs. I/O), `enum class` for states and results, no global state, small
functions with one job, invariants you can assert, error handling that's explicit (return types or exceptions, chosen and explained),
testability (the core logic doesn't print or read input).

### Reported exercises

| Exercise | Source | What changes |
|---|---|---|
| **Turning interview code into a reusable library/API** (refactor a game engine) | PracHub Medium (Intern) | Split `Game` (pure rules + state, no I/O) from the `Board` representation and the front-end. Expose a minimal API (`play`, `status`, `undo`, `legalMoves`). Make the board size and rules configurable. Add tests. Talk about which types are public and which are internal. |
| **Design exchange–trading system message flow** (OMS/EMS ↔ exchange, idempotency) | PracHub Easy | Message types (New/Cancel/Ack/Fill/Reject), unique client order ids, **idempotent** handling (a duplicate message with the same id is ignored, via a seen-id set), and order state machine transitions. |
| **Design exchange and instrument abstractions for quote arbitrage** | PracHub Medium (locked) | See E. Interfaces for exchanges, quote staleness, order lifecycle under uncertain fills. |
| **Validate order book data across multiple databases** | PracHub Easy | Compare snapshots from different stores: normalise to a common format, key by `(order id)` or `(price level)`, and report missing, extra and different records. Hash maps on both sides. |

---

## J. Puzzles / math (mostly reported for quant roles) ★

These show up on FastPrep tagged "Phone", but mostly for trading roles. For SWE they're low priority. If one comes up, say the formula,
then **write a small simulation to check it**. That's a very Jane Street move.

Examples reported: angle between clock hands (`|30h − 5.5m|`, take `min(x, 360 − x)`); expected flips for k heads in a row
(`2^(k+1) − 2`); dice and coin games; probability two people meet; average speed over laps (harmonic mean, not arithmetic);
the grandmother's age; workers finishing one job together (rates add: `1/(1/a + 1/b)`).

---

## K. Complete catalog: every building block a problem can be made of

The reported questions above are samples. Any new problem is a **combination** of the blocks below. If you can recognise each
block and know its cost, an unseen problem becomes "which blocks is this?".
Status: ✅ = covered by a mock problem · 📄 = covered in the docs (study guide / this file) · ⚠️ = gap, see the drills below.

### K1. Algorithmic techniques

| Technique | You'll hear… | Typical cost | Status |
|---|---|---|---|
| Simulation / state machine (tick by tick, turn by turn) | game, step, rules, status | O(steps × work per step) | ✅ Mock 1, 7 |
| Parsing / recursive descent | expression, program, nested | O(tokens) | ✅ Mock 2 |
| Stack matching, monotonic stack | brackets, "next greater", histogram | O(N) | ✅ Mock 3 / 📄 guide §5 |
| Hash map lookup / counting / grouping | by id, by name, frequency, group by | O(1) avg per op | ✅ everywhere |
| Ordered map: floor/ceiling, range, min/max that changes | best price, nearest, next, in order | O(log N) | ✅ Mock 5 |
| Heap: top-K, merge K streams, **event-driven simulation** | top K, earliest, next event | O(log N) per op | 📄 / ⚠️ drill 7 |
| Sliding window (deque, running sums) | last N seconds, window, rate | O(1) amortized | ⚠️ drill 1 |
| **Intervals**: merge, overlap, booking, sweep line | meetings, bookings, ranges, capacity | O(log N) per booking / O(N log N) sweep | ⚠️ drills 2, 3 |
| Prefix sums | range sums, cumulative | O(1) per query | 📄 guide |
| Binary search (`lower_bound`, **on the answer**) | sorted, first time ≥ t, minimum capacity such that | O(log N) or O(N log range) | ⚠️ drill 8 |
| Two pointers / merge | two sorted lists, in linear time | O(N + M) | 📄 H |
| BFS / DFS on grids and graphs | reachable, connected, fewest steps | O(V + E) | ✅ islands, Mock 7 |
| **Topological sort / dependencies**, cycle detection | before, depends on, build order | O(V + E) | ⚠️ drill 4 |
| Shortest paths (Dijkstra / Bellman-Ford) | cheapest, cost, arbitrage | O((V+E) log V) / O(V·E) | 📄 guide §9 |
| **Union-find** | connect, same group, merging groups online | ~O(1) per op | ⚠️ drill 5 |
| **Trie** | prefix, autocomplete, starts with | O(length) | ⚠️ drill 6 |
| Recursion on trees | tree, subtree, nested | O(N) | ✅ Mock 6 |
| Backtracking / BFS over states | all ways, minimum moves with complex state | exponential, so prune | ✅ Mock 7 Part 3 |
| Memoization / small DP | count ways, min cost, overlapping subproblems | O(states × transitions) | ✅ Mock 4 / ⚠️ drill 9 |
| Greedy | always take the best local choice | often O(N log N) | 📄 G |
| Caching (LRU, TTL) | memory limit, evict, expire | O(1) | ✅ Mock 4 |
| Ring buffer / preallocation | fixed size, last N, hot path | O(1) | ✅ Mock 8 |
| Bit tricks (masks for small sets) | each at most once, flags, subsets | O(1) per op | 📄 G (minor) |

### K2. Design patterns that show up in Part 2/3

| Pattern | Where it appears | Status |
|---|---|---|
| Command + undo/redo stacks | editors, games, transactions | ✅ Mock 3, Mock 1 Part 2 |
| Strategy / pluggable rules (a variant = a different rule function) | game variants, board modes | ✅ Mock 1, 7 Part 2 |
| Explicit state machine (`enum class` states + transitions) | order lifecycle, game status, parser | ✅ Mock 1, 5 |
| Event stream processing (handle one event at a time, keep running state) | feeds, quotes, trades | ✅ Mock 5 / 📄 E |
| Ownership and lifetime (`unique_ptr` children, raw observers, no dangling) | trees, nodes, caches | 📄 guide |
| Error handling (`enum` results, `std::optional`, exceptions: pick and justify) | every API | ✅ everywhere |
| Separation of concerns (rules vs. state vs. I/O) | "make it a library" | 📄 I |

### K3. The kinds of follow-up (how Part 2/3 is built)

Almost every follow-up is one of these. For each, prepare the reflex:

| Follow-up | Example | Your reflex |
|---|---|---|
| **Generalise** a constant | 4 → K in a row, 2 players → N, int → any type | Don't hard-code from the start; constants become constructor parameters; templates if types vary |
| **Add history** | undo, redo, replay, "state at time t" | Stack of commands / inverse ops; or snapshots + log |
| **Scale it / find the flaw** | 50 MB file, 1M updates/s, K = 1000 | Say the Big-O of every operation; find the O(N) one; pick the structure that removes it |
| **A new rule that breaks an invariant** | push-up gravity, overlapping intervals, cyclic tree | Find which assumption your code relied on (e.g. "only the last move changes"), then fix that spot only |
| **Remove / cancel things** | cancel order, delete interval, evict | Need handles: hash map id → iterator into a stable container (`list`, `map`) |
| **Unbounded input** | infinite board, stream that doesn't fit in memory | Sparse hash maps; single pass with bounded state |
| **Invalid input / errors** | illegal move, division by zero, unknown id | Decide: reject + unchanged state; say it out loud; assert in tests |
| **Concurrency (discussion)** | another thread reads/writes | Data race → mutex first; then single writer, atomics, SPSC queue |
| **Testing** | "how would you test this?" | Edge cases list, invariants (assert after each op), randomized test vs. a brute-force version |

### K4. Gap drills (Part 1 only, 15 minutes each)

Short statements that cover the ⚠️ blocks. Do each as a 15-minute Part 1 with 3 asserts. In a live session, Claude can extend any of them to Parts 2–3.

1. **Rate limiter.** `bool allow(std::string user, int64_t t)`: true if the user has made fewer than N allowed calls in the window `(t − W, t]`. Timestamps are non-decreasing. *(sliding window: `unordered_map<user, deque<t>>`)*
2. **Meeting room booking.** `bool book(int64_t start, int64_t end)` for half-open intervals `[start, end)`; reject if it overlaps an existing booking. *(`map<start, end>`; check `lower_bound(start)` and its predecessor)*
3. **Max concurrency.** Given a list of intervals, return the maximum number that overlap at any instant; then support `add` online. *(sweep line: `map<time, delta>`, or sort the start/end events; ties: end before start for half-open intervals)*
4. **Build order.** Tasks with dependencies `(a before b)`: return a valid order, or report a cycle. *(Kahn: in-degree + queue; a cycle if fewer than V are output)*
5. **Network groups.** `connect(a, b)`, `bool connected(a, b)`, `int groups()`, with arbitrary string ids. *(union-find with path compression + union by size; map strings → ints)*
6. **Autocomplete.** `insert(word)`, `int countPrefix(prefix)`, then the top 3 words by frequency for a prefix. *(trie: node = `array<unique_ptr<Node>,26>` or `unordered_map<char, …>`, plus a count per node)*
7. **Bank teller simulation.** Customers arrive `(time, serviceDuration)`; K tellers; return each customer's finish time. *(min-heap of teller free times; event-driven simulation)*
8. **Time-series store / binary search.** `set(key, value, t)`, `get(key, t)` returns the value at the latest time ≤ t. Then: the minimum ship capacity to deliver packages in order within D days. *(`map` + `upper_bound`; binary search on the answer)*
9. **Grid paths DP.** Count paths from top-left to bottom-right moving right/down with obstacles; then the minimum-cost path. *(`dp[r][c] = from top + from left`; overflow → `int64_t`)*

---

## How to use this document

1. Do the **mock problem** for a pattern (in `jane_street_mock_problems.md` or live with Claude).
2. Then read that pattern's **reported exercises**. For each one, say out loud in 30 seconds: data structures, the key change from the mock, the Big-O, and one trap.
3. Pick **one** exercise per pattern that feels unfamiliar and write Part 1 of it (15 minutes).
4. Before the interview, reread only the **Pattern map** and each pattern's **Traps**.
