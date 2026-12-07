# Inverted Search Engine

A menu-driven Inverted Search application developed in C using **Hash Tables and Linked Lists** to create an index of words from multiple text files and efficiently search for their occurrences.

## Project Information

| Detail | Description |
|---|---|
| Project | Inverted Search |
| Language | C |
| Data Structures | Hash Table, Singly Linked Lists |
| Hash Table Size | 27 |
| Interface | Menu-driven Command Line |

## Features

- Validate input text files.
- Create an inverted index from multiple files.
- Store words and their file occurrence counts.
- Search for words in the database.
- Display the complete database.
- Save the database to a file.
- Update the database using a previously saved database.
- Manage dynamically allocated linked-list nodes.

## Data Structure Design

The project uses a hash table containing 27 buckets:

- Indices 0–25 represent alphabetic characters.
- Index 26 handles non-alphabetic starting characters.

Each hash table entry points to a main linked list containing unique words.

Each main node maintains a secondary linked list containing filenames and the number of occurrences of the word in each file.

## Project Structure

| File | Description |
|---|---|
| `main.c` | Main function and hash table initialization |
| `inverted.h` | Structures, macros and function declarations |
| `validation.c` | Input file validation |
| `create_DB.c` | Database creation and word insertion |
| `display_DB.c` | Database display |
| `search.c` | Word searching |
| `save_DB.c` | Database saving |
| `update_DB.c` | Database updating |
| `free_db.c` | Memory deallocation |
| `Makefile` | Compilation and cleanup |

## Compilation

### Build the project

```bash
make
```

### Run the application

```bash
./inverted file1.txt file2.txt
```

Replace the filenames with your input text files.

### Clean generated files

```bash
make clean
```

## Menu Operations

1. Create Database
2. Display Database
3. Search Word
4. Save Database
5. Update Database
6. Exit

## Concepts Used

- C Programming
- Hashing
- Hash Tables
- Singly Linked Lists
- Structures and Pointers
- Dynamic Memory Allocation
- File Handling
- String Processing
- Modular Programming

## Learning Outcomes

Through this project, I gained practical experience in implementing hash tables, managing linked lists, designing an inverted index, handling files and performing efficient word searches using C.

---

**Developed by:** Harshitha Bharadwaj V  
**Branch:** Electronics and Communication Engineering
