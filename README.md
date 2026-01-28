# minishell

A small Unix shell in C, modelled on bash: pipes, redirections, heredocs, variable expansion, signals and seven builtins. Ecole 42 project, built by a team of two.

```
minishell> export NAME="world"
minishell> echo "hello $NAME"
hello world
minishell> ls -la | grep minishell
minishell> cat < input.txt > output.txt
minishell> << EOF cat
> This is a heredoc
> EOF
This is a heredoc
minishell> exit
```

## My part

- The parsing: tokenisation, quotes, variable expansion, the command list and the syntax checks (`Parsing/`).
- Signal handling (`handle_signal.c`), and work on the builtins `echo`, `export` and `exit`.

## Features

**Builtins.** They run inside the shell process, so `cd` and `export` change the shell itself (see [Execution](#execution)).

| Builtin | What it supports |
| --- | --- |
| `echo` | Prints its arguments. The option `-n` (also `-nn`, `-nnn`...) removes the trailing newline. |
| `cd` | `cd <path>`, or `cd` alone to go to `$HOME`. Updates `PWD` and `OLDPWD`. More than one argument is an error. |
| `pwd` | Prints the current directory. No options. |
| `export` | `export NAME=value` sets or replaces a variable. `export NAME` adds it without a value. With no argument, prints the variables sorted, as `export NAME="value"`. Invalid identifiers are rejected. |
| `unset` | Removes one or more variables. Invalid identifiers are rejected. |
| `env` | Prints the variables that have a value. No options. |
| `exit` | `exit [n]`. Prints `exit`, then leaves with `n` modulo 256, or with the last exit code if `n` is missing. A non-numeric argument exits with 2. Too many arguments is an error and the shell stays open. |

**Redirections.**

| Operator | Meaning |
| --- | --- |
| `<` | Read standard input from a file. |
| `>` | Write standard output to a file, truncating it. |
| `>>` | Write standard output to a file, appending to it. |
| `<<` | Heredoc: read lines until the delimiter line. |

Several redirections can be given on one command. Every file is opened, and the last one of each kind is the one used. If a file cannot be opened, the error is printed and the command does not run.

**Pipes.** Any number of commands chained with `|`, with the redirections of each command applied on top of the pipes.

**Quoting and expansion.**

| Input | Result |
| --- | --- |
| `echo '$HOME'` | Single quotes keep everything literal: `$HOME`. |
| `echo "$HOME"` | Double quotes group words and still expand variables. |
| `echo $?` | Exit code of the last command. |
| `echo $$` | PID of the shell. |
| `echo $UNSET` | An unset variable expands to an empty string. |
| `echo "a   b"` | The spaces inside quotes are kept. |

Operators are recognised without spaces around them: `ls|wc>out` is split into `ls`, `|`, `wc`, `>`, `out`. Operators inside quotes are plain text.

**Signals.**

| Situation | `Ctrl+C` | `Ctrl+\` | `Ctrl+D` |
| --- | --- | --- | --- |
| At the prompt | New line, new prompt, status 130 | Ignored | Prints `exit` and leaves the shell |
| A command is running | Newline printed by the shell, the child gets the default action | Default action | Not a signal |
| Reading a heredoc | Stops the heredoc, back to the prompt, status 130 | Ignored | Stops the heredoc like `Ctrl+C` |

**Exit codes.**

| Code | When |
| --- | --- |
| 0 | Success |
| 1 | Builtin error, or a redirection file that cannot be opened |
| 2 | Syntax error, unclosed quote, or a non-numeric argument to `exit` |
| 126 | An explicit path that is a directory or not executable |
| 127 | Command not found |
| 128 + n | A single external command killed by signal `n` (130 for `Ctrl+C`) |

## Quick start

Prerequisites: `cc`, `make` and the readline development headers (`libreadline-dev` on Debian and Ubuntu).

```bash
make          # builds libft/libft.a, then ./minishell
./minishell
```

Other targets: `make clean` removes the objects, `make fclean` also removes `minishell` and `libft/libft.a`, `make re` rebuilds everything. The build uses `-Wall -Wextra -Werror` and links `-lreadline -lcurses`. The Makefile also adds the Homebrew readline path (`/opt/homebrew/opt/readline`), which is harmless on Linux.

Without readline installed, use Docker instead:

```bash
docker build -t minishell .
docker run --rm -it minishell
```

`./minishell` takes no argument and needs a non-empty environment, otherwise it prints a message and exits with 1.

## Usage examples

Variables and quotes:

```
minishell> export GREETING="hello there"
minishell> echo $GREETING
hello there
minishell> echo '$GREETING'
$GREETING
```

Pipes and redirections:

```
minishell> cat < input.txt | grep error | wc -l > count.txt
minishell> echo "first" > log.txt
minishell> echo "second" >> log.txt
```

Heredoc with expansion:

```
minishell> export NAME="world"
minishell> << END cat
> hello $NAME
> END
hello world
```

Exit codes:

```
minishell> missing_command
minishell> echo $?
minishell> exit 3
```

`missing_command` prints `minishell: missing_command: command not found` and sets `$?` to 127. `exit 3` closes the shell with code 3.

## How it works

One input line goes through the following steps in `main.c`, `Parsing/` and `Exec/`.

```mermaid
flowchart LR
    A[readline] --> B[Input checks]
    B --> C[Tokenisation]
    C --> D[Expansion and quote removal]
    D --> E[Syntax check]
    E --> F[Command list]
    F --> G[Files and heredocs]
    G --> H[execute]
```

### Parsing

1. **Input checks** (`check_prompt_input`): `Ctrl+D` (a `NULL` line) leaves the shell, an empty or blank line is skipped, an unclosed quote is a syntax error, and so is any of `\ ; & ( ) { } ! :` outside quotes.
2. **Tokenisation** (`parse_spaces_quotes`, `parse_special_char`): the line is cut on spaces outside quotes, then each piece is cut again around `<`, `>`, `<<`, `>>` and `|`. `token_type_operator` marks the operators and `token_type_args_files` types the rest: a word right after `<`, `>`, `>>` or `<<` becomes a file name or a heredoc delimiter, any other word is an `ARG`.
3. **Expansion** (`handle_var`): `$VAR`, `$?` and `$$` are replaced token by token. It runs after the line is split, so the result of an expansion is never split again. Single quotes block expansion, double quotes do not. The delimiter of a heredoc is not expanded. Then `remove_quotes_token` strips the quotes.
4. **Syntax check** (`parse_error`): a leading `|`, two consecutive `|`, a redirection not followed by a file name, or an operator at the end of the line print `minishell: syntax error near ...` and set the exit code to 2.
5. **Command list** (`define_cmds`): one `t_cmd` per pipeline segment. Arguments, input files and output files are collected per command, and the executable is looked up (`search_path`): `args[0]` as given if it is executable, otherwise each directory of `PATH`.
6. **Files and heredocs** (`open_files`, `start_heredoc`): input and output files are opened (output files are created or truncated now), and each heredoc is read at this point, before anything runs.

### Execution

`execute` switches the signal handlers to their execution mode, then picks a path from the number of commands.

```mermaid
flowchart TD
    X[execute] --> Y{cmd_count}
    Y -- 1 --> Z{builtin?}
    Z -- yes --> P["exec_builtin: run in the parent,<br/>stdin and stdout saved with dup, restored after"]
    Z -- no --> Q["exec_external: fork, redirections, execve,<br/>parent calls waitpid"]
    Y -- "> 1" --> R["create_pipes: n-1 pipes"]
    R --> S["fork one child per command"]
    S --> T["child: open files, dup2 onto the pipes,<br/>builtin or execve"]
    T --> U["parent closes all pipes, wait() on every child"]
```

- **Single builtin**: executed in the shell process. The original stdin and stdout are saved with `dup`, the redirections are applied with `dup2`, the builtin runs, then the descriptors are restored. This is why `cd`, `export`, `unset` and `exit` affect the shell.
- **Single external command**: `fork`, then in the child the redirections are applied and `execve` is called. The parent calls `waitpid` and reads the status: the exit code, or `128 + signal`. Before forking, an explicit path (containing `/`) is checked with `stat` and `access`, which gives 126 for a directory or a missing execute permission.
- **Pipeline**: `n - 1` pipes are created for `n` commands. Each command is forked. In the child, `compute_fds` selects the previous pipe as input and the next pipe as output, a `<` or `>` redirection replaces them, the descriptors are connected with `dup2`, every pipe is closed, then the command runs (builtin, or `execve`). The parent closes everything and calls `wait` until no child is left. The exit code is the one of the last child reaped.
- **Builtins in a pipeline** run in a child, so they cannot change the shell: `export A=1 | cat` leaves `A` unset in the shell, and `export` ignores its arguments when there is more than one command.
- **Heredocs**: `create_heredoc` reads lines with `readline("> ")` and writes them to a file named `.heredoc_<n>` in the current directory, expanding variables in each line. The file is then used as the input file of the command. It is deleted when the command list is freed, before the next line is parsed.

### Main data structures

Defined in `includes/minishell.h` and `includes/parsing.h`.

| Structure | Fields |
| --- | --- |
| `t_token` | `value`, `type`, `no_expand`, `next`. `type` is a `t_type`: `NONE`, `ARG`, `PIPE`, `REDIR_IN`, `REDIR_OUT`, `REDIR_HEREDOC`, `REDIR_APPEND`, `FILE_IN_NAME`, `HEREDOC_DELIM`, `FILE_OUT_NAME`, `FILE_APPEND_NAME`. |
| `t_cmd` | `args`, `arg_count`, `final_path` (resolved executable), `infile` and `outfile` (`t_file`: `name`, `fd`), `input_file` and `output_file` (every file named on the command line), `append_mode`, `heredoc_delim`, `file_error`, `exit_code`, `executed`, `next`. |
| `t_prompt` | `cmd` (head of the `t_cmd` list), `cmd_count`, `pipes`, `pids`, `pid_minishell`, `input`, `env` (the shell's own copy of the environment), `running`, `exit_code`, `heredoc_index`, `heredoc_interrupted`. |
| `t_path` | `raw` (the value of `PATH`), `paths` (split directories), `full` (candidate path). |

The only global is `g_signal`, set by the signal handlers in `handle_signal.c` and read by the main loop and by the heredoc.

## Project structure

```
minishell/
├── main.c              # prompt loop, input checks
├── handle_signal.c     # interactive, execution and heredoc signal handlers
├── Parsing/            # tokenisation, expansion, syntax check, t_cmd list
├── Exec/               # execute, pipes, external commands, heredoc, PATH lookup
├── Builtins/           # one file per builtin, plus the dispatcher
├── includes/           # minishell.h, parsing.h, exec.h, builtin.h
├── libft/              # the project's own C library
├── docs/               # architecture.fr.md
└── Makefile
```

## Differences with bash

- No `&&`, `||`, `;`, subshells `( )`, `{ }`, `!` or backslash: these characters are a syntax error when unquoted.
- No wildcards (`*`), no `~` expansion, no file descriptor redirections such as `2>` or `2>&1`.
- No job control (`&`, `fg`, `bg`), no aliases, no functions, no script file as input.
- `export` has no `+=` form and no options. `env`, `pwd` and `cd` take no options.
- A heredoc expands variables even when its delimiter is quoted.
- Heredoc files are created in the current directory, so it must be writable.

## Read more

[docs/architecture.fr.md](docs/architecture.fr.md), in French: the original architecture notes.
