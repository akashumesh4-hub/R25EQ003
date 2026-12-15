# Design Notes — Simple Line Editor

## Data structure
Two-dimensional character array: char document[500][256].
- Maximum 500 lines.
- Maximum 255 characters per line plus the string terminator.
- lineCount stores the current number of lines.
- Document line 1 is stored at array index 0.

## Why this structure?
It is simple and gives direct access by line number. Insert and delete operations shift rows. This is suitable for a small document.

## Commands
Insert, delete, display, save, load, search, find-and-replace, statistics, exit.

## Insert pseudocode
1. Check that space is available.
2. Validate position from 1 to lineCount + 1.
3. Read the new text.
4. Shift rows down from the end toward the insertion position.
5. Store the new line at position - 1.
6. Increase lineCount.

## Delete pseudocode
1. Check that the document is not empty.
2. Validate position from 1 to lineCount.
3. Shift following rows one position up.
4. Decrease lineCount.

## Display pseudocode
If lineCount is zero, show an empty message. Otherwise print each line with its line number.

## Paper design required by the assignment
Before coding, the team should hand-draw:
- The array layout with sample lines.
- Insert operation showing rows shifting down.
- Delete operation showing rows shifting up.
- A simple menu/program flow diagram.

This guide is not a substitute for the actual handwritten design required for submission.
