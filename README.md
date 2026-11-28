*This project has been created as part of the 42 curriculum by imel-hac*
## Description

**ft_printf** is a C project from the 42 curriculum whose goal is to recode the standard `printf` function. `ft_printf` takes a format string and a variable number of arguments, writes the formatted output to the standard output, and returns the number of characters printed.

The goal of the project is to understand how variadic functions work (`<stdarg.h>`) and to practice writing clean, modular code, where each conversion is handled by a small dedicated helper function.

### Overview

`ft_printf` reads the format string character by character. Regular characters are printed as they are, and when a `%` is found, the next character is read and the matching helper is called with the next argument from the argument list. Each helper writes its output with `write` and returns the number of characters written, so `ft_printf` can add them up and return the total.

| Specifier | Description | Helper |
|-----------|-------------|--------|
| `%c` | A single character | `ft_putchar` |
| `%s` | A string | `ft_putstr` |
| `%p` | A pointer address in hexadecimal | `ft_putptr` |
| `%d` / `%i` | A signed decimal integer | `ft_putnbr` |
| `%u` | An unsigned decimal integer | `ft_put_uns_nbr` |
| `%x` / `%X` | An unsigned hexadecimal number (lowercase / uppercase) | `ft_puthex` |
| `%%` | A literal percent sign | handled in `ft_printf` |
## Instructions

### Compilation

The project is compiled with `cc` and the flags `-Wall -Wextra -Werror`. A `Makefile` is provided at the root of the repository.

```bash
make
```

This creates the static library `libftprintf.a`.

The following rules are available:

| Rule | Description |
|------|-------------|
| `make` / `make all` | Compiles the sources and creates `libftprintf.a` |
| `make clean` | Removes the object files |
| `make fclean` | Removes the object files and `libftprintf.a` |
| `make re` | Recompiles everything from scratch |

### Installation

Clone the repository and build the library:

```bash
git clone <repository_url>
cd ft_printf
make
```

###  Execution

Include the header in your code and link your program with the library:

```c
#include "ft_printf.h"

int	main(void)
{
	ft_printf("Hello %s, the answer is %d\n", "42", 42);
	return (0);
}
```

```bash
cc -Wall -Wextra -Werror main.c libftprintf.a -o test
./test
```
## Resources

### References

