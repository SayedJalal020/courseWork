CMPS3500 MiniScheme Project Group 02
Checkpoint 1: Parser / Reader Milestone

+ Overview
This submission includes the required project structure, a runner skeleton (run_all.sh), and a working parser in the procedural implementation.

+ Project Structure

CMPS3500_MiniScheme_Group02/
  procedural/       Parser implementation (C/C++)
  oop/              Placeholder for Java implementation
  functional/       Placeholder for Lisp implementation
  tests/            Public test cases
  challenges/       Challenge test cases
  docs/             Documentation (future checkpoints)
  run_all.sh        Command-driven runner script
  README.txt        This file

+ Implemented For Checkpoint 2

+ Fully functional is the C++ implementation
- integar literals
- boolean literals
- primitve arithmetic operations
- comparison operations
- if expressions
- lambda expressions
- function application
= Lexical scoping

+ progress OOP Java
- file loading implemented
- Tokenization adn parsing structure in progress
- partial evaluator support for simple expression
- other features work in progress

+ functional (Lisp)
- file reading and input handling implemented 
- basic tokenization completed
- evaluator strucutre started
- core evaluator features still under development
 

+ Implemented Features (Checkpoint 1)

- A working parser/reader in the procedural implementation
- Ability to read MiniScheme expressions from a file
- Tokenization of input expressions
- Basic parsing of nested expressions (parentheses-based structure)

Examples of supported expressions:
(+ 1 2)
(if #t 10 20)
(let ((x 10)) (+ x 1))

+ How to Run
1. Compile the procedural parser:
   cd procedural && make && cd ../

2. Make sure the runner script is executable:
   chmod +x run_all.sh

3. Run a test case using the procedural parser:
   ./run_all.sh run-case procedural tests/public/<file>.scm

4. List available test cases:
   ./run_all.sh list-cases

+ Runner Script (run_all.sh)

+ Output Format
  Successful parse:
    Status: OK
    Result: (parsed successfully - evaluator not yet implemented)
    Type: unknown

  Parse error:
    Status: ERROR
    Error: PARSE_ERROR

The runner script is a skeleton implementation for this checkpoint. It supports:
- Listing test cases
- Running the procedural parser on a given file (run-case)
- Comparing all three implementations on a given file (compare-case)
  Note: oop and functional show NOT IMPLEMENTED until Checkpoint 2

The full functionality (including compare-case and multiple implementations) will be completed in later checkpoints.

+ Notes

- Only the procedural implementation contains a working parser at this stage.
- The oop and functional folders are placeholders for future development.
- This submission focuses on correctness of parsing, not evaluation.

