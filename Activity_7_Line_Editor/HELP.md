# Simple Line Editor — Help

## Compile
gcc line_editor.c -o line_editor

## Run
Windows: line_editor.exe
Linux/macOS: ./line_editor

The editor attempts to load document.txt at startup.

## Commands
1. Insert a line at a chosen line number. Existing lines move down.
2. Delete a line by number. Lines below move up.
3. Display all current lines with line numbers.
4. Save the current document to document.txt.
5. Load document.txt into memory, replacing the current contents.
6. Search for a word or phrase and show matching line numbers.
7. Replace the first occurrence of text on a selected line.
8. Display line, word and character counts.
0. Exit the program.

## Example
Choose 1, enter line number 1, and type Hello world.
Choose 1 again, enter line number 2, and type This is my editor.
Choose 3 to display the document.
Choose 4 to save it.

## Notes
- Insert positions: 1 through current line count + 1.
- Delete positions: 1 through current line count.
- Maximum: 500 lines and 255 characters per line.
- Search is case-sensitive.
- Find and replace changes only the first match on the selected line.
- Save before exiting to keep your changes.
