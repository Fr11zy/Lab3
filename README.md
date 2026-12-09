# Lab 3: System V IPC Message Queues (Variant 5)

## Task Description

This project implements a client-server application using System V IPC Message Queues in C (Linux OS).

### Variant 5 Requirements:
- **Client (`client.c`):**
  1. Creates a message queue.
  2. Sends the full pathname of the current working directory to the queue.
  3. Scans the current directory for files containing the substring `"define"` and sends their filenames to the message queue.

- **Server (`server.c`):**
  1. Retrieves all messages from the message queue.
  2. Sorts the list of files received from the queue by their creation time (`statx`).
  3. Writes the current directory path and the sorted file list to standard output.
  4. Determines and displays the Process ID (PID) of the process that last sent a message to the queue (`msg_lspid`) and the maximum queue size in bytes (`msg_qbytes`).
  5. Removes/deletes the message queue (`IPC_RMID`).

---

## Project Structure

- `client.c`: Client program implementation.
- `server.c`: Server program implementation.
- `common.h`: Shared definitions, constants, and message/file structures.
- `Makefile`: Build and utility automation rules.
- `task.txt`: University assignment task description.

---

## Compilation

To compile both the client and server programs, run:

```bash
make
```

To clean build artifacts:
```bash
make clean
```

---

## Usage

1. Run the client to populate the message queue with the working directory path and matching files:
   ```bash
   ./client
   ```

2. Run the server to read the message queue, sort files by creation time, display queue statistics, and destroy the queue:
   ```bash
   ./server
   ```

---

## Makefile Targets

- `make` or `make all`: Compiles `client` and `server`.
- `make clean`: Removes compiled binaries and object files.
- `make re`: Rebuilds the project from scratch.
- `make ipcs_check`: Checks active System V IPC message queues (`ipcs -q`).
- `make format`: Formats source files using `clang-format`.
