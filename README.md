# Smart-budget-guardian

A collaborative C personal budget and expense-tracking project built for KPRIET Semester 1 coursework.

## Base Files (Already on `main`)
- `budget.h` — Shared structs (`struct Expense`, `struct Budget`), `union PayDetail`, constants, `extern` declarations, and function prototypes.
- `main.c` — Core entry point defining the shared globals and initializing budget/categories.

## Module Files
- `input_helpers.c` — Input validation, mode names, category printing, union memory demo.
- `expenses.c` — Add expense, total calculation, category search, sorting.
- `reports.c` — Savings goal check, leakage check, category report, shift simulation.
- `storage.c` — Save and load data.

## How to Collaborate
1. Accept the GitHub collaborator invite for `sowbisiva/Smart-budget-guardian`.
2. Upload **only** your assigned `.c` file via **Add file -> Upload files** (or **Create new file**).
3. Do not edit `budget.h` or `main.c` without checking the group chat first.
4. Before final submission, download the ZIP and compile all `.c` files together in Dev-C++.
  
