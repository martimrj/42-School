# Personal study guide: `ft_printf`

This guide is for studying the project in its current state. It describes the files and code as they were inspected on 27 November 2026. It is intentionally outside the project directory and does not replace or edit the repository's `README.md`.

## 1. What the project is meant to do

The project recreates the core of C's `printf` as `ft_printf`. Its main job is to read a format string, copy ordinary characters to standard output, interpret supported `%` conversions, fetch matching values from the variable argument list, print them, and return the number of characters written.

The current dispatcher in `ft_printf.c` recognizes:

| Format | Expected argument | Intended output |
|---|---|---|
| `%c` | promoted `int` | one character |
| `%s` | `char *` | string, or `(null)` for a null pointer |
| `%p` | `void *` | pointer in lowercase hexadecimal with `0x` prefix |
| `%d` | `int` | signed decimal |
| `%i` | `int` | signed decimal, same implementation as `%d` |
| `%u` | `unsigned int` | unsigned decimal |git push --force-with-lease
| `%x` | `unsigned int` | lowercase hexadecimal |
| `%X` | `unsigned int` | uppercase hexadecimal |
| `%%` | none | one literal percent sign |

This is the basic 42 subject subset. Widths, precision, flags, length modifiers, and positional parameters are not implemented.

## 2. Files and their roles

- `ft_printf.c`: public entry point, variadic argument setup, format scanning, and conversion dispatch.
- `ft_printf.h`: declarations shared between the implementation files and included system/library headers.
- `ft_printf_char.c`: writes one charagit push --force-with-leasecter.
- `ft_printf_str.c`: writes a string and handles a null string pointer.
- `ft_printf_base.c`: recursively prints a non-negative integer using a digit alphabet.
- `ft_printf_nbr.c`: prints a signed `int` by handling the sign and delegating its magnitude to the base printer.
- `ft_printf_unsigned.c`: prints an `unsigned int` in decimal using the base printer.
- `ft_printf_ptr.c`: prints a pointer with a `0x` prefix, or `(nil)` for null.
- `Makefile`: builds `libftprintf.a`; it also builds and copies the nested Libft archive.
- `Libft/`: the supporting 42 Libft implementation and its own Makefile.

## 3. C and Unix concepts used here

### `write`

`write(fd, buffer, byte_count)` asks the operating system to write bytes. File descriptor `1` is standard output. It returns the number of bytes written, or `-1` on error. A robust caller checks for both errors and short writes. Most functions here treat any negative result as failure; some check that the full requested length was written.

`write` works with bytes, not abstract Unicode characters. In the 42 environment, the expected output is generally byte-oriented ASCII, and `%c` writes the single byte represented by its `char` value.

### `size_t`, `int`, and `long`

- `size_t` is the unsigned type used for object sizes and indexes.
- `int` is used for the printf return count and ordinary signed arguments.
- `long` is used in `ft_printf_nbr` so negating `INT_MIN` is safe on the usual 32-bit `int`, 64-bit `long` Linux target. `-INT_MIN` overflows an `int`; converting to `long` first avoids that.
- `unsigned long` holds a pointer's integer representation in this implementation and is also the recursive base printer's input.

### Variadic functions and default promotions

`ft_printf(const char *fmt, ...)` has named parameters followed by `...`. The ellipsis lets callers pass a varying number and kind of values. `va_list` represents traversal state. `va_start(var, fmt)` initializes it, and `va_arg(var, type)` fetches each next argument using the type the format promises. A `char` argument is promoted to `int`, which is why `%c` retrieves an `int`. `va_end` closes the traversal. Fetching a wrong type or fetching too many values is undefined behavior.

The helper receives `va_list *` and uses `va_arg(*ap, type)`. This allows `check` to consume the original argument traversal while keeping the parsing helper separate.

## 4. `ft_printf.c` line-by-line logic

### `check(char c, va_list *ap)`

This is the format-specifier dispatcher. Each `if` compares the character after `%` to a supported conversion, retrieves the matching typed argument, and calls the printing helper.

