# 🔁 LLVM Transformation Pass: Loop Reversal

This repository contains an **LLVM Transformation Pass** developed to reverse the iteration order of a simple loop (e.g., i=0 to N-1 becomes i=N-1 to 0) while **guaranteeing semantic preservation**. This involves correctly adjusting the loop's control flow and remapping the induction variable's usage throughout the loop body.

This project was developed as an assignment for [Course Name/Number] at [University Name].

## 🎯 Core Transformation Logic

The pass transforms a loop with a forward iteration into one with a backward iteration, without changing the sequence of operations performed by the loop body.

### Analysis Passes Utilized

To enable the correct transformation, this pass relies on the following built-in LLVM analysis passes:

1.  **LoopInfo:** Used for efficiently **iterating over and analyzing the structure of loops** within the function's control-flow graph.
2.  **ScalarEvolution (SE):** Used for **determining the loop bounds and step size** of the induction variable, which is crucial for calculating the remapping expression.

### Core Changes Implemented

The transformation involves restructuring the loop header and updating the loop body:

* **Comparison Update:** Modified the loop's conditional branch (e.g., changed `i < 10` to `i >= 0`).
* **Induction Variable Initialization:** Updated the induction variable's initial value (PHI node) from the old starting bound to the **new final bound**.
* **Step Function Update:** Updated the loop's step instruction from an increment to a **decrement** (or vice versa), depending on the original bounds and direction.
* **Induction Variable Replacement:** Replaced all uses of the old induction variable within the loop body with the **appropriate remapped expression** (e.g., $i_{new} = \text{Bound} - i_{old}$) to preserve the iteration space and semantics.
* **Control Flow (Basic Blocks):** Logic was implemented (including recursive traversal, based on lecture slides/external resource code) to ensure all basic blocks affected by the transformation are correctly handled and preserve the original control flow semantics.

## 🛠️ Implementation & Usage

The pass is built into the LLVM framework and can be executed using the `opt` tool.

### 1. Directory Structure

Place your source files and headers within the specified LLVM directory structure:

$LLVM_SOURCE_TREE/
└── lib/
└── Transforms/
└── LoopReversal/  <-- Source files (.cpp, .h)
└── include/
└── llvm/
└── Transforms/
└── LoopReversal/  <-- Header files (.h)


### 2. Building the Pass

1.  **Update CMake:** Ensure the `LoopReversal` directory is added to `$LLVM_SOURCE_TREE/lib/Transforms/CMakeLists.txt`.
2.  **Compile:** Recompile LLVM from your build directory.

    ```bash
    cd $LLVM_BUILD_DIR
    ninja
    # OR
    make
    ```

The pass plugin (`LoopReversal.so`) will be created in `$LLVM_BUILD_DIR/lib`.

### 3. Execution

The pass is registered as `loop-reversal`.

```bash
opt -load-pass-plugin=$LLVM_BUILD/lib/LoopReversal.so \
    -passes="loop-reversal" \
    <input_file>.ll \
    -S -o <output_file>.ll
🧪 Test Cases
The test/ directory contains C/C++ source code examples and their generated LLVM IR (.ll) files, used to validate the pass against various loop bounds, step values, and induction variable usage patterns.
