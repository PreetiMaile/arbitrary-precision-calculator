# Contributing to Arbitrary Precision Calculator (APC)

Thank you for your interest in contributing to this project.

## Development Workflow

1. Fork the repository and create a feature branch from `main`:
   ```bash
   git checkout -b feat/your-feature-name
   ```
2. Build with strict C11 warnings enabled and confirm zero warnings:
   - Windows (MinGW): `mingw32-make clean && mingw32-make`
   - Linux / macOS: `make clean && make`
3. Test all four operations (`+`, `-`, `x`, `/`) with positive/negative signs, multi-digit carries/borrows, zero operands, and divide-by-zero handling.
4. Do not commit compiled binaries (`*.o`, `*.exe`, `*.out`, `apc`).
5. Follow [Conventional Commits](https://www.conventionalcommits.org/) for commit messages (`feat:`, `fix:`, `docs:`, `refactor:`).