- `'c'`: reads `int`, passes it to `ft_printf_char`.
- `'s'`: reads `char *`, passes it to `ft_printf_str`.
- `'p'`: reads `void *`, passes it to `ft_printf_ptr`.
- `'d'` or `'i'`: reads `int`, passes it to `ft_printf_nbr`.
- `'u'`: reads `unsigned int`, prints decimal using `ft_printf_base` and the digit string `0123456789`.
- `'x'`: reads `unsigned int`, prints lowercase base 16.
- `'X'`: reads `unsigned int`, prints uppercase base 16.
- `'%'`: emits `%` without fetching an argument.
- Any other specifier returns `-1`, which the caller treats as failure.

The `%u` branch does not call `ft_printf_unsigned`, even though that helper exists. That is duplication, not necessarily incorrect output; using the dedicated helper would make the division of responsibilities clearer.

### `writer(const char *format, size_t *i, va_list *va)`

This handles exactly one item from the format string.

1. If `format[*i]` is not `%`, it writes that character with `ft_printf_char`.
2. If it is `%`, it calls `check` on the next character (`format[*i + 1]`).
3. After a conversion it advances `*i` once to skip the conversion letter.
4. It advances `*i` again to move beyond the ordinary character or conversion pair.
5. It returns the number of bytes reported by the helper, or `-1` on failure.

For example, given `A%d`, the first call writes `A` and changes `i` from 0 to 1. The next call sees `%`, dispatches `d`, then skips both `%` and `d` so the loop reaches the string terminator.

### `ft_printf(const char *fmt, ...)`

1. Initializes `i` to zero and the accumulated count `total` to zero.
2. Calls `va_start(var, fmt)` to begin reading the optional arguments after `fmt`.
3. While `fmt[i]` is not the null terminator, calls `writer` for one item.
4. If a helper returns a negative value, returns `-1`.
5. Otherwise adds the helper's count to `total`.
6. At the end, calls `va_end(var)` and returns `total`.

For a successful call, the desired invariant is: after processing format bytes `[0, i)`, `total` equals the number of output bytes emitted so far. Every helper's return value must therefore match its actual output length.

### Important current edge cases in `ft_printf.c`

- A null `fmt` pointer is not checked; reading `fmt[i]` would be invalid.
- A trailing `%` is not checked before `check(format[*i + 1], ...)`; it reads the format's null terminator as an unsupported conversion and returns `-1`. That is safer than reading past the string, but the behavior is an error return rather than a defined trailing-percent policy.
- An unsupported conversion returns `-1` after any preceding output has already been written. Output cannot be rolled back.
- On a helper error, `ft_printf` returns before calling `va_end`. It is good practice to call `va_end` on every exit path after `va_start`.
- This is not a full libc `printf` parser. A sequence such as `%05d` is interpreted as `%0` (unsupported) rather than width 5.

## 5. Printing helpers

### `ft_printf_char` in `ft_printf_char.c`

It calls `write(1, &c, 1)`. If `write` returns `-1`, it returns `-1`; otherwise it returns `1`. Since it requests exactly one byte, any non-error successful return must be one byte. A stricter check can explicitly test `!= 1`.

Used by ordinary format characters, `%c`, and `%%`.

### `ft_printf_str` in `ft_printf_str.c`

It accepts `char *s` and stores `write`'s return in `written`.

- If `s` is null, it writes six bytes, `(null)`, to standard output. On error it returns `-1`; otherwise it returns the number reported by `write`.
- Otherwise it obtains the string's length with Libft's `ft_strlen(s)`, writes that many bytes, returns `-1` if `write` failed, or returns the number written.

A string's length excludes its null terminator. The current code only checks for a negative result, not a short positive write. On a normal terminal or regular file, small writes usually complete, but the system call API does not promise that every write writes the entire requested count.

### `ft_printf_base` in `ft_printf_base.c`

This is the shared integer conversion routine.

`string_length` walks `str` until its null terminator and returns how many digit characters it contains. This is the base. For example, `0123456789` has base 10 and `0123456789abcdef` has base 16.

The recursive algorithm in `ft_printf_base(nb, digits)` is:

1. Count `base = strlen(digits)`. If it is less than 2, return `-1` because a positional base needs at least two distinct digit positions to make progress.
2. If `nb >= base`, recursively print the more significant part `nb / base`.
3. Select the least significant digit at index `nb % base` and write exactly that byte.
4. Return the number printed by the recursive call plus one.

