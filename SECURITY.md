# Security Policy

## Supported Versions

The latest commit on the `main` branch is actively maintained.

## Scope & Safety Notes

This is an offline C11 CLI big-integer arithmetic calculator taking operands and an operator from command-line arguments.

- **Input & Memory Safety**: `cla_validation()` rejects bare sign-only strings (`+`/`-`) and non-digit characters, `remove_pre_zeros()` guards against `NULL` pointers, division-by-zero returns cleanly without crashing, and dynamically allocated doubly linked lists are freed before process exit.

## Reporting a Vulnerability

If you discover a memory safety issue or arithmetic bug, please open a private GitHub Security Advisory rather than disclosing exploit details publicly.
