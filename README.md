# Pebble

**An experimental programming language.**

Pebble is a statically typed programming language under active development. It explores an alternative approach to programming language syntax, particularly around scope management, access control, object-oriented programming, and compiler architecture.

The project is being developed from the ground up, with its compiler initially written in C++.

> **Development status:** Early development — pre-release. Syntax and language specifications are subject to change.

---


![Alt text](Pebble-Poster.png)


## Language Overview

Pebble introduces a scope-oriented syntax in which braces establish explicit scopes, while keywords determine their interpretation.

### 1. Classes and Structures

Pebble distinguishes between classes and structures.

**Structures (`struct`)**

Structures are intended for data-oriented programming.

They support:
- Public data members.
- Constructors.
- Destructors.

Ordinary member functions are not permitted inside structures.

Example:

```cpp
struct Vector {
    int x;
    int y;

    Vector(int a, int b) {
        x = a;
        y = b;
    }
}
```

**Classes (`class`)**

Classes support data members, constructors, destructors, and ordinary member functions.

Access is organised through explicit scope blocks:

```cpp
class Main {
    public {
        int main() {
            return 0;
        }
    }
}
```

The language provides three class access specifiers:

- `public`
- `private`
- `protected`

These determine the accessibility of class members.

### 2. Inheritance

Pebble explores an inheritance declaration syntax using the scope-resolution operator.

```cpp
class Inherit::Main {
    public {
        #Override

        int main() {
            return 1;
        }
    }
}
```

`#Override` is a directive intended to identify overridden declarations.

### 3. Object Construction

Pebble uses an explicit, Python-style constructor expression alongside variable declarations.

```cpp
Main object = Main();
```

Object construction and type resolution will be handled by the compiler's later stages.

### 4. Directives

Pebble uses the `#` prefix for compiler directives.

Currently planned directives include:

```cpp
#import <package_main>

#import_multi {
    <package_one>,
    <package_two>
}
```

Directives are intended to provide compiler-level instructions such as importing external packages.

---

## Compiler Architecture

The initial compiler is being developed in C++.

The planned compilation pipeline is:

```text
Pebble Source (.peb)
        |
        v
      Lexer
        |
        v
      Parser
        |
        v
 Semantic Analysis
        |
        v
   Code Generation
        |
        v
 Generated C++ Source
        |
        v
      GCC/G++
        |
        v
   Machine Code
```

The first compiler implementation will use GCC/G++ as its backend.

A longer-term objective is to use the initial compiler to bootstrap a subsequent Pebble compiler, eventually exploring a more independent compilation pipeline involving NASM.

---

## Current Development

The project is currently focused on the compiler's lexical analysis stage.

Implemented or developed components include:

- Token classification using C++ enums and `std::variant`.
- Token position tracking.
- Source character navigation.
- Lookahead functionality.
- Whitespace handling.
- Identifier scanning.
- Numeric literal scanning.
- Initial string scanning implementation (in progress).

Planned components include:

- Complete string and character literal handling.
- Operator and delimiter scanning.
- Comment recognition.
- Directive recognition.
- Complete tokenisation.
- Parser and abstract syntax tree.
- Semantic analysis.
- C++ code generation.
- GCC/G++ integration.

---

## Project Goals

Pebble is an experimental project intended to explore:

1. Programming language design and syntax.
2. Compiler construction from the ground up.
3. Lexical and syntactic analysis.
4. Semantic analysis and type systems.
5. Code generation and compiler backends.
6. Compiler bootstrapping.

The long-term goal is to develop Pebble into a self-hosting programming language with an increasingly independent compilation toolchain.

---

## Disclaimer

Pebble is currently experimental software.

The syntax, language specification, compiler architecture, and implementation are subject to change. The examples in this README describe the intended language design and should not be assumed to be executable with the current compiler.

There is currently no stable release or production-ready compiler.

---

**Pebble — Built from the ground up.**
