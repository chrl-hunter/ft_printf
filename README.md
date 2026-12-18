*This project has been created as part of the 42 curriculum by cperez-h.*

# ft_printf

## Description

`ft_printf` is a 42 Common Core project that recreates the mandatory conversions of the C library's `printf()` function. It introduces variadic arguments, number formatting and output handling.

The project builds a static library, `libftprintf.a`, with the following public function:

```c
int ft_printf(char const *format, ...);
```

Output is written to standard output without an internal buffer. On successful writes, the return value is the number of characters printed.

| Conversion | Output |
|---|---|
| `%c` | A single character. |
| `%s` | A null-terminated string. |
| `%p` | A pointer in hexadecimal with a `0x` prefix. |
| `%d`, `%i` | A signed decimal integer. |
| `%u` | An unsigned decimal integer. |
| `%x`, `%X` | A hexadecimal integer in lowercase or uppercase. |
| `%%` | A literal percent sign. |

This implementation covers the mandatory part. Bonus flags, field width and precision are not implemented. Null strings are displayed as `(null)` and null pointers as `(nil)`.

## Instructions

### Requirements and compilation

A POSIX-compatible system, a C compiler (`cc`), `make` and `ar` are required.

From the repository root:

```bash
make
```

This creates `libftprintf.a` in the repository root using `-Wall -Wextra -Werror`.

| Command | Action |
|---|---|
| `make` | Build the library. |
| `make clean` | Remove object files. |
| `make fclean` | Remove object files and the library. |
| `make re` | Rebuild from scratch. |

### Usage

Include `ft_printf.h` and link your program against the library. For example, save this as `main.c`:

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("Hello %s! Number: %d, hex: %x, progress: %u%%\n",
        "42", -42, 255, 100u);
    return (0);
}
```

Compile and run:

```bash
cc -Wall -Wextra -Werror main.c -L. -lftprintf -o example.out
./example.out
```

Expected output:

```text
Hello 42! Number: -42, hex: ff, progress: 100%
```

### Coding standard

With the local 42dev environment available, check the project sources using:

```bash
42dev norminette ft_printf.c ft_putnbr.c ft_putstr.c ft_printf.h
```

These four files passed this check during the repository review. Compilation and functional tests were not run as part of that review.

## Implementation

The format string is scanned once, from left to right. Ordinary characters are written directly; a `%` introduces a conversion dispatched by `ft_parse`. A `va_list` provides each argument with the type expected by its conversion. Each helper returns a character count, which `ft_printf` adds to its total.

Numbers are printed recursively: division by the base processes the leading digits, then the remainder selects the current digit from a constant digit string. The same helper handles decimal and hexadecimal output, with a separate uppercase digit string for `%X`. Signed decimal output prints the sign separately and computes the magnitude using unsigned arithmetic, including for the minimum `int` value. Pointer output adds the `0x` prefix before hexadecimal conversion.

The implementation uses only scalar variables, pointers, constant digit strings and the `va_list` argument state. No dynamic allocation or persistent data structure is needed because output is produced as the format is read. This keeps memory management simple and follows the requirement to avoid implementing printf-style buffering.

For successful output, processing takes time proportional to the format length plus the number of characters printed. Auxiliary storage is constant except for the recursive number conversion, whose stack depth is proportional to the number of digits. Writing one character at a time favors a small implementation at the cost of more system calls.

| File | Responsibility |
|---|---|
| `ft_printf.c` | Format scanning, variadic arguments and conversion dispatch. |
| `ft_putstr.c` | Character and string output. |
| `ft_putnbr.c` | Signed integers, base conversion and pointer output. |
| `ft_printf.h` | Function declarations and required includes. |
| `Makefile` | Library compilation and cleanup rules. |

## Resources

- `man 3 printf` — conversion syntax, argument types and return values.
- `man 3 stdarg` — `va_list`, `va_start`, `va_arg` and `va_end`.
- `man 2 write` — output through file descriptors.
- `man 1 ar` — creating static archives.
- The ft_printf subject, version 12.0 — mandatory requirements and submission rules.

### Use of Artificial Intelligence

OpenAI Codex was used to compare the repository with the subject, identify missing submission files, update `.gitignore`, run Norminette through the local 42dev environment, and draft this README using the get_next_line README as a style reference.

These review and documentation tasks did not modify the C implementation. The recorded Norminette result checks coding style; it does not establish functional correctness.
