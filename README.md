# CMSC-202-Project-3
I’m reviewing the project classes and existing README to produce an accurate overview, then I’ll add it to the repository.# CMSC-202-Project-3

A command-line text editor written in C++ for a CMSC 202 project at UMBC. It uses linked lists to represent a document and provides basic editing and file operations through an interactive menu.

## Features

- Insert and delete lines
- Edit existing lines
- Display the complete document
- Search for text or substrings
- Load lines from a text file
- Save the document to a text file
- Manage documents through a linked-list structure

## Structure

- `Line` — represents one line and points to the next line
- `Document` — stores lines as a linked list and handles document operations
- `TextEditor` — provides the interactive menu and coordinates editing actions
- `proj3.cpp` — application entry point
- `makefile` — builds and runs the project
- `proj3_data*.txt` and `proj3_sample*.txt` — sample input and output data

## Requirements

- A C++ compiler with `g++`
- `make`

## Build

```bash
make
```

## Run

```bash
./proj3
```

## Language

- C++: 27,161 bytes
- Makefile: 545 bytes
