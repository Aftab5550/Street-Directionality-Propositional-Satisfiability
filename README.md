# Street Directionality Problem

**Author:** Aftab Ahmed Choudhry  
**Course:** Combinatorial Problem Solving (CPS), MIRI, UPC (2025/26)

## Overview
This repository contains the complete modeling and implementation of the Street Directionality Problem using three distinct Combinatorial Problem Solving technologies:

1. **Constraint Programming (CP):** Implemented using the Gecode C++ toolkit.
2. **Integer Linear Programming (ILP):** Implemented using the IBM ILOG CPLEX C++ API.
3. **Propositional Satisfiability (SAT):** Implemented via a custom C++ DIMACS constraint generator and solved using the `kissat` CDCL engine.

The objective across all three models is to maximize the number of two-way streets converted into one-way streets while strictly ensuring that the new shortest path travel times do not exceed a predefined percentage threshold over the original baseline.

## Project Structure
Each technology delivery contains the following standard structure:
* `src/`: Contains the completely self-contained C++ source code file (`program.cc`) and the compilation `Makefile`.
* `out/`: Contains the optimal solution output files (`filename.out`) corresponding to the provided instances.

## Compilation and Execution (Linux Platform)
The programs are specifically designed to be compiled and executed on a standard Linux environment using the provided Makefiles.

### Dependencies
* **CP:** Requires the Gecode library to be installed and linked in the system environment.
* **ILP:** Requires the IBM ILOG CPLEX Optimization Studio to be installed and linked.
* **SAT:** Requires the `kissat` solver to be compiled and installed globally (accessible via the `kissat` bash command).

### Compilation
Navigate to the `src` directory of the desired technology and run the standard make command.

```bash
cd src/
make
```

### Execution
The programs strictly read the problem instance from standard input (`stdin`) and write the optimal solution to standard output (`stdout`). Any debugging information or internal solver logs are routed entirely to `stderr` to ensure perfect compatibility with automated evaluation checkers.

To run a single instance and generate the output, use the following syntax:

```bash
./program < filename.inp > filename.out
```

*Note: The computational time limit of 60 seconds per instance is not handled internally by the C++ code. As per the project guidelines, it must be enforced externally using the Linux `timeout` command during batch execution.*

## Input and Output Format
* **Input:** The instances provide the number of intersections $N$, an $N \times N$ matrix of transit times (where $-1$ indicates no connection), and the maximum allowed delay percentage $P$.
* **Output:** The optimal output perfectly mirrors the original graph matrix, replacing closed lanes with $0$. The final line of the printed matrix is followed by the objective value (the total number of successfully converted streets) and an explicit list of the directed edges $(i, j)$ that were kept open in the converted one-way streets.