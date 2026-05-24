# C String Interning

A small C project that implements a simple string pool using a hash table and linked lists.

## Overview

This project demonstrates string interning in C.  
When the same string is entered multiple times, the program stores it only once and returns the same memory address.

## Features

- Custom string hash function
- Fixed-size hash table
- Collision handling with linked lists
- String interning
- Duplicate string detection
- Dynamic memory allocation with `malloc`
- Memory cleanup with `free`

## Concepts Practiced

- C pointers
- Strings and character arrays
- Hash tables
- Linked lists
- Dynamic memory allocation
- Pointer identity
- `strcmp`
- `strcpy`

## How to Run

Compile with GCC:

```bash
gcc main.c -o main