Example: decimal `507` with base 10:

- `507 / 10` is `50`, remainder `7`.
- `50 / 10` is `5`, remainder `0`.
- `5 < 10`, so recursion stops and emits digit `5`.
- Unwinding emits `0`, then `7`, producing `507` in the right order.

Zero is handled naturally: `0 >= base` is false and `digits[0]` is emitted, producing `0`.

The code checks that each single-byte `write` returns exactly `1`. It does not check `digits` for null before measuring it, and a zero-length or one-character digit alphabet returns `-1`.

### `ft_printf_nbr` in `ft_printf_nbr.c`

This prints a signed `int` in decimal.

1. Copy `nbr` to a `long n` before any sign operation.
2. If negative, print `-`; if that fails return `-1`.
3. Set `n = -n`, now safe for `INT_MIN` on the target because `n` is wider than `int`.
4. Print the magnitude using `ft_printf_base` and decimal digits.
5. If base printing fails return `-1`; otherwise return digit count plus one if a minus sign was printed.

Examples:

- `42` -> magnitude `42`, output `42`, return `2`.
- `-42` -> sign then magnitude, output `-42`, return `3`.
- `INT_MIN` -> long magnitude `2147483648` on the common 32-bit-int target, printed without signed-int overflow.

### `ft_printf_unsigned` in `ft_printf_unsigned.c`

This is a thin wrapper around `ft_printf_base(nbr, "0123456789")`. Since `nbr` is unsigned, it prints the entire `unsigned int` range as decimal without a minus sign. Currently `ft_printf.c` bypasses this helper and makes the same base call itself.

### `ft_printf_ptr` in `ft_printf_ptr.c`

- If `ptr` is null, it delegates to `ft_printf_str("(nil)")`, producing five characters.
- Otherwise it writes `0x`, checks that both prefix bytes were written, casts the pointer to `unsigned long`, and prints it with lowercase base-16 digits.
- The reported count is the hexadecimal digit count plus the two prefix bytes.

Pointer textual representation for null pointers is implementation-dependent in general. This project chooses `(nil)`; some implementations use `0x0`. The cast to `unsigned long` is appropriate for the specified 64-bit Linux target, where `unsigned long` can hold a pointer. `uintptr_t`, when available and desired, is the dedicated unsigned integer type for representing pointer values.

## 6. Header: `ft_printf.h`

The include guard `FT_PRINTF_H` prevents the header declarations from being processed repeatedly in one translation unit.

- `<stdarg.h>` declares variadic-list tools such as `va_list`, `va_start`, `va_arg`, and `va_end`.
- `<stddef.h>` provides `size_t`.
- `<unistd.h>` declares `write` and `ssize_t` on the expected Unix/POSIX platform.
- `"Libft/libft.h"` declares `ft_strlen` and the rest of Libft.

The function prototypes let every `.c` file compile with type checking even when a function is implemented in a different translation unit. Keep each declaration's argument and return types identical to its definition. In the current tree, `ft_printf_str` is declared as taking `char *`, matching its current implementation.

## 7. Makefile, step by step

The current root Makefile defines:

- `NAME`: final static archive name, `libftprintf.a`.
- `CC`: C compiler, `cc`.
- `CFLAGS`: warning flags `-Wall -Wextra -Werror` and include path `-I.`.
- `AR`: archive tool command `ar rcs`.
- `RM`: `rm -f` for cleanup.
- `LIBFT_DIR` and `LIBFT`: nested Libft directory and expected archive path.
- `SRCS`: the seven printf `.c` translation units.
- `OBJS`: same filenames with `.o` suffix, generated by Make's substitution reference `$(SRCS:.c=.o)`.

Targets:

- `all: $(NAME)` asks Make to build the archive by default.
- `$(NAME): $(OBJS)` says the archive depends on all object files. Its recipe runs `make -C Libft`, copies `Libft/libft.a` to `libftprintf.a`, then adds the printf object files to that archive with `ar rcs`.
- `%.o: %.c ft_printf.h` is a pattern rule: compile each `.c` into a same-named `.o`, and rebuild when the header changes.
- `clean` removes this project's object files and invokes Libft's `clean`.
- `fclean` also removes `libftprintf.a` and asks Libft to remove its archive.
- `re` performs a full clean and rebuild.
- `.PHONY` marks command targets that do not represent real files.

