# Line Editor Help

Run the program with `./line_editor` or load a file at startup with `./line_editor filename.txt`.

All line numbers start at **1**.

| Command | Description | Example |
|---|---|---|
| `insert <n>` | Insert text at line `n`; existing lines at and after it move down. The editor then prompts for the text. | `insert 2` |
| `delete <n>` | Delete line `n`. | `delete 2` |
| `display` | Display all lines with their line numbers. | `display` |
| `save <file>` | Save all lines to a text file. | `save notes.txt` |
| `load <file>` | Replace the current document with the contents of a text file. | `load notes.txt` |
| `search` | Search for a phrase; the editor prompts for the phrase and prints matching line numbers. | `search` |
| `replace` | Replace a phrase in one line or across all lines. The editor prompts for scope, line (if needed), old text, and new text. | `replace` |
| `stats` | Show the number of lines and words. | `stats` |
| `help` | Show the command list. | `help` |
| `quit` / `exit` | Exit the editor. | `quit` |

## Example: insert, display, delete

```text
editor> insert 1
Text: First line
Line inserted.
editor> insert 2
Text: Second line
Line inserted.
editor> display
1 | First line
2 | Second line
editor> delete 1
Line deleted.
editor> display
1 | Second line
```

## Example: search and replace

```text
editor> search
Search phrase: old
Found on line 1: an old example
editor> replace
Replace in (line/all): all
Text to find: old
Replace with: new
Replacements made: 1
```

## Input limits and errors

- Maximum 1,000 lines.
- Maximum 1,024 characters per line.
- Invalid line numbers are rejected without changing the document.
- Loading a file is done into a temporary document first; if loading fails, the current document is kept.
- A phrase to search for or replace cannot be empty.
