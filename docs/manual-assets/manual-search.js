(() => {
const input=document.querySelector('#manual-query'), list=document.querySelector('#manual-results'), count=document.querySelector('#search-count');if(!input||!list)return;
const lang=document.documentElement.lang, norm=s=>String(s||'').toLowerCase().normalize('NFD').replace(/[\u0300-\u036f]/g,'').replace(/ς/g,'σ');
const rows=window.ELLINIKA_SEARCH_INDEX||[];
function render(){const q=norm(input.value.trim());list.replaceChildren();if(!q){count.textContent='';return;}
const ranked=rows.map(r=>{const names=[r.c,r.greek,...r.aliases].map(norm), text=norm([r.summary,r.summary_en,r.header,r.category,r.standard].join(' '));return [names.some(n=>n===q)?100:names.some(n=>n.startsWith(q))?80:names.some(n=>n.includes(q))?60:text.includes(q)?20:0,r];}).filter(([s])=>s).sort((a,b)=>b[0]-a[0]||a[1].c.localeCompare(b[1].c));
count.textContent=lang==='el'?`${ranked.length} αποτελέσματα (έως 200 εμφανίζονται)`:`${ranked.length} results (up to 200 shown)`;
for(const [,r] of ranked.slice(0,200)){
  const li=document.createElement('li'), a=document.createElement('a');
  a.href=r.url;
  a.textContent=r.c;
  const full=document.createElement('code');
  full.className='alias';
  full.textContent=r.greek;
  li.append(a,full);
  if(r.short){
    const tag=document.createElement('span'), name=document.createElement('code');
    tag.className='short-form';
    name.textContent=r.short;
    tag.append(lang==='el'?'Σύντομα ':'Short ',name);
    li.append(tag);
  }
  const definition=document.createElement('div');
  definition.className='definition';
  definition.textContent=lang==='el'?r.summary:r.summary_en;
  li.append(definition);
  list.append(li);
}}
input.value=new URLSearchParams(location.search).get('q')||'';input.addEventListener('input',render);render();
})();
