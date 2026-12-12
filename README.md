# Symbolic Differentiator

A symbolic differentiation and Taylor series expansion engine written in C/C++. It parses mathematical expressions into an Abstract Syntax Tree (AST), computes symbolic derivatives, simplifies algebraic expressions, builds Taylor polynomials around a given point, and generates a detailed LaTeX/PDF report with plots.

## Table of Contents

- [Features](#features)
- [Project Structure](#project-structure)
- [Prerequisites](#prerequisites)
- [Install](#install)
- [Usage](#usage)
- [Example](#example)
- [Maintainer](#maintainer)
- [License](#license)

## Features

- **Expression Parsing:** Recursive descent parser converting text input into an AST.
- **Symbolic Differentiation:** Supports arithmetic operations (`+`, `-`, `*`, `/`, `^`) and elementary functions (`sin`, `cos`, `ln`, `exp`, etc.).
- **Tree Simplification:** Constant folding and algebraic identity reductions (x ⋅ 0 = 0, x ⋅ 1 = x, x + 0 = x, x¹ = x, x⁰ = 1).
- **Taylor Series Expansion:** Computes the n-th degree Taylor polynomial around an arbitrary point x₀ passed via CLI arguments.
- **Automated Reporting & Visualization:**
  - Generates a LaTeX report (`dump/tex_dump.tex`) with step-by-step analysis and `pgfplots` graphs for f(x), f'(x), and the Taylor approximation.
  - Exports AST dumps via Graphviz (`dump/tree_dump.html`).

## Project Structure

```text
├── main.cpp              # Entry point and CLI argument parsing
├── Makefile              # Build and run automation
├── common/               # Operation tables (evaluation, differentiation, TeX formatting)
├── data/
│   └── math_expr.txt     # Input mathematical expression
├── diff/                 # Core engine: lexer, parser, differentiator, simplifier, Taylor, report
├── dump/                 # Generated outputs (tex_dump.tex, tex_dump.pdf, tree_dump.html)
├── tree/                 # AST data structures and Graphviz dump utilities
└── utils/                # File, string, hash, and floating-point helpers
```

## Prerequisites

- `g++` (C++17 or newer)
- `make`
- `pdflatex` with `pgfplots` (for compiling the PDF report)
- `graphviz` (`dot`) — optional, for AST visualization

## Install

Clone the repository and build the project:

```bash
git clone <your-repo-url>
cd <your-repo-name>
make
```

## Usage

1. Put your expression into `data/math_expr.txt`:
   ```text
   sin(x)
   ```

2. Run the analyzer (defaults to $x_0 = 0.0$):
   ```bash
   make run
   ```

3. Specify a custom expansion point $x_0$:
   ```bash
   make run X0=1.5
   ```
   Or run the binary directly:
   ```bash
   ./build/main.exe 1.5
   ```

4. Compile the PDF report (if not already triggered by `make run`):
   ```bash
   pdflatex -output-directory=dump dump/tex_dump.tex
   ```

## Example

For $f(x) = \sin(x)$ with `make run X0=1`:

- **First derivative:** $f'(x) = \cos(x)$
- **Taylor series around $x_0 = 1$:**
  $$f(x) = 0.841471 + 0.540302 \cdot (x - 1) + (-0.420735) \cdot (x - 1)^2 + (-0.0900504) \cdot (x - 1)^3 + 0.0350613 \cdot (x - 1)^4 + 0.00450252 \cdot (x - 1)^5 + o((x - 1)^5)$$

## Maintainer

[@your-github-handle](https://github.com)

## License

MIT © 2026 Nevezhin Labs
