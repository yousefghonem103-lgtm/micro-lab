# Reading Machine Code with GCC and GDB

Hands-on lab for **CS:APP Chapter 3** (Machine-Level Programming). You will compile a small C program that contains the example functions from our lectures, then use GDB to watch each one run, one machine instruction at a time.

By the end you should be comfortable with:

- Reading x86-64 assembly (AT&T syntax) and matching it to the C code.
- Setting breakpoints, stepping through instructions, and inspecting registers, memory and the stack in GDB.
- Seeing how arguments, return values, condition codes, conditional jumps, local data, procedure calls and recursion look in real machine code.

## Files

| File | What it is |
|---|---|
| `program.c` | The example functions from lectures 05, 06 and 07, copied exactly from the slides. Only `main` is new; it calls each function once. |
| `README.md` | This file: how to build, run and explore the program. |

## The functions (make sure to study them from the slides)

| # | Function | Lecture / slide | Topic |
|---|---|---|---|
| 1 | `swap` | 05 / slide 28 | Registers, operands, `mov`, memory addressing |
| 2 | `arith` | 05 / slide 42 | `lea`, shifts, `imul`, arithmetic expressions |
| 3 | `gt` | 06 / slide 9 | Condition codes, `cmp`, `setg`, `movzbl` |
| 4 | `absdiff` | 06 / slides 12 and 16 | Conditional branches (and conditional move) |
| 5 | `mult2`, `multstore` | 07 / slide 8 | Passing control and data, `call` / `ret`, saving `%rbx` |
| 6 | `incr`, `call_incr` | 07 / slides 33 and 34 | Stack frame, passing data through a pointer, local data |
| 7 | `call_incr2` | 07 / slide 43 | Callee-saved register `%rbx` across a call |
| 8 | `pcount_r` | 07 / slide 46 | Recursion, callee-saved register `%rbx` |

The numbers `main` passes to each function are arbitrary. Study every function on its own.

## Build

You need a **Linux x86-64** machine (PC, VM, WSL or github codespaces) with `gcc` and `gdb`. Apple Silicon Macs are ARM, so use a Linux VM , WSL2 or github codespaces.

```bash
gcc -g -Og -fno-stack-protector -fcf-protection=none -fno-pie -no-pie -o prog program.c
```

What the options do:

