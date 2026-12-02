# 42 School — Common Core

My projects from the **42 Lisboa** Common Core, written in C and following the 42 Norm.

![Language](https://img.shields.io/badge/language-C-blue)
![School](https://img.shields.io/badge/school-42%20Lisboa-black)

## Projects

| Milestone | Project | Description | Status |
|:---:|---|---|:---:|
| 0 | [**Libft**](Milestone0/Libft) | My own C library: libc re-implementations, string helpers and a linked-list API. | ✅ |
| 1 | [**ft_printf**](Milestone1/ft_printf) | A re-implementation of `printf` handling `%c %s %p %d %i %u %x %X %%`. | ✅ |

Each project has its own README with a detailed explanation, build instructions and usage examples.

## Repository structure

```
42-School/
├── Milestone0/
│   └── Libft/              # libft.a — 43 functions + libft.h
├── Milestone1/
│   └── ft_printf/          # libftprintf.a
│       ├── ft_printf.c     # parser and dispatcher
│       ├── src/            # one file per conversion type
│       └── Libft/          # copy of Libft (required for submission)
└── Study/
    └── ft_printf-study-guide.md   # personal notes for evaluations
```

## Building

Every project has a standard 42 `Makefile`:

```bash
cd Milestone1/ft_printf
make        # build the library
make clean  # remove object files
make fclean # remove object files and the library
make re     # rebuild from scratch
```

All code is compiled with `cc -Wall -Wextra -Werror`.

## Study notes

The [`Study/`](Study) folder has my own guides for preparing evaluations:

- [ft_printf study guide](Study/ft_printf-study-guide.md)
