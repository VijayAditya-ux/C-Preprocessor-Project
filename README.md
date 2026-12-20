# C Preprocessor Project

## Overview

The **C Preprocessor Project** is a C-based implementation of selected preprocessor operations. It demonstrates how a source file can be processed through header-file inclusion, comment removal, and macro handling before compilation.

The program reads a C source file, performs the implemented preprocessing stages, and writes the macro-processed result to an intermediate file.

## Features

- **File inclusion:** Reads quoted header files referenced by `#include` directives and inserts their contents.
- **Comment removal:** Removes single-line (`//`) and multi-line (`/* ... */`) comments.
- **Macro handling:** Identifies `#define` directives and stores macro names, arguments, and replacement bodies.
- **Macro replacement:** Replaces supported object-like and function-like macro references in the source.

## Project Structure


C-Preprocessor-Project/
├── main.c              # Entry point and preprocessing sequence
├── header.h            # Header declarations and macro structure
├── file_inclusion.c    # Header-file inclusion logic
├── comment_removal.c   # Single-line and multi-line comment removal
├── macro_handler.c     # Macro parsing and replacement
└── README.md           # Project documentation


## Requirements

- A C compiler such as GCC
- A terminal or command prompt
- Header files referenced by quoted `#include` directives should be accessible from the program's working directory or the path specified in the source file.

## Compilation

Open a terminal in the project directory and compile the source files:


gcc main.c file_inclusion.c comment_removal.c macro_handler.c -o mypreprocessor


## Usage

Pass the C source file as a command-line argument:

./mypreprocessor inputfile.c

On Windows, run the executable as:

mypreprocessor.exe inputfile.c


If the input argument is missing, the program displays the usage message:

USAGE: ./mypreprocessor inputfile.c

## Processing Flow

The program performs the following stages:

1. **Input validation:** Checks that exactly one input filename is provided and opens the source file.
2. **File inclusion:** Processes quoted `#include` directives and writes the intermediate content to `op1.i`.
3. **Comment removal:** Reads `op1.i`, removes single-line and multi-line comments, and writes the result to `op2.i`.
4. **Macro processing:** Reads `op2.i`, processes `#define` directives, performs supported macro replacements, and writes the final result to `op.i`.
5. **Cleanup:** Removes the temporary files `op1.i` and `op2.i`.

## Output

The final preprocessed output is written to:

op.i

The intermediate files `op1.i` and `op2.i` are temporary files and are removed after processing.

## Example

Create an input file named `inputfile.c`:

#include "header.h"

#define VALUE 10
#define ADD(a,b) a+b

int main()
{
    // Display a value
    int result = ADD(VALUE, 5);
    printf("%d\n", result);
    return 0;
}

Run the program:

./mypreprocessor inputfile.c

After successful execution, inspect the generated output:

cat op.i

The output contains the included header content, with comments removed and supported macros expanded.

## Important Notes and Limitations

- This is an educational implementation of selected preprocessor features, not a complete replacement for the standard C preprocessor.
- Header inclusion currently focuses on quoted include paths; standard system-header search paths are not fully implemented.
- Macro expansion supports basic object-like and function-like macros. It does not implement every rule of the C preprocessor.
- Advanced cases such as nested macro expansion, stringification, token pasting, conditional compilation, and complex argument parsing are not fully supported.
- The program uses fixed-size buffers and temporary output filenames (`op1.i`, `op2.i`, and `op.i`). Run it from a writable directory and avoid concurrent runs in the same directory.

## Learning Objectives

This project helps demonstrate:

- File handling in C using `FILE`, `fopen()`, `fgetc()`, and `fputc()`.
- String processing using functions such as `strcmp()`, `strncmp()`, and `strstr()`.
- Dynamic memory allocation using `malloc()` and `free()`.
- Parsing and processing source-code text.
- Breaking a larger task into separate functions and source files.


