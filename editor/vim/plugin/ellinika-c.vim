" Ελληνικά-C fallback detection for Vim setups with filetype detection disabled.
" The canonical detector lives in ftdetect/ellinika-c.vim. This plugin mirrors
" the content check so a normal plugin-enabled Vim can still recognize existing
" .c files even when `filetype off` is present in the editor configuration.
if exists('g:loaded_ellinika_c_plugin')
  finish
endif
let g:loaded_ellinika_c_plugin = 1

function! s:DetectEllinikaCPluginFallback() abort
  if &l:filetype ==# 'ellinika-c'
    return
  endif
  if &l:filetype !=# '' && &l:filetype !=# 'c'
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

augroup ellinika_c_plugin_detect
  autocmd!
  autocmd BufReadPost,BufNewFile,BufWritePost *.c call <SID>DetectEllinikaCPluginFallback()
augroup END