| Option | Why it is there |
|---|---|
| `-g` | Keeps function and line information so GDB can show names and C lines. |
| `-Og` | The optimization level used in the lectures. |
| `-fno-stack-protector`, `-fcf-protection=none` | Remove extra safety instructions that modern GCC adds by default (not part of this course). |
| `-fno-pie -no-pie` | Fixed code addresses (like `0x401136`, similar to the slides' `0x400595`) instead of randomized ones. |

These options work with any recent GCC (13 or newer). The assembly may differ slightly between versions (for example, the order of two independent instructions); the structure is the same.

Run it:

```bash
./prog          # n = 5
./prog 12       # n = 12 (changes what main passes to some functions)
```

Expected output with the default `n = 5`:

```
swap(&a,&b)     : a=15 b=5
arith(n,3,2)    : 1530
gt(n,3)         : 1
absdiff(n,10)   : 5
multstore(n,7,&d): 35
call_incr()     : 33426
call_incr2(n)   : 15218
pcount_r(255)   : 8
```

## Optional: the assembly as a text file

```bash
gcc -S -Og -fno-stack-protector -fcf-protection=none -fno-pie -no-pie program.c -o program.s
```

`program.s` shows instructions with size suffixes (`movq`, `addq`), exactly like the slides. GDB and `objdump -d` show the same instructions without the suffix (`mov`, `add`). Lines starting with `.` are assembler directives; ignore them.

> Your assembly may differ slightly from the slides (instruction order, which register is used). That is normal: the slides use an older GCC. The *structure* is the same.

## Starting GDB

```bash
gdb ./prog
```

GDB already uses AT&T syntax, matching the slides. You do not need to change anything.

**Important:** in GDB commands, registers are written with a **dollar sign** (`$rdi`), while in the assembly listing they appear with a percent sign (`%rdi`).

## GDB commands you will need

**Stopping and running**

| Command | What it does |
|---|---|
| `break swap` | Stop at the start of the function `swap` |
| `break pcount_r if $rdi == 0` | Stop only when a condition is true |
| `info breakpoints` | List breakpoints |
| `run` or `run 12` | Start the program (optionally with an argument) |
| `continue` (`c`) | Resume until the next breakpoint |
| `delete 2` | Remove breakpoint 2 |
| `quit` (`q`) | Leave GDB |

**Stepping**

| Command | What it does |
|---|---|
| `stepi` (`si`) | Run **one instruction**; goes into calls |
| `nexti` (`ni`) | Run one instruction; runs a whole `call` as one step |
| `stepi 5` | Run five instructions |
| `finish` | Run until the current function returns; prints the return value |
| Enter | Repeat the last command |

**Looking at code**

| Command | What it does |
|---|---|
| `disassemble` | The current function; `=>` marks the next instruction |
| `x/5i $rip` | The next 5 instructions |
| `display/i $rip` | Show the next instruction automatically after every step |

**Looking at registers and flags**

| Command | What it does |
|---|---|
| `info registers rdi rsi` | Only the registers you name |
| `info registers` | All general registers |
| `print $rax` / `print/x $rax` | One register, in decimal / hex |
| `print $eflags` | Flags that are set, for example `[ CF SF IF ]` |
| `print $rsp` | The stack pointer |

**Looking at memory and the stack**

| Command | What it does |
|---|---|
| `x/gd $rdi` | The 8-byte number the address in `rdi` points to, in decimal |
| `x/4gx $rsp` | Four 8-byte values from the stack pointer, in hex |
| `backtrace` (`bt`) | The chain of calls that led here |
| `info frame` | Details of the current frame, including the saved return address |

For `x/NFU address`: **N** = how many, **F** = format (`x` hex, `d` decimal, `i` instruction), **U** = unit (`b` 1 byte, `w` 4 bytes, `g` 8 bytes).

## Command shortforms

Most GDB commands can be shortened. Both forms do exactly the same thing.

| Command | Short form | What it does |
|---|---|---|
| `break <place>` | `b` | Set a breakpoint (a function, `file:line`, or `*address`) |
| `info breakpoints` | `i b` | List all breakpoints |
| `delete <n>` | `d <n>` | Remove breakpoint number *n* |
| `disable <n>` / `enable <n>` | | Turn a breakpoint off or on without deleting it |
| `run [args]` | `r [args]` | Start the program |
| `start` | | Run and stop at the beginning of `main` |
| `continue` | `c` | Resume until the next breakpoint |
| `kill` | `k` | Stop the program being debugged |
| `quit` | `q` | Leave GDB |
| `stepi [n]` | `si [n]` | Run one (or *n*) instruction(s); enters calls |
| `nexti [n]` | `ni [n]` | Run one (or *n*) instruction(s); steps over calls |
| `step` | `s` | Run one line of C; enters calls |
| `next` | `n` | Run one line of C; steps over calls |
| `until` | `u` | Continue until a line past the current one is reached (useful to leave loops) |
| `finish` | `fin` | Run until the current function returns |
| `backtrace` | `bt` (or `where`) | Show the chain of calls |
| `up` / `down` | | Move to the caller's frame / back |
| `info frame` | `i f` | Details of the current frame (saved return address, etc.) |
| `info locals` | `i lo` | Local variables of the current function |
| `info args` | `i ar` | Arguments of the current function |
| `info registers [reg]` | `i r [reg]` | Show registers (all, or only the ones you name) |
| `print <expr>` | `p <expr>` | Print a value or register, for example `p $rax` |
| `print/x <expr>` | `p/x <expr>` | Print in hexadecimal |
| `x/NFU <addr>` | | Examine memory (format explained above) |
| `display/i $rip` | | Show the next instruction after every stop |
| `undisplay <n>` | | Stop showing display number *n* |
| `disassemble` | `disas` | Show the assembly of the current function |
| `list` | `l` | Show the C source around the current line |
| `help <command>` | `h <command>` | Built-in help |
| (empty line, just Enter) | | Repeat the last command |

## Seeing source and assembly together: `layout split`

GDB has a text user interface (TUI) that shows code windows above the command prompt. The most useful layout for this lab is `layout split`: the C source and the assembly side by side, so you can see which instructions belong to which line of C.

```
(gdb) break main
(gdb) run
(gdb) layout split
(gdb) stepi              # both windows follow the program
```

- The **source** window marks the current C line.
- The **assembly** window marks the next instruction to execute.
- The **command** window at the bottom is where you keep typing commands.

Layouts you can switch between:

| Command | Windows shown |
|---|---|
| `layout src` | C source + command |
| `layout asm` | Assembly + command |
| `layout split` | C source + assembly + command |
| `layout regs` | Registers (changed values highlighted) + source or assembly + command |
| `tui disable` / `tui enable` | Leave / re-enter the TUI |
| `focus cmd`, `focus src`, `focus asm` | Choose which window receives the keyboard |
| `refresh` | Redraw the screen |

Keys:

| Keys | Action |
|---|---|
| `Ctrl-x a` | Turn the TUI on or off |
| `Ctrl-x o` | Move the focus to the next window (arrow keys and Page Up / Page Down scroll the window that has focus) |
| `Ctrl-x 1` | Show a single window |
| `Ctrl-x 2` | Show two windows (press again to cycle through combinations) |
| `Ctrl-l` | Redraw the screen if it looks broken |
| `Ctrl-p` / `Ctrl-n` | Previous / next command (use these when a code window has focus, because the arrow keys scroll it) |

Tips:

- Start GDB from the folder that contains `program.c`, otherwise the source window may say "No source available". If that happens, run `directory <folder>` with the folder that contains `program.c`.
- Use a large terminal window. Three windows need room.
- Program output (the `printf` lines) can scramble the display. Press `Ctrl-l` to redraw.

## A routine that works for every function

```
(gdb) break <function>
(gdb) run
(gdb) info registers rdi rsi rdx     # the arguments
(gdb) disassemble                    # the whole function
(gdb) display/i $rip
(gdb) stepi                          # and repeat
```

Use this routine to explore any function in `program.c`. Addresses and some values will differ on your machine; compare the *pattern*, not the exact numbers.


## Troubleshooting

| Problem | Fix |
|---|---|
| `No symbol table is loaded` | You forgot `-g` when compiling. Rebuild. |
| `Function "xyz" not defined` | Check the spelling. After rebuilding, restart GDB. |
| `The program is not being run.` | Type `run` first. |
| A breakpoint never hits | The function may not be called with your input; check `main`, or use `run` with a different argument. |
| My addresses differ from my friend's | Normal. Compare the pattern, not the numbers. |
| My assembly differs from the slides | Normal. The slides were made with an older GCC; the structure is the same. |
| Extra lines such as `endbr64` or `%fs:0x28` appear | You compiled without `-fno-stack-protector -fcf-protection=none`. It still works; those lines are extra. |
| The GDB screen is garbled (TUI) | Press `Ctrl-l`. If it is still broken, press `Ctrl-x a`. |
| The source window says "No source available" | Start GDB from the folder containing `program.c`, or use `directory <folder>`. |
| I typed the wrong command | Nothing is permanent. Type the right one. You cannot break the program by looking at it. |
