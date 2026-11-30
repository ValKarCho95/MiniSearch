# MiniSearch 

Searches for a word or phrase in all the text files in the given folder

## Features 
-Automatically recognises a .txt file in the folder
-Case insensitive 
-Supports whole word and exact-phrase searches within a lin
-displays the file name where it is found and in which line it is found 
-gives a summary of how many times the target has appeared in each file it has appeared 
-supports repeated search in the same folder without restarting 

## Requirements

- A C++17-compatible compiler
- Tested using Visual Studio 2022 on Windows

## Build

1. Open the project in Visual Studio 2022
2. Set C/C++ → Language → C++ Language Standard to C++17 or newer
3. Build the project and run it

## Usage

1. Enter the folder's full path without surrounding quotes
2. Enter a word or phrase to search for
3. Review matching lines and the per-file summary
4. Enter another query, or type `:quit` to exit

## How it works

MiniSearch scans each text file line by line for every query
It compares characters and checks the boundaries around a match

Matching filenames and occurrence counts are stored in a linked
list for the summary. Dynamically allocated nodes are deleted
after each query.

## Limitations

- Searches only files with the lowercase `.txt` extension
- Does not search subfolders
- Case-insensitive matching handles ASCII English letters
- Recognised separators are spaces and these punctuation marks:
  . , ! ?
- Phrases must match spacing and punctuation and stay within one line
- Results are not ranked
- Every query scans the files again; no search index is maintained

## Manual validation

Passed checks for:

- Case-insensitive phrase matching
- Rejecting partial-word matches
- Multiple occurrences on one line
- Correct per-file counts
- Repeated queries without stale summary results
- Empty queries and empty files
- Folders without text files
- Invalid folder paths
- Normal exit using `:quit`