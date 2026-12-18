" Ελληνικά-C is genuine C underneath, so inherit Vim's C ftplugin.
if exists('b:did_ftplugin')
  finish
endif
runtime! ftplugin/c.vim
let b:did_ftplugin = 1
let b:undo_ftplugin = get(b:, 'undo_ftplugin', '') . ' | silent! delcommand EllinikaCStandard | unlet! b:ellinika_c_standard b:ellinika_c_standard_effective | setlocal commentstring< comments< suffixesadd<' 
setlocal commentstring=//\ %s
setlocal comments=s1:/*,mb:*,ex:*/,://
setlocal suffixesadd=.c,.h

function! s:EllinikaCSetStandard(...) abort
  if a:0 == 0 || a:1 ==# ''
    echo 'Ελληνικά-C target standard: ' . get(b:, 'ellinika_c_standard_effective', get(g:, 'ellinika_c_standard', 'c23'))
    return
  endif
  let l:standard = tolower(a:1)
  if index(['knr', 'c89', 'c90', 'c95', 'c99', 'c11', 'c17', 'c23', 'c2y'], l:standard) < 0
    echoerr 'EllinikaCStandard: use knr, c89, c90, c95, c99, c11, c17, c23, or c2y'
    return
  endif
  let b:ellinika_c_standard = l:standard
  syntax clear
  unlet! b:current_syntax
  runtime! syntax/ellinika-c.vim
  echo 'Ελληνικά-C target standard: ' . l:standard
endfunction

function! s:EllinikaCStandardComplete(A, L, P) abort
  return filter(['knr', 'c89', 'c90', 'c95', 'c99', 'c11', 'c17', 'c23', 'c2y'], 'v:val =~# "^" . a:A')
endfunction

command! -buffer -nargs=? -complete=customlist,<SID>EllinikaCStandardComplete EllinikaCStandard call <SID>EllinikaCSetStandard(<f-args>)
