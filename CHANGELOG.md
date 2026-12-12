# Changelog

All notable changes to this project will be documented in this file.

## [1.0.0] - 2026-12-12

### Added
- Command-line Arbitrary Precision Calculator (APC) in C11 supporting `+`, `-`, `x`/`X`/`*`, and `/` on arbitrarily large signed integers via doubly linked lists.
- Full sign handling, leading-zero normalization (`remove_pre_zeros`), and divide-by-zero detection.
- Cross-platform `Makefile` (`-Wall -Wextra -std=c11`) and illustrated `README.md` with Mermaid charts and diagrams.

### Fixed
- Fixed C11 compilation error (`int res;` directly after `case '+':` label) and uninitialized `res` read when `sign1 == sign2` in `main.c`.
- Fixed signed zero (`-0`) formatting across addition, subtraction, multiplication, and division via `is_zero_result()`.
- Fixed `cla_validation()` accepting bare `"+"` / `"-"` operands without digits, consolidated validation into `is_valid_operand()`, and fixed signed/unsigned warnings.
- Added NULL guard in `remove_pre_zeros()`, missing `return SUCCESS;` in `delete_list()`, leading-zero trim for zero products in `multiplication()`, and heap cleanup for `check_head`, `head_op1`, `head1`, `head2`, and `headR`.
- Fixed `-Wcomment` trailing backslash in `sub.c` and removed stale `a.out` binary.
