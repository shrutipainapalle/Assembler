# Opcode Mnemonic Checker

## Description

This program takes two files:

- Opcode PDF file
- Assembly program file

It reads the opcode table from the PDF and checks whether the mnemonics in the assembly program are present in the opcode table.

The checking starts after `main:`.

## Requirements

- C++ compiler
- `pdftotext`

Install `pdftotext`:

```bash
sudo apt install poppler-utils
```

## Compile

```bash
g++ analyzer.cpp -o analyzer
```

## Run

```bash
./analyzer system_2.pdf program.asm
```

## Output

```text
Mnemonic: MOV
Exists in opcode table: YES
Mnemonic: ADD
Exists in opcode table: YES
Mnemonic: OR
```
