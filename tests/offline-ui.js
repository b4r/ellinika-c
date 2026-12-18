// Exercise the shipped JavaScript offline with minimal document fixtures.
// This checks behaviour and data paths. It does not render a browser layout.
'use strict';
const fs = require('node:fs');
const path = require('node:path');
const vm = require('node:vm');
const assert = require('node:assert/strict');
const site = path.resolve(__dirname, '../docs/site');
const read = file => fs.readFileSync(path.join(site, file), 'utf8');
class Element {
  constructor() { this.children = []; this.events = {}; this.dataset = {}; }
  append(...items) { this.children.push(...items); }
  replaceChildren(...items) { this.children = items; }
  addEventListener(name, callback) { this.events[name] = callback; }
}
for (const lang of ['en', 'el']) {
  const elements = {};
  const root = new Element();
  root.lang = lang;
  const document = {
    documentElement: root, body: {dataset: {docTarget: 'malloc'}},
    querySelector: key => elements[key] ??= new Element(),
    createElement: () => new Element()
  };
  const values = new Map();
  const context = vm.createContext({
    document, window: {}, URLSearchParams, location: {search: '?q=printf'},
    localStorage: {getItem: k => values.get(k), setItem: (k,v) => values.set(k,v)}
  });
  const run = name => vm.runInContext(read(name), context, {filename: name});
  run('search-index.js');
  const index = context.window.ELLINIKA_SEARCH_INDEX;
  assert.equal(index.length, JSON.parse(read('manual-coverage.json'))[lang].entries);
  for (const row of index) {
    const target = path.resolve(site, lang, row.url);
    assert.ok(target.startsWith(path.join(site, lang, 'reference') + path.sep));
    assert.ok(fs.existsSync(target), row.url);
  }
  run('manual-search.js');
  const input = elements['#manual-query'];
  const results = elements['#manual-results'];
  assert.equal(results.children[0].children[0].textContent, 'printf');
  for (const [q,symbol] of [['ΕΜΦΑΝΙΣΕ','printf'],['δεσμευσε','malloc'],['wcsnlen','wcsnlen'],['ΡΙΖΑ_Δ','dsqrt'],['αποκ_ε','truncl'],['ημ','sin']]) {
    input.value = q;
    input.events.input();
    const link = results.children[0].children[0];
    assert.equal(link.textContent, symbol);
    assert.equal(link.href, index.find(r => r.c === symbol).url);
  }
  input.value = 'a';
  input.events.input();
  assert.equal(results.children.length, 200);
  input.value = '';
  input.events.input();
  assert.equal(results.children.length, 0);
  run('theme.js');
  const theme = elements['#theme-select'];
  for (const choice of ['dark','light','system','invalid']) {
    theme.value = choice;
    theme.events.change();
    const wanted = choice === 'invalid' ? 'system' : choice;
    assert.equal(root.dataset.theme,wanted);
    assert.equal(values.get('ellinika-c-theme'),wanted);
  }
  context.window.ELLINIKA_DOC_PACKS = [
    {target:'malloc', language:lang, entries:[{text:'<b>literal</b>'}]},
    {target:'free', language:lang, entries:[{text:'wrong target'}]},
    {target:'malloc', language:lang === 'el' ? 'en':'el', entries:[{text:'wrong language'}]}
  ];
  run('manual-community.js');
  const notes = elements['#community-notes'].children;
  assert.equal(notes.length, 2);
  assert.equal(notes[1].children.at(-1).textContent, '<b>literal</b>');
}
console.log('PASS  offline search, language routing, themes and community filtering (Node fixtures)');
