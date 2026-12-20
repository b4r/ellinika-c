(() => {
  const root=document.documentElement, select=document.querySelector('#theme-select');
  const allowed=new Set(['system','light','dark']);
  let theme='system'; try{ theme=localStorage.getItem('ellinika-c-theme')||root.dataset.theme||'system'; }catch(_){}
  if(!allowed.has(theme)) theme='system'; root.dataset.theme=theme; if(select) select.value=theme;
  if(select) select.addEventListener('change',()=>{ const t=allowed.has(select.value)?select.value:'system'; root.dataset.theme=t; try{localStorage.setItem('ellinika-c-theme',t);}catch(_){} });
})();