### Build caveat in this Makefile

The rule copies `libft.a` to `libftprintf.a` and then appends the printf objects. Repeatedly invoking `ar rcs` on an existing archive updates/replaces matching members but can leave unrelated archive members; `fclean` removes it before a clean rebuild. A simpler archive construction can pass the printf objects directly to `ar` and link the required Libft objects into the same archive if the subject permits. The current sources use `ft_strlen`, so Libft's implementation must be present at final link time. Copying the complete archive and adding objects is one way this Makefile tries to achieve that.

The Makefile's `CFLAGS` do not include `-I Libft`, but the header includes `Libft/libft.h` by a path relative to `ft_printf.h`, so compilation from the repository root can still resolve that include.

## 8. What happens for a sample call

Call:

```c
int result = ft_printf("Hi %s: %d!", "Ada", -7);
```

Trace:

1. `fmt` points at `Hi %s: %d!`; `va_start` makes `var` point to the first optional argument.
2. `writer` emits `H`, count 1.
3. `writer` emits `i`, count 1; accumulated count 2.
4. It emits the space; count 3.
5. It sees `%s`; `check` fetches the first optional argument as `char *` (`"Ada"`) and calls `ft_printf_str`, which emits three bytes. Total 6.
6. It emits `:`, then a space. Total 8.
7. It sees `%d`; `check` fetches the next argument as `int` (`-7`). `ft_printf_nbr` emits `-`, then `7`, and returns 2. Total 10.
8. It emits `!`. Total 11.
9. The loop reaches `\0`, `va_end` runs, and `ft_printf` returns 11.

The final visible text is `Hi Ada: -7!`.

## 9. Libft dependency inventory

The root printf files currently use `ft_strlen` from Libft. The nested `Libft` directory contains a full collection of common 42 helper functions. Their roles are summarized here to make the whole project easier to navigate.

### Character classification and conversion

- `ft_isalpha(int c)`: tests whether `c` is an ASCII letter.
- `ft_isdigit(int c)`: tests whether `c` is an ASCII decimal digit.
- `ft_isalnum(int c)`: combines alphabetic and digit tests.
- `ft_isascii(int c)`: tests whether the value is in the 7-bit ASCII range.
- `ft_isprint(int c)`: tests printable ASCII values, including space.
- `ft_tolower(int c)`: converts uppercase ASCII to lowercase; otherwise preserves the value.
- `ft_toupper(int c)`: converts lowercase ASCII to uppercase; otherwise preserves the value.

### String functions

- `ft_strlen(const char *s)`: counts bytes before the null terminator; used by `ft_printf_str`.
- `ft_strchr(const char *s, int c)`: returns a pointer to the first matching byte, including the terminator when searching for `\0`.
- `ft_strrchr(const char *s, int c)`: returns the last matching byte, including the terminator for `\0`.
- `ft_strncmp(s1, s2, n)`: compares at most `n` bytes and returns the sign of the first difference.
- `ft_strnstr(big, little, len)`: searches for `little` within the first `len` bytes of `big`.
- `ft_strdup(s)`: allocates and copies a null-terminated string.
- `ft_strlcpy(dst, src, size)`: copies into a bounded destination and returns the full source length.
- `ft_strlcat(dst, src, size)`: appends within a bounded destination and returns the length it tried to create.
- `ft_substr(s, start, len)`: allocates a substring beginning at `start`, limited to `len` bytes.
- `ft_strjoin(s1, s2)`: allocates the concatenation of two strings.
- `ft_strtrim(s1, set)`: allocates a copy with any leading/trailing bytes in `set` removed.
- `ft_split(s, c)`: allocates an array of strings by splitting on separator `c`.
- `ft_itoa(n)`: allocates a decimal string for an integer.
- `ft_strmapi(s, f)`: allocates a transformed copy, calling `f(index, character)` for every byte.
- `ft_striteri(s, f)`: modifies each byte in place by calling `f(index, address)`.

### Memory functions

