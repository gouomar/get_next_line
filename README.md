# Get Next Line (get_next_line)

`get_next_line` is a fundamental project at 1337/42 that involves coding a function to read a file line by line.

The goal is to create a function that, when called repeatedly on the same file descriptor, returns one line at a time until the end of the file is reached.

---

## Core Implementation

This project revolves around three key concepts:

1.  **File Descriptors:** We use the `read()` system call to fetch data from an open file descriptor in chunks, defined by the `BUFFER_SIZE`.
2.  **Static Variables:** The main challenge is to "remember" the leftover data that was read but not returned (i.e., data after the first `\n`). A `static` variable is essential for this, as its value persists between function calls.
3.  **Dynamic Memory:** The function heavily relies on `malloc()` and `free()`. We must dynamically allocate memory for the line being returned and carefully manage our static buffer to prevent memory leaks.

---

## Learning Objectives

Completing this project demonstrates a solid understanding of:

* **Static Variables:** Their lifetime and scope versus regular variables.
* **Memory Management:** Mastering `malloc()` and `free()`, and learning to debug leaks.
* **File I/O:** Using the `read()` function and managing file descriptors.
* **Data Structures:** Handling strings as buffers and manipulating them to find newlines, join, and split.
* **Rigor & Edge Cases:** Handling errors, End-of-File (EOF), empty files, and lines with no newlines.
