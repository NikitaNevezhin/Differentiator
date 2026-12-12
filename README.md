# Differentiator

Elementary functions differentiation and Taylor series analysis engine written in C. This differentiator parses mathematical expressions from .txt file into an Abstract Syntax Tree (AST), calculates derivatives, simplifies algebraic expressions, builds Taylor polynomials around a given point and generates a detailed PDF report with plots.

## Content

- [Features](#features)
- [Project Structure](#project-structure)
- [Requirements](#requirements)
- [Install](#install)
- [Usage](#usage)
- [Example](#example)
- [Maintainer](#maintainer)
- [License](#license)

## Features

- **Expression Parsing:** Recursive descent parser converts text from file into an AST.
- **Differentiation:** Supports arithmetic operations (`+`, `-`, `*`, `/`, `^`) and elementary functions (`sin`, `cos`, `ln`, `exp`, etc.).
- **Tree Simplifyier:** Constant folding and neutral elements elimanations (x ⋅ 0 = 0, x ⋅ 1 = x, x + 0 = x, x¹ = x, x⁰ = 1).
- **Taylor Series:** Computes the n-th degree Taylor polynomial around point x₀, which is given by user.
- **Reporting & Visualization:**
  - Generates a LaTeX report (`dump/tex_dump.tex`) with step-by-step analysis and `pgfplots` graphs for f(x), f'(x), and the Taylor approximation.
  - AST dumps via Graphviz (useful for debug) (`dump/tree_dump.html`).

## Project Structure

```text
├── main.cpp              # Entry point and CLI argument parsing
├── Makefile              # Build and run automation
├── common/               # Operation tables (calculation, differentiation, PDF creating)
├── data/
│   └── math_expr.txt     # Input mathematical expression
├── diff/                 # Core engine: lexer, parser, calculator, differentiator, simplifier, Taylor, report
├── dump/                 # Outputs (including debug logs) (tex_dump.tex, tex_dump.pdf, tree_dump.html)
├── tree/                 # AST structure and Graphviz tree dump utilities
└── utils/                # File, string, hash, and floating-point helpers
```

## Requirements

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

3. Specify a value for point $x_0$:
   ```bash
   make run X0=1.5
   ```
   Or run the binary directly:
   ```bash
   ./build/main.exe 1.5
   ```

## Example & Report Preview

For f(x) = cos(exp(x²)) · (x² + 2x + 3) evaluated around x₀ = 1 (`make run X0=1`):

- **Simplified Derivative:**
  f'(x) = (-sin(exp(x²)) · 2x · exp(x²)) · (x² + 2x + 3) + cos(exp(x²)) · (2x + 2)
- **Taylor Series Expansion:**
  f(x) = (-5.4704) + (-17.0464)(x - 1) + 50.8984(x - 1)² + 324.463(x - 1)³ + 728.989(x - 1)⁴ + 525.867(x - 1)⁵ + o((x - 1)⁵)

### Generated PDF Pages

| Symbolic Analysis & Taylor Series | Function & Derivative Plots | Taylor Approximation Plot |
| :---: | :---: | :---: |
| <img src="readme_png/readme_png-1.png" width="280" alt="Symbolic Analysis"> | <img src="readme_png/readme_png-2.png" width="280" alt="Function and Derivative Graphs"> | <img src="readme_png/readme_png-3.png" width="280" alt="Taylor Series Graph"> |

## Maintainer

[@your-github-handle](https://github.com)

## License

DREC MIPT © 2026 Nevezhin Labs