- `ft_memset(s, c, n)`: fills `n` bytes with byte value `c`.
- `ft_bzero(s, n)`: sets `n` bytes to zero.
- `ft_memcpy(dst, src, n)`: copies `n` bytes; ranges must not overlap.
- `ft_memmove(dst, src, n)`: copies `n` bytes safely even when ranges overlap.
- `ft_memchr(s, c, n)`: searches the first `n` bytes for byte value `c`.
- `ft_memcmp(s1, s2, n)`: compares the first `n` bytes as unsigned bytes.
- `ft_calloc(nmemb, size)`: allocates an array and zeroes it, with overflow-aware sizing expected of a robust implementation.

### File-descriptor output helpers

- `ft_putchar_fd(c, fd)`: writes one character to the given file descriptor.
- `ft_putstr_fd(s, fd)`: writes a string to the given descriptor.
- `ft_putendl_fd(s, fd)`: writes a string followed by newline.
- `ft_putnbr_fd(n, fd)`: writes a signed decimal integer to the descriptor.

### Linked-list functions

The `t_list` node in `libft.h` contains `void *content` and a pointer to the next node. The list stores generic payloads; the list functions do not know the payload type.

- `ft_lstnew(content)`: allocates one node.
- `ft_lstadd_front(lst, new)`: prepends a node.
- `ft_lstsize(lst)`: counts nodes.
- `ft_lstlast(lst)`: returns the final node or null for an empty list.
- `ft_lstadd_back(lst, new)`: appends a node.
- `ft_lstdelone(lst, del)`: calls `del` on content then frees one node.
- `ft_lstclear(lst, del)`: deletes every node and resets the list pointer.
- `ft_lstiter(lst, f)`: calls `f` once for each content pointer.
- `ft_lstmap(lst, f, del)`: creates a transformed list; `del` is used for cleanup if construction fails.

`libft.h` declares these interfaces and includes standard types. `Libft/Makefile` compiles its `.c` files into `libft.a` using `-Wall -Wextra -Werror`.

## 10. Static libraries and linking

Each `.c` file is compiled separately into an object file (`.o`). An object file contains machine code plus unresolved references to functions implemented elsewhere. `ar rcs` packs object files into a static archive (`.a`). When a program links with `libftprintf.a`, the linker extracts needed object members and resolves calls such as `ft_printf` -> `ft_printf_str` -> `ft_strlen`.

A typical client build from the root is:

```sh
cc main.c -L. -lftprintf -o demo
```

Library ordering matters with many Unix linkers: object files that reference symbols should appear before the libraries that define them. The command above places `main.c` before `-lftprintf`, which is the expected order.

## 11. Error handling and return values

The intended convention throughout the helpers is:

- return the number of bytes written on success;
- return `-1` when `write` fails or a conversion cannot be handled.

`ft_printf` sums helper return values so that it can report total output length, matching the broad `printf` contract. Always propagate errors immediately: adding `-1` into the count would corrupt the result. The current dispatcher and writer propagate negative results, and `ft_printf_nbr`, `ft_printf_base`, and `ft_printf_ptr` also check delegated helper results.

A subtle limitation: if a sequence of writes partly succeeds and a later write fails, the function returns `-1` but earlier bytes remain on stdout. This is normal for streaming output.

## 12. Study checklist and questions to test yourself

1. Why must `%c` retrieve an `int` from `va_arg` even if the caller supplied a `char`?
2. Why does `%p` need both the `0x` prefix and a base-16 digit conversion?
3. Why is `ft_printf_nbr`'s intermediate value a `long`?
4. Why does recursion emit `nb / base` before `nb % base`?
5. What count should `ft_printf("%%")` return?
6. What should `ft_printf("%s", NULL)` print and return in this implementation?
7. Why must a successful helper return the number of bytes it really wrote?
8. What goes wrong if `%d` is paired with an `unsigned int` in `va_arg`?
9. Why does the build need Libft even though most printf helpers are self-contained?
10. Which cleanup target removes just `.o` files, and which also removes `.a` files?

## 13. Scope and limitations

This guide explains the source and build files present in the project at inspection time. It does not claim the implementation passes a particular evaluator. Differences from the system `printf` include unsupported flags/widths/precision/length modifiers, the chosen null pointer spelling, incomplete handling of `write` short writes in the string helper, and missing null-format and `va_end` cleanup paths. The root Makefile also copies a Libft archive before adding printf objects, so a clean build sequence matters.
