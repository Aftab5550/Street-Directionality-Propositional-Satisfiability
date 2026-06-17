# Street Directionality Problem (SDP) - SAT Model

**Author:** Aftab Ahmed Choudhry  
**Course:** Combinatorial Problem Solving (CPS) - MIRI  
**Technology:** Propositional Satisfiability (Kissat)  

## Overview
This project contains a C++ Propositional Satisfiability (SAT) formulation to solve the Street Directionality Problem. The model utilizes a custom DIMACS CNF constraint generator and the external `kissat` CDCL solver to maximize the number of one-way street conversions. It ensures the new shortest paths respect a maximum travel time threshold via temporal unrolling and a sequential counter wrapped in a binary search loop.

## Prerequisites
To compile and execute this model on a Linux environment (Ubuntu), you must have the following installed:
* **GCC / G++ Compiler** (supporting C++17)
* **GNU Make**
* **Kissat SAT Solver** (The program executes the solver via system calls using the bash pipeline. Ensure `kissat` is compiled and placed in `/usr/local/bin/` or added to your system's PATH so it can be invoked directly from the terminal).

## Directory Structure
* `./report.pdf` - Formal mathematical formulation and analysis of the SAT model.
* `./README.md` - This file.
* `./src/program.cc` - The main C++ source code containing the CNF generator and binary search logic.
* `./src/Makefile` - Compilation script.

## Compilation Instructions
1. Open a terminal and navigate to the `src` directory:
```
cd src
```
2. Compile the program using the provided Makefile:
```
make
```
This will compile the C++ code and generate an executable named `program`.

3. To clean the compiled binaries and the temporary SAT solver files (`tmp.rev`, `tmp.out`), run:
```
make clean
```

## Execution Instructions
The program reads the instance data from standard input (`stdin`) and outputs the optimal solution to standard output (`stdout`). Any internal solver pipeline warnings are routed to `stderr`.

To run a single instance, pass the input file via standard input redirection:
```
./program < ../instances/sdp.0.inp
```

To save the result directly to an output file:
```
./program < ../instances/sdp.0.inp > ../out/sdp.0.out
```

## Batch Run
To execute all test cases automatically, run your provided bash script from inside the `src` directory:
```
./run_all.sh
```

Note: The C++ code is designed to solve one instance at a time without an internal chronometer. As per project guidelines, batch execution scripts should enforce the 60-second timeout externally using the Linux `timeout` command.

### Output Format
When the execution completes, the program will output:
1. The size of the graph `n`.
2. The distance matrix.
3. The threshold percentage `p`.
4. A list of coordinates `i j`, representing the newly converted one-way streets.
5. A single integer at the end representing the optimal objective value (total number of converted streets).