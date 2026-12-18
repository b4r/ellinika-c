" Ελληνικά-C filetype detection.
" Keep detection in Vim's canonical ftdetect path so it works during normal
" filetype startup without requiring plugin/ellinika-c.vim to be sourced first.
function! s:DetectEllinikaC() abort
  if &l:filetype ==# 'ellinika-c'
    return
  endif
  if &l:filetype !=# '' && &l:filetype !=# 'c' && &l:filetype !=# 'ellinika-c'
    return
  endif
  let l:name = expand('%:t')
  if l:name =~# '\.ellinika\.c$' || l:name =~# '\.ελληνικά\.c$'
    setlocal filetype=ellinika-c
    return
  endif
  let l:last = min([line('$'), 120])
  if l:last <= 0
    return
  endif
  for l:line in getline(1, l:last)
    let l:trim = substitute(l:line, '^\s*', '', '')
    if l:trim =~# '^#\s*include' && (stridx(l:trim, 'ellinika-c/') >= 0 || stridx(l:trim, 'ελληνικά.h') >= 0 || stridx(l:trim, 'ellinika.h') >= 0)
      setlocal filetype=ellinika-c
      return
    endif
  endfor
endfunction

augroup filetypedetect
  autocmd BufRead,BufNewFile *.ellinika.c,*.ελληνικά.c setlocal filetype=ellinika-c
  autocmd BufRead,BufNewFile,BufWritePost *.c call <SID>DetectEllinikaC()
augroup END
