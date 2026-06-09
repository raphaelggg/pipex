*This project has been created as part of the 42 curriculum by ragolden.*

# Pipex

## Description
The **Pipex** project is a fundamental exploration of system calls and inter-process communication (IPC) in C. The goal of this project is to replicate the behavior of the classic shell pipeline command (`< file1 cmd1 | cmd2 > file2`) by handling file descriptors, creating child processes, and redirecting standard inputs/outputs.

Through Pipex, we deep dive into Unix mechanisms, understanding how the operating system manages processes, executes commands concurrently, and pipes data smoothly from one program to another without resource leaks.

---

## Features
- Replicates Unix pipe behaviors (`< infile cmd1 | cmd2 > outfile`).
- Robust environment path parsing to execute standard shell commands (e.g., `ls`, `grep`, `wc`, `awk`).
- Precise error handling matching shell behaviors (command not found, permission denied, missing files).
- Zero memory leaks and clean closure of all unused file descriptors.

---

## Instructions

### Compilation
The project includes a `Makefile` that compiles the source files with the strict `-Wall -Wextra -Werror` flags. 

To compile the project, run the following command in your terminal:
```bash
make