# 16-Bit Microprocessor Emulator

## Project Overview

The **16-Bit Microprocessor Emulator** is a C++ based simulation project that emulates the basic functionality of a simple 16-bit microprocessor.

The project demonstrates how a processor executes assembly language instructions by simulating registers, memory, instruction parsing, arithmetic operations, and program execution.

It follows an object-oriented programming approach by dividing the processor functionality into multiple modules such as Registers, Memory, Parser, ALU, and CPU.

## Objectives

- To understand the basic architecture and working principles of a microprocessor.
- To simulate register operations and memory access.
- To implement an instruction parser for assembly language instructions.
- To perform arithmetic operations using an Arithmetic Logic Unit (ALU).
- To understand the role of the Program Counter in instruction execution.
- To implement a modular processor architecture using C++ classes.

## System Architecture

| Component | Description |
|---|---|
| Processor Architecture | 16-bit Microprocessor |
| General Purpose Registers | AX, BX, CX, DX |
| Memory | 64 KB |
| Addressing | Byte Addressable |
| Programming Language | C++ |
| Build Tool | GNU Make |
| Input File | instructions.txt |

## Project Modules

The project is divided into the following modules:

### 1. Registers (Registers.cpp)
Manages the four general-purpose registers of the processor:

- AX
- BX
- CX
- DX

It provides the functionality required to store and retrieve register values.

### 2. Memory (Memory.cpp)
Simulates the main memory of the microprocessor with a capacity of 64 KB.

It manages memory read and write operations using memory addresses.

### 3. Parser (Parser.cpp)
Responsible for parsing assembly language instructions.

It identifies the instruction name, operands, registers, immediate values, and memory addresses so that instructions can be processed by the emulator.

### 4. ALU (ALU.cpp)
The Arithmetic Logic Unit performs arithmetic operations supported by the emulator.

Supported operations include:

- Addition (ADD)
- Subtraction (SUB)
- Multiplication (MUL)
- Division (DIV)

The arithmetic results are stored in the AX register, which acts as the accumulator.

### 5. CPU (CPU.cpp)
Represents the central processing unit of the emulator.

It coordinates instruction execution, register operations, memory access, and arithmetic operations.

The Program Counter (PC) is used to manage the flow of instruction execution.

### 6. Main Module (main.cpp)
Acts as the entry point of the application.

It initiates the emulator, reads the assembly instructions from the input file, and starts the execution process.

## Supported Assembly Instructions

| Instruction | Description | Example |
|---|---|---|
| MOV | Transfers data between registers, memory, and immediate values | MOV AX,500 |
| ADD | Performs addition | ADD AX,BX |
| SUB | Performs subtraction | SUB AX,BX |
| MUL | Performs multiplication | MUL AX,BX |
| DIV | Performs division | DIV AX,BX |
| HLT | Stops processor execution | HLT |

### Addressing Modes

The emulator supports the following operand types:

1. **Register Addressing:** AX, BX, CX, DX
2. **Immediate Addressing:** Direct numeric values such as 500
3. **Memory Addressing:** Memory locations specified using square brackets, such as [4]

## Input Format

The emulator reads assembly language instructions from a file named `instructions.txt`.

Example:

```asm
MOV [3],12
MOV [5],18
MOV [7],4
MOV [9],5

MOV CX,0
MOV DX,0

MOV AX,[3]
MOV BX,[5]
ADD AX,BX
MOV [11],AX

MOV AX,[7]
MOV BX,[9]
MUL AX,BX

MOV BX,[11]
ADD AX,BX
MOV [13],AX

HLT
```

## Execution Flow

1. The emulator reads the assembly instructions from `instructions.txt`.
2. All instructions are stored for execution.
3. The Program Counter identifies the current instruction.
4. The Parser identifies and interprets the instruction and its operands.
5. The CPU coordinates the execution of the instruction.
6. Register and memory operations are performed as required.
7. Arithmetic instructions are processed by the ALU.
8. The Program Counter moves to the next instruction.
9. When the HLT instruction is encountered, execution stops.
10. The final register values and first 16 memory locations are displayed.

## Sample Output

```text
Received Interrupt

Snapshot of the processor

AX: 50
BX: 30
CX: 0
DX: 0

First 16 Memory Contents

00 -> Uninitialized
01 -> Uninitialized
02 -> Uninitialized
03 -> 12
04 -> Uninitialized
05 -> 18
06 -> Uninitialized
07 -> 4
08 -> Uninitialized
09 -> 5
10 -> Uninitialized
11 -> 30
12 -> Uninitialized
13 -> 50
14 -> Uninitialized
15 -> Uninitialized
```

*Note: Uninitialized memory values may vary depending on the implementation.*

## Compilation and Execution

### Prerequisites

- C++ Compiler (G++)
- GNU Make
- Linux / Windows with a compatible C++ development environment

### Step 1: Clone the Repository

```bash
git clone <your-repository-url>
```

### Step 2: Navigate to the Project Directory

```bash
cd <project-folder>
```

### Step 3: Compile the Project

```bash
make
```

### Step 4: Execute the Emulator

```bash
./emulator
```

Make sure that `instructions.txt` is available in the working directory.

## Technologies Used

- C++
- Object-Oriented Programming (OOP)
- Assembly Language Concepts
- Microprocessor Architecture
- GNU Make

## Concepts Learned

Through this project, we gained practical understanding of:

- Microprocessor architecture and instruction execution.
- General-purpose registers and memory organization.
- Program Counter and instruction sequencing.
- Instruction decoding and parsing.
- Arithmetic Logic Unit operations.
- Memory addressing modes.
- Modular programming and object-oriented design.
- Compilation and linking using Makefiles.

## Conclusion

This project provides a practical understanding of how a simple 16-bit microprocessor works internally.

By implementing individual processor components such as registers, memory, parser, ALU, and CPU, we gained hands-on experience with instruction processing, arithmetic operations, memory management, and processor execution flow using C++.

It demonstrates the fundamental concepts of computer architecture through a modular software-based microprocessor emulator.

---

