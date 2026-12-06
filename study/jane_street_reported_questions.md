# Jane Street SWE: questions reported by candidates (collected 2026-12-05)

Not official. Sources are community and aggregator sites: PracHub, FastPrep, Aced, programhelp, Glassdoor, and the Jane Street blog.
This list covers SWE coding questions only. Quant, ML, frontend and database ones are left out.

## Games on a grid (the most reported family)
- Connect Four core state class: moves, win/draw detection, illegal moves. Follow-up: undo.
- Connect Four / Connect K (generalised).
- Connect Four with inverted gravity: simulate and return the final board.
- Connect Four with bottom push-up (discs inserted from the bottom push the column up).
- Connect-N on an infinite / unbounded board with gravity. Also: first winning move on an unbounded board.
- Bottom-insertion connect game: detect the first k-in-a-row winner.
- Gravity tic-tac-toe 3x3 (pieces drop): find the winner.
- Board simulation: bottom-insert pieces, detect uniform rows/columns.
- Tetris.
- Snake game: minimum moves to reach the apple (BFS on state).

## Interpreters / evaluators
- Expression evaluation with variables: + - * /, brackets, variables from a dictionary. Follow-ups: floor division with negatives, division by zero, empty input.
- Interpreter for a simple language: integer arithmetic plus variable assignment.
- Interpreter with load/store/arithmetic.
- Stack machine interpreter with typed int and string values; stack language with jumps.
- Evaluate a tokenized arithmetic expression; evaluate with strictly positive integer intermediate results.

## Editors
- Text editor with undo/redo. Follow-ups: batch undo, replacing a selection, command pattern, rope for large text.
- Collapsible code editor: brace matching and toggle; code folding by indentation.
- Editable text around a bounded cursor.

## Caches / data structures
- Memoization wrapper, then functions with parameters, then a size limit with LRU eviction (also Jane Street's public "Memo" example).
- Circular buffer.
- Merkle tree (Senior SWE, 2026).
- Prune every subtree of a binary tree that contains no 1.
- Decode an encrypted paragraph tree.

## Trading-flavoured
- Order matching engine: limit orders, market orders, cancels.
- Match buy and sell batches and count the backlog.
- Sort trade executions into canonical order; Top K trades.
- Streaming equivalence of two trade feeds with per-company ordering.
- Process one million quote updates per second (preallocation, extrema).
- Currency arbitrage cycle detection.

## Misc algorithmic
- Transform a sparse stream (compress zero runs into negative counts, square the non-zeros).
- Merge two insertion diffs in linear time.
- Reach a target using each number at most once (backtracking).
- Add two integers given as strings.
- Layered example: interval scheduler / tree walk, then overlaps, then cycles, then removal.
