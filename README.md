# 🧮 Command-Line Calculator in C++

![Language](https://img.shields.io/badge/Language-C%2B%2B17-blue.svg)
![Paradigm](https://img.shields.io/badge/Paradigm-OOP-green.svg)
![Status](https://img.shields.io/badge/Milestone-Intermediate%20Completed-brightgreen.svg)

A command-line arithmetic expression calculator developed in C++ as part of the **Object-Oriented Programming** course at the Department of Informatics and Telecommunications, University of Ioannina.

---

## 🏗️ Architecture & OOP Design

The project follows the Recursive Descent Parsing design pattern (based on Bjarne Stroustrup's *Programming: Principles and Practice Using C++*) and applies core OOP principles—specifically **encapsulation** and **composition**—across three classes:

| Class | Responsibility |
| :--- | :--- |
| **`Token`** | Represents lexical units (numbers with `double` values or operator/punctuation characters). |
| **`Token_stream`** | Acts as a lexer, reading characters from `std::cin` and managing a single-token lookahead `buffer` (`get()`, `putback()`, `ignore()`). |
| **`Calculator`** | Encapsulates a `Token_stream` instance and enforces operator precedence (`expression()` → `term()` → `primary()`). |

---

## ✨ Features (Intermediate Milestone)

- [x] Standard arithmetic operators: `+`, `-`, `*`, `/`, and integer modulo `%`
- [x] Floating-point (`double`) precision and unary `+` / `-` signs
- [x] Parentheses `( )` and strict mathematical operator precedence
- [x] Exception-based error handling with stream recovery (division by zero, non-integer modulo, syntax errors)
- [ ] Constants (`pi`, `e`), functions (`sqrt()`), and variables (`let`) *(Planned for Final Milestone)*

---

## 🚀 Getting Started

### 1. Clone the repository
```bash
git clone [https://github.com/thanoskosto/Calculator.git](https://github.com/thanoskosto/Calculator.git)
cd Calculator
```

### 2. Compile
Make sure you have a C++ compiler (`g++`) installed, then run:
```bash
g++ -Wall -std=c++17 index.cpp -o calc
```
*(Note: Replace `index.cpp` with `main.cpp` if applicable).*

### 3. Run
* **Windows:**
  ```bash
  calc.exe
  ```
* **Linux / macOS:**
  ```bash
  ./calc
  ```

---

## 💻 Usage & Examples

* Every expression **must end with a semicolon (`;`)** to be evaluated.
* Type **`q`** to exit the application.

```text
> 2 + 3 * 4;
= 14
> (2 + 3) * 4;
= 20
> 7 / 2;
= 3.5
> 17 % 5;
= 2
> -(2 + 3) * 4.5;
= -22.5
> 10 / (5 - 5);
Sfalma: diairesh me to mhden
> q
```