# Activity 7 — Simple Line Editor in C

A terminal-based line editor built for the Portfolio Building studio activity.

**Team members:** [Add your team member names]  
**Course:** Portfolio Building — 3rd Semester

## Features implemented

### Core features
- Insert a line at a chosen 1-based line number.
- Delete a line by its line number.
- Display all lines with line numbers.
- Save the document to a `.txt` file and load a `.txt` file.

### Bonus features
- Search for a word or phrase and report matching line numbers.
- Find and replace text in one line or throughout the document.
- Show line and word counts.

## Data structure choice

The editor uses a **dynamic array of strings** (`char **`). Each line is separately allocated, and the pointer array grows when required. This makes displaying and accessing a line by index straightforward. Inserting and deleting require shifting pointers, which is acceptable for this small line-oriented editor.

Limits: 1,000 lines and 1,024 characters per line.

## Compile and run

Using GCC:

```bash
gcc -std=c11 -Wall -Wextra -pedantic src/line_editor.c -o line_editor
./line_editor
```

To open a text file when starting:

```bash
./line_editor notes.txt
```

On Windows PowerShell, run `.\line_editor.exe` after compiling with:

```powershell
gcc -std=c11 -Wall -Wextra -pedantic src/line_editor.c -o line_editor.exe
```

## Example session

```text
editor> insert 1
Text: Hello from the line editor
Line inserted.
editor> insert 2
Text: C programming practice
Line inserted.
editor> display
1 | Hello from the line editor
2 | C programming practice
editor> search
Search phrase: programming
Found on line 2: C programming practice
editor> stats
Lines: 2
Words: 7
editor> save notes.txt
File saved.
editor> quit
Goodbye.
```

## Project files

- `src/line_editor.c` — complete implementation.
- `HELP.md` — command reference and usage examples.
- `DESIGN.md` — data structure, command design, and core logic outline.
- `sample.txt` — small sample document for testing.
