# Simple OS Design

A simplified Operating System simulator implemented in **C**, designed to explore fundamental operating system concepts, including process scheduling, CPU execution, memory management, paging, virtual memory, and address translation.

The project models how an operating system coordinates multiple processes and manages memory resources through modular implementations of core OS components.

## Features

### 1. Process Management & CPU Scheduling
- Process loading from configuration files.
- Process Control Block (PCB) to maintain process execution state.
- Multiple CPU simulation using POSIX threads.
- Time-slice-based process execution.
- Ready queue and running queue management.
- Multi-Level Queue (MLQ) scheduling with priority-based process selection.

### 2. Memory Management
- Dynamic memory allocation and deallocation.
- Memory region management.
- Physical memory simulation.
- Paging-based memory management.
- Virtual memory allocation and management.

### 3. Virtual Memory & Paging
- Virtual-to-physical address translation.
- Page table management.
- Page fault handling.
- Page replacement and swapping between RAM and swap memory.
- Memory access operations (READ and WRITE).

### 4. Translation Lookaside Buffer (TLB)
- TLB-based address translation.
- Cached page translation to reduce address lookup overhead.
- Integration with memory allocation and access operations.

## Architecture

The project is organized into modular components:

| Component | Description |
|---|---|
| CPU | Simulates instruction execution and process operations. |
| Scheduler | Manages process queues and CPU scheduling. |
| Loader | Loads processes and initializes their execution context. |
| Memory Management | Handles memory allocation and deallocation. |
| Paging | Implements paging-based memory management. |
| Virtual Memory | Manages virtual memory regions and page translation. |
| TLB | Provides cached address translation. |
| Timer | Coordinates CPU time slots and execution timing. |
| Queue | Provides queue data structures for process management. |

## Technologies

- **C** – Core implementation language.
- **GCC** – Compilation.
- **POSIX Threads (pthreads)** – Concurrent CPU and process simulation.
- **Make** – Build automation.
- **Linux/Unix environment** – Development and execution environment.

## Project Structure

```text
Simple-OS-Design/
├── include/       # Header files and data structures
├── src/           # OS component implementations
├── input/         # Process instructions and configuration files
├── obj/           # Compiled object files
├── output/        # Program output
├── Makefile       # Build configuration
└── README.md
```

## Getting Started

### Prerequisites

- GCC compiler
- GNU Make
- POSIX Threads library
- Linux or a compatible Unix-like environment

### Build

Clone the repository:

```bash
git clone https://github.com/minhhieutaro/Simple-OS-Design.git
cd Simple-OS-Design
```

Compile the project:

```bash
make
```

This builds the main OS simulator executable named `os`.

### Run

Run the simulator with a configuration file:

```bash
./os <config_file>
```

The configuration file is expected to be located inside the `input/` directory.

### Clean Build Files

```bash
make clean
```

## Learning Objectives

This project provides practical experience with fundamental operating system concepts:

- Understanding process lifecycle and CPU scheduling.
- Implementing concurrent execution using POSIX threads.
- Managing process queues and synchronization.
- Understanding physical and virtual memory organization.
- Exploring paging, page faults, and swapping.
- Implementing address translation and TLB caching.

## Project Type

Educational project – Operating Systems
