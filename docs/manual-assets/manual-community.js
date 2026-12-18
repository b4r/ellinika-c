(() => {
const box=document.querySelector('#community-notes'),target=document.body.dataset.docTarget,lang=document.documentElement.lang;
if(!box||!target)return;
const packs=(Array.isArray(window.ELLINIKA_DOC_PACKS)?window.ELLINIKA_DOC_PACKS:[]).filter(p=>p&&p.target===target&&p.language===lang&&Array.isArray(p.entries));
function element(tag,text,cls){const node=document.createElement(tag);node.textContent=text;if(cls)node.className=cls;return node;}
let notes=[];
for(const p of packs)for(const e of p.entries){if(!e||!e.text)continue;const article=element('article','','community-note');article.append(element('p',[p._ellinika_layer,p.source,p.revision,p._ellinika_authenticity,p._ellinika_sha256,e.author].filter(Boolean).join(' · '),'community-meta'));if(e.title)article.append(element('h3',e.title));article.append(element('p',e.text));if(e.code)article.append(element('pre',e.code));if(e.output)article.append(element('pre',e.output));notes.push(article);}
if(notes.length)box.replaceChildren(element('p',lang==='el'?'Εξωτερικές σημειώσεις· δεν αντικαθιστούν την επίσημη τεκμηρίωση.':'External notes; they do not replace the canonical documentation.'),...notes);
})();
