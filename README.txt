SIMPLE TEXT EDITOR

FILES
- main.cpp: menu, user input, file open/save, and integration of all modules.
- Document.h / Document.cpp: document represented as a singly linked list of lines.
- undo.h / undo.cpp: manually implemented linked stack for undo actions.
- searchreplace.h / searchreplace.cpp: search/replace logic and a manually managed dynamic array of match locations.

DATA STRUCTURES
1. Singly linked list: stores document lines. It supports line insertion/deletion without shifting an array, although locating a line takes O(n).
2. Linked stack: stores undo actions in LIFO order. Push and pop are O(1).
3. Dynamic array: stores search match locations. searching/displaying all stored results is O(k).

BUILD (MinGW g++)
Open a terminal in this folder and run:
  g++ -std=c++11 -Wall -Wextra -pedantic main.cpp Document.cpp undo.cpp searchreplace.cpp -o text_editor
Then run:
  ./text_editor
On Windows PowerShell, run:
  .\text_editor.exe

IMPORTANT
- Character positions and line numbers are 1-based.
- Character count excludes newline separators.
- Undo supports inserted/deleted text, replacements (including Replace All as one batch), inserted/deleted lines, and deletion of a line range.

