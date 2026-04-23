# Mini Project 1: Systems Programming in C

This project consists of three independent modules: a custom shell, a client-server networking system, and XV6 kernel modifications. Each module demonstrates core systems programming concepts including process management, I/O handling, inter-process communication, networking, and CPU scheduling.

---

## Quick Commands / Build & Run Summary

| Module                     | Build                                        | Run                                                                                                                                                                                                              | Clean        |
| -------------------------- | -------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------ |
| Shell                      | `make`                                       | `make run` or `./shell.out`                                                                                                                                                                                      | `make clean` |
| Networking (client+server) | `make`                                       | Server: `./server <port> [--chat] [loss_rate]`<br>Client: `./client <server_ip> <server_port> <input_file> <output_file_name> [loss_rate]`<br>Chat mode: `./client <server_ip> <server_port> --chat [loss_rate]` | `make clean` |
| XV6                        | `make clean; make qemu SCHEDULER=<FCFS/CFS>` | N/A (qemu launches kernel)                                                                                                                                                                                       | `make clean` |

---

## Project Structure

```
mini-project1/
├── shell/
│   ├── src/           # Shell source code
│   ├── include/       # Header files
│   └── Makefile       # Build script
├── networking/
│   ├── client.c       # Client implementation
│   ├── server.c       # Server implementation
│   ├── sham.h         # Shared header
│   └── Makefile       # Build script
├── xv6/
│   ├── xv6_modifications.patch
│   ├── readcount.c    # User program for getreadcount syscall
│   └── report.md      # Optional report
├── llm_completions/   # Optional logs/screenshots of prompts
└── README.md
```

---

## Part 1: Custom Shell

### Overview

A UNIX-like shell implemented in C with support for:

* Command parsing (`;`)
* Foreground & background execution (`&`)
* Input/output redirection (`>`, `<`)
* Pipes (`|`)
* Built-in commands (`cd`, `exit`, etc.)
* Error handling for invalid commands
* Custom Commands - hop,reveal,log,activities,ping,fg,bg

### Build

```bash
make        # Builds shell.out
```

### Run

```bash
make run    # Compiles and runs
```

or directly:

```bash
./shell.out
```

### Clean

```bash
make clean  # Removes binaries and object files
```

### Usage Example

```bash
$ ./shell.out
mysh> ls -l
mysh> cat input.txt | grep "error" > errors.log
mysh> sleep 5 &
mysh> cd src
```

---
