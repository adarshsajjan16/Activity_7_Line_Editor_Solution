# Paper Design — Simple Line Editor

> Use this as the written design reference. The activity requires the team to submit its own paper design (photo or scan) as-is; this Markdown file does not replace that handwritten deliverable.

## 1. Data structure

Choose a dynamic array of strings:

- `char **lines` stores pointers to individual line strings.
- `count` stores the number of active lines.
- `capacity` stores the allocated pointer-array capacity.
- Each line is separately allocated and freed when deleted or when the document closes.

**Why:** Direct indexing makes displaying and accessing numbered lines simple. Insertion and deletion shift pointers, which is reasonable for a small document. A linked list would make insertion/deletion at a known node efficient but requires traversal to reach a line number.

## 2. Command set

- `insert n` — prompt for text and insert at 1-based line `n`.
- `delete n` — remove line `n`.
- `display` — print all lines.
- `save filename` / `load filename` — file persistence.
- Bonus: `search`, `replace`, `stats`.
- `help`, `quit`.

## 3. Core logic outline

### Insert
1. Validate that `n` is in the range `1..count+1`.
2. Allocate memory for the new text.
3. Ensure the pointer array has enough capacity.
4. Shift pointers from the end down to index `n-1`.
5. Store the new line and increment `count`.

### Delete
1. Validate that `n` is in the range `1..count`.
2. Free the selected line.
3. Shift later pointers one position left.
4. Decrement `count`.

### Display
1. If there are no lines, report an empty document.
2. Otherwise print each line with its 1-based line number.

## 4. Complexity

Let `n` be the number of lines and `L` the length of a line.

| Operation | Time complexity |
|---|---|
| Display | O(total characters) |
| Insert | O(n + L) worst case due to pointer shifting and allocation |
| Delete | O(n) due to pointer shifting |
| Search | O(total characters) |
| Save / Load | O(total characters) |

## 5. Team planning

Team members should review this design together, write their own agreed design on paper before coding, and keep the paper-design evidence for submission.
