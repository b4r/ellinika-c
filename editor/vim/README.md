# Ελληνικά-C Vim / Neovim support

Generated from the same `docs/catalog.json` that drives the Ελληνικά-C reference.
This package contains 3,350 usable Greek aliases and deliberately reuses
Vim's normal C syntax/indentation before layering Greek vocabulary on top.

## Install with Ελληνικά-C

For Vim:

```sh
ellinika-c editor vim ~/.vim
```

For Neovim (the config directory is part of its runtimepath):

```sh
ellinika-c editor nvim ~/.config/nvim
```

You may export somewhere else first and inspect the files before installing:

```sh
ellinika-c editor vim ./ellinika-c-vim
```

## Test the installed editor runtime

```sh
ellinika-c editor test all
ellinika-c editor test vim
ellinika-c editor test nvim
```

`all` runs each editor that is installed and prints missing editors as `SKIP`.
An explicitly requested missing editor is an error; Ελληνικά-C never turns absence
into a compatibility claim.

## Detection

Files named `*.ellinika.c` or `*.ελληνικά.c` are unambiguous Ελληνικά-C files.
Ordinary `*.c` files are also detected when the first 120 lines contain the
Ελληνικά-C umbrella include, such as:

```c
#include <ellinika-c/ελληνικά.h>
```

Manual activation always works:

```vim
:setfiletype ellinika-c
```

The plugin does not hard-code colors. It links semantic groups to your active
colorscheme's standard `Statement`, `Type`, `Function`, `Constant`, `Operator`,
`Macro`, and `Identifier` groups.  Deprecated names link to `WarningMsg` and a
name unavailable or removed names link to `Error`; the colorscheme still
chooses the actual colors.

## C edition-aware lifecycle highlighting

The default editor target is C23.  Set a global default in vimrc:

```vim
let g:ellinika_c_standard = 'c17'
```

or switch only the current buffer and immediately refresh its syntax:

```vim
:EllinikaCStandard knr
:EllinikaCStandard c89
:EllinikaCStandard c90
:EllinikaCStandard c95
:EllinikaCStandard c99
:EllinikaCStandard c11
:EllinikaCStandard c17
:EllinikaCStandard c23
:EllinikaCStandard c2y
```

For example, `αρχική_τιμή_ατομικού` (`ATOMIC_VAR_INIT`) is ordinary in C11,
deprecated in C17, and removed in C23.  The syntax layer reflects that lifecycle
without changing compilation semantics.
