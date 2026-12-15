# Activity 7 — Simple Line Editor in C

A terminal-based line editor for the 3rd Semester Portfolio Building Studio Course.

## Core features
- Insert a line at a selected line number.
- Delete a selected line.
- Display all lines with line numbers.
- Save and load the document using document.txt.

## Bonus features
- Search for a word or phrase and report matching line numbers.
- Find and replace the first match on a selected line.
- Display line, word and character counts.

## Data structure
The program uses a two-dimensional character array: char document[500][256]. Each row stores one line. It is easy to access lines by number. Insert and delete shift array rows, which is suitable for a small document.

## Compile and run
Compile: gcc line_editor.c -o line_editor

Windows: .\line_editor.exe
Linux/macOS: ./line_editor

The program attempts to load document.txt at startup. Choose menu option 4 to save changes.

## Team members
Add the actual names of participating team members before submission.

## Submission reminder
The assignment requires a handwritten paper design created before coding. Use DESIGN.md as a guide, then submit your team's own photo or scan. Add actual team names and evidence of collaboration where applicable.