- [`printf(3)` manual page](https://man7.org/linux/man-pages/man3/printf.3.html): behavior of the original `printf` and its conversion specifiers.
- [`stdarg(3)` manual page](https://man7.org/linux/man-pages/man3/stdarg.3.html): `va_start`, `va_arg`, `va_end` and `va_list`.
- [`write(2)` manual page](https://man7.org/linux/man-pages/man2/write.2.html): the system call used to print output.
- [GNU C Library: Variadic Functions](https://www.gnu.org/software/libc/manual/html_node/Variadic-Functions.html): how variadic functions work in C.
- [cppreference: Variadic arguments](https://en.cppreference.com/w/c/variadic): reference for `<stdarg.h>`.
- Kernighan, B. W. and Ritchie, D. M., *The C Programming Language*, 2nd edition: chapter on functions and variable-length argument lists.

## Features

- Recreates the behavior of the standard `printf` with the prototype `int ft_printf(const char *format, ...)`.
- Handles the following conversions: `%c`, `%s`, `%p`, `%d`, `%i`, `%u`, `%x`, `%X` and `%%`.
- Returns the number of characters printed, like the original `printf`.
- Uses only `write` and the `<stdarg.h>` macros: no call to the standard `printf` family.
- Builds as a static library (`libftprintf.a`) that can be linked to any C program.
- Modular code: one small helper function per conversion.

Flags, field width and precision are not handled (mandatory part only).

## Usage Examples

### Basic usage

```c
#include "ft_printf.h"

int	main(void)
{
	int	n;
	int	count;

	n = 42;
	ft_printf("Character: %c\n", 'A');
	ft_printf("String: %s\n", "Hello, 42!");
	ft_printf("Integer: %d and %i\n", 42, -42);
	ft_printf("Unsigned: %u\n", 4294967295u);
	ft_printf("Hexadecimal: %x and %X\n", 255, 255);
	ft_printf("Pointer: %p\n", (void *)&n);
	ft_printf("Percent: 100%%\n");
	count = ft_printf("Hello\n");
	ft_printf("Characters printed: %d\n", count);
	return (0);
}
```

Output (the address of the pointer changes at each run):

```text
Character: A
String: Hello, 42!
Integer: 42 and -42
Unsigned: 4294967295
Hexadecimal: ff and FF
Pointer: 0x7ffd5c3a1b2c
Percent: 100%
Hello
Characters printed: 6
```

### Limit values

```c
#include <limits.h>
#include "ft_printf.h"

int	main(void)
{
	ft_printf("%d %i\n", INT_MAX, INT_MIN);
	ft_printf("%u\n", UINT_MAX);
	ft_printf("%x %X\n", UINT_MAX, UINT_MAX);
	ft_printf("%x\n", 0);
	return (0);
}
```

Output:

```text
2147483647 -2147483648
4294967295
ffffffff FFFFFFFF
0
```

## Technical Choices

- **Language and flags:** C, compiled with `cc -Wall -Wextra -Werror`.
- **Allowed functions:** only `write` and the `va_start`, `va_arg`, `va_end` macros. No standard output function is used.
- **No global variables:** the number of printed characters is passed back through the return values of the helpers.
- **Header:** `ft_printf.h` declares `ft_printf` and all its helpers, and uses include guards to avoid double inclusion.
- **Library:** the objects are archived in `libftprintf.a`, so the project can be reused in other projects.
- **Code style:** the code follows the 42 Norm, which is one of the reasons why the logic is split into small helper functions.
- The choice of the algorithm and of the data structure is explained in the section above (Algorithm and Data Structure).

## Algorithm and data structure

### Overview

`ft_printf` is implemented as a **single-pass, linear scan** of the format string combined with a **dispatch** on the conversion specifier. There is no intermediate buffer and no custom data structure: the state of the function is made of just three things.

1. The `va_list` holding the variadic arguments.
2. An index (or pointer) walking through the format string.
3. An integer accumulator holding the number of characters printed so far.

### Step-by-step

1. **Initialise** the `va_list` with `va_start(arg, format)` and set the counter to `0`.
2. **Scan** the format string character by character:
   - If the current character is not `%`, write it with `ft_putchar` and add the returned value to the counter.
   - If it is `%`, look at the **next** character, which is the specifier, and pass it with the `va_list` to a dispatch function. Then skip over the specifier.
3. **Dispatch** on the specifier:
   - `c` calls `ft_putchar(va_arg(arg, int))`
   - `s` calls `ft_putstr(va_arg(arg, char *))`
   - `p` calls `ft_putptr(va_arg(arg, void *))`
   - `d` and `i` call `ft_putnbr(va_arg(arg, int))`
   - `u` calls `ft_put_uns_nbr(va_arg(arg, unsigned int))`
   - `x` and `X` call `ft_puthex(va_arg(arg, unsigned int), c)`
   - `%` calls `ft_putchar('%')`
4. **Accumulate** the value returned by each helper into the counter.
5. **Finish** with `va_end(arg)` and return the counter.

In simplified form:

```c
int	ft_printf(const char *format, ...)
{
	int		i;
	int		count;
	va_list	arg;

	if (!format)
		return (-1);
	va_start(arg, format);
	count = 0;
	while (*format)
	{
		i = 0;
		if (*format == '%' && *(format + 1))
			i = ft_format(*(++format), &arg);
		else
			i = ft_putchar(*format);
		if (i == -1)
		{
			va_end(arg);
			return (-1);
		}
		count += i;
		format++;
	}
	va_end(arg);
	return (count);
}
```

### Explanation and justification of the main choices

**Variadic arguments with `va_list`.** `<stdarg.h>` is the only portable, standard way to read an unknown number of arguments in C. Arguments must be read **in order and exactly once** with the correct type, which fits perfectly with a left-to-right scan of the format string. Types are chosen to follow the C default argument promotions: `%c` reads an `int` (a `char` is promoted to `int` when passed through `...`), and `%x`/`%X`/`%u` read an `unsigned int`.

**Dispatch on the specifier.** A `switch`/`if` chain over a fixed, small set of specifiers is the simplest, most readable, and fastest approach here. Each conversion lives in its own function, so adding a new specifier means adding one function and one case without touching the others. A lookup table of function pointers would be more extensible for a very large set of specifiers, but it would add indirection and complexity that is not justified for nine conversions, since the arguments have different types.

**Helpers that return the number of characters printed.** `printf` must return the total printed length. Instead of computing the length of every converted value in advance (which would require extra passes over digits and strings), each helper reports what it wrote and the caller simply sums those values. This keeps the logic local, avoids duplicated length computations, and makes it impossible for the counter and the output to get out of sync.

**Recursion for number conversion.** Digits of a number are naturally produced from least to most significant (`nb % base`), but they must be printed from most to least significant. There are two classical solutions: store the digits in a temporary buffer and print it reversed, or use recursion. Recursion was chosen:

- it needs **no dynamic allocation** and no fixed-size buffer;
- the recursion depth is **bounded and small** (at most 10 levels for a 32-bit decimal, 20 for a 64-bit value, and 16 for a 64-bit hexadecimal value), so there is no stack-overflow risk;
- the code is short and easy to verify.

The same recursive scheme is reused with base 10 and base 16, so `ft_puthex` is shared by `%x`, `%X`, and `%p`: the only difference is the digit table (`0123456789abcdef` or `0123456789ABCDEF`) and the `0x` prefix added by `ft_putptr`.

**Pointers.** A pointer is converted to `unsigned long` (wide enough to hold an address on the target 64-bit platform) and printed in hexadecimal with a `0x` prefix. This is why `ft_puthex` takes an `unsigned long` rather than an `unsigned int`: a single function can serve both `%x` (32-bit values) and `%p` (64-bit addresses) without truncation.

**No buffer, no struct, no linked list.** Real implementations of `printf` often accumulate output in a buffer to reduce the number of `write` system calls. This was deliberately **not** done here:

- the subject only allows `write`, `malloc`, `free`, and the `stdarg` macros, and a buffer adds state that has to be flushed correctly on every exit path;
- not using `malloc` at all means the function **cannot leak memory** and has no allocation failure case to handle;
- the cost, a larger number of small `write` calls, is acceptable for this project, and the code stays simple, predictable, and easy to test.

For the same reason no parsing structure (for flags, width, and precision) is used: since only conversions are supported, a plain `char` specifier is enough. If flags were added, a small `struct` holding the parsed options would be the natural next step.
### Use of AI

AI (Claude) was used as a support tool for the following tasks:

- **Testing:** generating edge cases to test `ft_puthex` and `ft_putptr` (for example `0`, `NULL`, `INT_MIN`, `UINT_MAX`, `LONG_MAX`, `ULONG_MAX`).