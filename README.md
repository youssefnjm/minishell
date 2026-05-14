# Minishell

## Overview

**Minishell** is a 42 Network project that involves creating a simple shell. It’s a deep dive into process creation and synchronization using system calls, as well as the intricacies of command-line parsing.

The project was developed in a team of two, following a strict modular approach to separate the command interpretation from the actual execution logic.

## Features

* **Prompt display** when waiting for a new command.
* **Working history** (thanks to `readline`).
* **Execution** of executables (based on the `PATH` variable or relative/absolute paths).
* **Built-ins**: `echo`, `cd`, `pwd`, `export`, `unset`, `env`, `exit`.
* **Redirections**: `<`, `>`, `>>`, and `<<` (here-doc).
* **Pipes** `|`: The output of each command in the pipeline is connected to the input of the next command via a pipe.
* **Environment variables** expansion ($VAR).
* **Signals handling**: `Ctrl-C`, `Ctrl-D`, and `Ctrl-\` behave like in Bash.

##  Architecture

The project is split into two main modules to ensure clean code and easier debugging:

### 1. Parsing (The Frontend)

Handled the command-line input:

* **Lexer**: Tokenizing the input string (words, pipes, redirections).
* **Parser**: Organizing tokens into a command structure (AST or linked list).
* **Expander**: Handling environment variables and quote removal.

### 2. Execution (The Backend)

Handled the logic of running the commands:

* **Redirection Handling**: Managing file descriptors using `dup2` and `open`.
* **Pipe Management**: Creating pipes and managing the lifecycle of child processes.
* **Process Control**: Forking processes and using `waitpid` to capture exit statuses.
* **Built-in Integration**: Executing built-in functions within the parent or child process as required.

## How to use

1. **Clone the repository:**
```bash
git clone git@github.com:youssefnjm/minishell.git
cd minishell
```


2. **Compile:**
```bash
make all
```


3. **Run:**
```bash
./minishell
```


## Credits

* **[MINATOnmk]**: Parsing, Lexing, and Expansion.
* **[youssefnjm]**: Execution logic, Pipe handling, and Redirections.

