" Ελληνικά-C keeps C grammar and therefore reuses Vim's C indentation.
if exists('b:did_indent')
  finish
endif
runtime! indent/c.vim
let b:did_indent = 1
