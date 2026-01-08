*This project has been created as part of the 42 curriculum by <login1>[ywang2]*

# pipex

## Description
### Objectives

This project focuses on handling pipes. (I didn't do bonus)

### Goal
Your program should be executed as follows:<br />
`./pipex file1 cmd1 cmd2 file2`<br />
It must take 4 arguments:
- file1 and file2 are file names.
- cmd1 and cmd2 are shell commands with their parameters.
It must behave exactly like the following shell command<br />
`< file1 cmd1 | cmd2 > file2`

## Instructions
### Compile
Run `make` for pipex

### Test

Your project must comply with the following rules:
- You must submit a Makefile that compiles your source files. It must not perform
unnecessary relinking.
- Your program must never terminate unexpectedly (e.g., segmentation fault, bus
error, double free, etc.).
- Your program must not have memory leaks.
- If you are unsure, handle errors the same way as the shell command:<br />
`< file1 cmd1 | cmd2 > file2`

#### Tester

See links below

## Resources

Regarding **AI** : minimum usage of AI assistant only for identifying bugs.

>[**pipex guide**](https://42-cursus.gitbook.io/guide/2-rank-02/pipex) *by Laura & Simon*

>[**pipex-tester**](https://github.com/vfurmane/pipex-tester) *by vfurmane*

>[**42_pipex_tester**](https://github.com/michmos/42_pipex_tester) *by michmos*

>[**pipex_tester**](https://github.com/bastienkody/pipex_tester) *bastienkody*
