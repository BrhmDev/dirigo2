# DIRIGO

The Dirigo language focuses on file management and basic math operations.
It has straightforward syntax that is similar to C++.

The goal of this project was to gain insight into interesting concepts
including Context Free Grammars and LR-parsing.

## Features
- File operations (move, copy, delete)
- Mathematical expressions
- For- and while-loops
- If-statements
- Self defined functions
- ...

## How to run (CLion)
- Build the _update_dirigo_table_ target (hammer button)
- Run the _dirigo_ target with input file as program argument
- Check the 'input' folder for example Dirigo files

## Technical details

The syntax is defined by a **Context Free Grammar.**

A **Dirigo input file** is provided as program argument.
The **lexer** analyses and tokenizes the Dirigo input.

Then, the **LR-Parser** analyses the **tokenstream** and produces 
the **Abstract Syntax Tree**. 

Finally, the AST is passed
to the **interpreter** and the program is executed.
