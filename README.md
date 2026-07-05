# ⚛️ Arbitrary Precision Kinetics Engine

A high-performance **chemical kinetics simulation engine** implemented in **C++**, featuring a custom **arbitrary-precision arithmetic library** capable of handling extremely large integers and high-precision fixed-point decimal calculations. The simulator models reaction kinetics using an event-driven approach, ensuring numerical accuracy even for reactions involving extremely small rate constants and very large molecule populations.

---

## 🚀 Features

- 🔢 Custom Big Integer implementation
- 📈 24-decimal-place Fixed-Point arithmetic
- ⚡ Karatsuba Multiplication for faster large-number multiplication
- ➗ Binary Search based Arbitrary Precision Division
- 🧪 Event-driven chemical kinetics simulation
- ⏱️ Priority Queue based reaction scheduling
- 🧬 Multi-reactant and multi-product reactions
- 📊 Automatic simulation clock management
- 🎯 High numerical precision without external libraries

---

# 🏗️ Architecture

```
                   User Input
                       │
                       ▼
          Molecules & Reaction Definitions
                       │
                       ▼
        Arbitrary Precision Arithmetic Engine
      ┌─────────────────────────────────────┐
      │  Big Integer Arithmetic             │
      │  Fixed-Point Decimal Arithmetic     │
      │  Karatsuba Multiplication           │
      │  Binary Search Division             │
      └─────────────────────────────────────┘
                       │
                       ▼
            Propensity Calculation
                       │
                       ▼
        Priority Queue (Next Reaction Event)
                       │
                       ▼
           Execute Fastest Reaction
                       │
                       ▼
       Update Molecule Counts & Global Time
                       │
                       ▼
           Repeat Until Simulation Ends
```

---

# 📂 Project Structure

```
.
├── Arbitrary-Precision Kinetics.cpp
└── README.md
```

---

# ✨ Major Components

## 1. Big Integer Library

A custom arbitrary-precision integer implementation storing numbers as blocks of **10⁸**.

Features:

- Positive and negative numbers
- Efficient storage
- Arbitrary size integers
- Block-based representation

Supports:

- Addition
- Subtraction
- Multiplication
- Division
- Magnitude comparison

---

## 2. Fixed-Point Decimal Arithmetic

Provides decimal precision without floating-point errors.

Features:

- 24 decimal digits of precision
- Exact arithmetic
- Deterministic calculations

Supported operations:

- Addition
- Subtraction
- Multiplication
- Division

---

## 3. Karatsuba Multiplication

Large integer multiplication is accelerated using the **Karatsuba algorithm**.

Advantages:

- Faster than classical multiplication for large operands
- Recursive divide-and-conquer implementation
- Efficient block multiplication

---

## 4. Binary Search Division

Implements arbitrary-precision integer division using binary search to determine each quotient digit.

Features:

- Division by large integers
- Exact quotient computation
- Handles division by zero safely

---

## 5. Event-Driven Kinetics Engine

Each reaction is treated as an independent event.

For every simulation step:

1. Calculate reaction propensities.
2. Compute expected reaction times.
3. Select the earliest reaction using a priority queue.
4. Update molecule counts.
5. Advance the global simulation clock.
6. Repeat.

---

# 🧬 Chemical Reaction Model

Each reaction consists of:

- Reaction ID
- Reaction rate constant
- Reactants
- Products

Example:

```
A + B → C
```

The simulator automatically updates molecule populations after each reaction event.

---

# 📊 Simulation Workflow

```
Input Molecules
        │
        ▼
Input Reaction Definitions
        │
        ▼
Calculate Propensities
        │
        ▼
Compute Time-to-Event
        │
        ▼
Priority Queue Scheduling
        │
        ▼
Execute Earliest Reaction
        │
        ▼
Update Molecule Counts
        │
        ▼
Advance Global Clock
        │
        ▼
Repeat
```

---

# ⚙️ Algorithms Used

| Operation | Algorithm |
|------------|-----------|
| Addition | Block Arithmetic |
| Subtraction | Block Arithmetic |
| Multiplication | Karatsuba Algorithm |
| Small Multiplication | Schoolbook Multiplication |
| Division | Binary Search Division |
| Event Scheduling | Priority Queue |
| Reaction Selection | Min-Heap |

---

# 📈 Time Complexity

| Operation | Complexity |
|------------|------------|
| Addition | O(n) |
| Subtraction | O(n) |
| Comparison | O(n) |
| Schoolbook Multiplication | O(n²) |
| Karatsuba Multiplication | O(n^1.585) |
| Division | O(n log BASE) |
| Priority Queue Insert | O(log r) |
| Priority Queue Remove | O(log r) |

Where:

- **n** = Number of integer blocks
- **r** = Number of reactions

---

# 💻 Example Input

```
Number of molecules:
3

A 1000.0
B 500.0
C 0.0

Number of reactions:
1

Rate:
0.000000085

Reactants:
A
B

Products:
C

Simulation Steps:
20
```

---

# 📄 Example Output

```
Reaction 1 fired

Time elapsed:
0.011764705882352941176470

Global Simulation Clock:
0.235294117647058823529411

Current State

A : 999
B : 499
C : 1
```

---

# 🛠️ Technologies Used

- C++17
- STL
- Priority Queue
- Vectors
- Maps
- Custom Arbitrary Precision Arithmetic
- Karatsuba Multiplication
- Binary Search Algorithms
- Event-Driven Simulation

---

# ▶️ Compilation

Using **g++**

```bash
g++ -std=c++17 "Arbitrary-Precision Kinetics.cpp" -o kinetics
```

Run:

```bash
./kinetics
```

---

# 🎯 Learning Outcomes

This project demonstrates practical implementation of:

- Arbitrary Precision Arithmetic
- Big Integer Design
- Fixed-Point Decimal Arithmetic
- Karatsuba Multiplication
- Binary Search Based Division
- Priority Queue Scheduling
- Event-Driven Simulation
- Chemical Reaction Modeling
- High-Performance Numerical Computing
- Algorithm Design and Optimization

---

# 🔮 Future Improvements

- Support for stochastic Gillespie SSA
- Parallel reaction scheduling
- Matrix-based reaction networks
- GPU acceleration
- File-based reaction input
- CSV export for simulation results
- Graphical visualization of molecule populations
- Support for fractional stoichiometric coefficients

---

# 📜 License

This project is intended for educational, research, and learning purposes.

---

# 👨‍💻 Author

**Nakul Yawalkar**

If you found this project interesting or useful, consider giving it a ⭐ on GitHub!
