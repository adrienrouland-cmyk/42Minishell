*This project has been created as part of the 42 curriculum by arouland[, ymoumene]*

**Description**

Minishell is a simplified implementation of a shell (command-line interpreter) inspired by Bash. The primary goal of this project is to gain a deep understanding of the internal workings of an operating system, specifically process creation, memory management, signals, and file descriptors.

This shell is capable of:
- Parsing and executing simple commands with their arguments.
- Managing pipelines (|), ANDIF (&&), and ORIF (||).
- Handling file redirections: input (<), output (>), append mode (>>), and heredoc mode (<<).
- Implementing built-in commands such as cd, echo, env, export, unset, exit and pwd.
- Managing environment variables (including expansion of variables and $?).
- Handling system signals like Ctrl-C, Ctrl-D, and Ctrl-\ in a manner consistent with Bash.

**Instructions**

make
make bonus for the bonus
To execute : ./minishell
To exit : Ctrl D (or if in a prompt : Ctrl C then Ctrl D)

**Resources**

Shell Documentation: Bash Reference Manual
Man Pages: execve(2), fork(2), wait(2), pipe(2), sigaction(2)...
Article of Dylan Gibrat on Medium
AI for explanations and some debugging