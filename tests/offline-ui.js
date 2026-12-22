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
  getAttribute(key) { return this[key]; }
  setAttribute(key,value) { this[key] = value; }
  removeAttribute(key) { delete this[key]; }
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
  const cpp = index.filter(row => row.category_key === 'cpp');
  const catalog = JSON.parse(fs.readFileSync(path.resolve(site, '../catalog.json'), 'utf8'));
  const nums = index.filter(row => row.category_key === 'numbers');
  assert.equal(cpp.length, catalog.cpp.entries.length + Object.keys(catalog.cpp.shared).length + 1);
  assert.equal(nums.length, catalog.literals.length);
  const methods = index.filter(row => row.category_key === 'cpp-member');
  assert.equal(methods.length, catalog.cpp.members.length);
  for (const m of catalog.cpp.members) {
    const row = methods.find(entry => entry.c === '.' + m.c);
    assert.equal(row.standard, catalog.cpp.member_examples[m.example_id].standard);
  }
  const headers = index.filter(row => row.category_key === 'cpp-header');
  assert.equal(headers.length, 107);
  assert.equal(index.length - cpp.length - nums.length - headers.length - methods.length - 1, JSON.parse(read('manual-coverage.json'))[lang].entries);
  for (const row of index) {
    if (['cpp-member','cpp-reserved'].includes(row.category_key)) {
      const [page, anchor] = row.url.split('#');
      assert.ok(read(lang + '/' + page).includes('id="' + anchor + '"'));
      continue;
    }
    if (row.category_key === 'cpp-header') {
      assert.equal(row.url, 'cpp-headers/' + row.header + '.html');
      const html = read(lang + '/' + row.url);
      assert.ok(html.includes('id="practice"') && html.includes('id="example"'));
      continue;
    }
    if (['cpp', 'numbers'].includes(row.category_key)) {
      const [page, anchor] = row.url.split('#');
      if (row.category_key === 'cpp' && row.header) {
        assert.equal(page, 'cpp/' + row.c.slice(5).replaceAll('::','-') + '.html');
        const html = read(lang + '/' + page);
        for (const prefix of ['τυπ', 'τυπική_βιβλιοθήκη']) {
          for (const name of [row.greek, row.short]) {
            assert.ok(row.aliases.includes(prefix + '::' + name));
            assert.ok(html.includes('>' + prefix + '::' + name + '</code>'));
          }
        }
        continue;
      }
      if (row.category_key === 'cpp' && row.c !== 'std') {
        assert.ok(page.startsWith('cpp/lang-'));
        const html = read(lang + '/' + page);
        assert.ok(html.includes('id="example"') && html.includes('>' + row.greek + '</code>'));
        continue;
      }
      assert.equal(page, row.category_key + '.html');
      assert.ok(read(lang + '/' + page).includes('id="' + anchor + '"'));
      continue;
    }
    const target = path.resolve(site, lang, row.url);
    assert.ok(target.startsWith(path.join(site, lang, 'reference') + path.sep));
    assert.ok(fs.existsSync(target), row.url);
  }
  const destination = lang === 'en' ? '../el/search.html' : '../en/search.html';
  const alternate = document.querySelector('#language-switch');
  alternate.href = destination;
  const section = new Element();
  section.href = '#examples';
  document.querySelectorAll = () => [section];
  const events = {};
  context.window.addEventListener = (name, fn) => { events[name] = fn; };
  context.location.hash = '';
  run('manual-search.js');
  run('manual-navigation.js');
  assert.equal(alternate.href, destination+'?q=printf');
  const input = elements['#manual-query'];
  const results = elements['#manual-results'];
  assert.equal(results.children[0].children[0].textContent, 'printf');
  for (const [q,symbol] of [['ΕΜΦΑΝΙΣΕ','printf'],['διάν','std::vector'],['τυπ::διάν','std::vector'],['<filesystem>','<filesystem>'],['push_back','.push_back'],['τυπ::διαδρ_αρχ','std::filesystem::path'],['τυπ::ροή_εξόδου','std::cout'],['τυπική_βιβλιοθήκη::έξ_κ','std::cout'],['τυπ::ουρά','std::queue'],['τυπ','std'],['β16','0x0ab3'],['DD','1.0DD'],['Δ64','1.0DD'],['δυαδικό','0b101010'],['πρότυπο','template'],['std::cout','std::cout'],['δεσμευσε','malloc'],['wcsnlen','wcsnlen'],['ΡΙΖΑ_Δ','dsqrt'],['αποκ_ε','truncl'],['ημ','sin'],['ΕΑΚ_ΜΕΓ','WINT_MAX'],['ακ','int'],['εακ','wint_t'],['αακ32','uint32_t']]) {
    input.value = q;
    input.events.input();
    const link = results.children[0].children[0];
    assert.equal(link.textContent, symbol);
    assert.equal(link.href, index.find(r => r.c === symbol).url);
    assert.equal(alternate.href, destination+'?'+new URLSearchParams({q}));
    for (const part of results.children[0].children.at(-1).children) {
      assert.ok(!(typeof part === 'string' && part.includes(String.fromCharCode(96))));
    }
  }
  for (const row of cpp.filter(row => row.header)) {
    for (const alias of row.aliases.filter(name => name.includes('::'))) {
      input.value = alias;
      input.events.input();
      assert.equal(results.children[0].children[0].href, row.url, alias);
    }
  }
  for (const name of ['auto','αυτόματος','decltype','!']) {
    input.value = 'c++ ' + name;
    input.events.input();
    assert.ok(results.children[0].children[0].href.startsWith('cpp/lang-'), name);
  }
  const course = read(lang + '/learn.html');
  for (const [q,id] of [
    ['xor','bitwise'], ['μπιτ','bitwise'], ['#include','first'], ['%d','values'], ['++','updates'], ['--','updates'],
    ['ΑΥΞΗΣΗ','updates'], ['modulus','remainder'], ['%','remainder'], ['cast','division'],
    ['while','conditions'], ['+=','flow'], ['κατα τιμη','by-value'], ['&','pointers'],
    ['*p','pointers'], ['ΔΕΙΚΤΗΣ','pointers'], ['references','functions'],
    ['sizeof','arrays'], ['p[i]','array-parameters'], ['!p','memory'],
    ['strlen','strings'], ['->','structures'], ['&end','errors']
  ]) {
    input.value = q;
    input.events.input();
    const lesson = results.children.map(item => item.children[0]).find(a => a.href === 'learn.html#'+id);
    assert.ok(lesson, q);
    assert.ok(course.includes('<section id="'+id+'"><h2>') && course.includes(lesson.textContent+'</h2>'), q);
  }
  for (const q of ['δυφ_αή_α', 'κατά_μπιτ_αποκλειστικό_ή_ανάθεση', 'κατά_bit_αποκλειστικό_ή_ανάθεση', '^=']) {
    input.value = q;
    input.events.input();
    assert.equal(results.children[0].children[0].href,'reference/bitwise-xor-assign.html');
  }
  input.value = 'remainder';
  input.events.input();
  assert.equal(results.children[0].children[0].href,'reference/remainder.html');
  input.value = 'a';
  input.events.input();
  assert.equal(results.children.length, 200);
  input.value = '';
  input.events.input();
  assert.equal(results.children.length, 0);
  assert.equal(alternate.href, destination);
  context.location.search = '';
  context.location.hash = '#examples';
  events.hashchange();
  assert.equal(alternate.href, destination+'#examples');
  assert.equal(section['aria-current'], 'location');
  context.location.hash = '#notes';
  events.hashchange();
  assert.equal(alternate.href, destination+'#notes');
  assert.equal(section['aria-current'], undefined);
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

{
  const panel = new Element(), prefix = new Element(), spelling = new Element();
  const labels = {'.cpp-choices': panel, '#cpp-prefix': prefix, '#cpp-spelling': spelling};
  const scope = new Element(), stream = new Element(), vector = new Element();
  stream.dataset = {short:'έξ_κ', long:'ροή_εξόδου'};
  vector.dataset = {short:'διάν', long:'διάνυσμα'};
  const tokens = {'[data-prefix]':[scope], '[data-short][data-long]':[stream, vector]};
  const document = {querySelector:s => labels[s], querySelectorAll:s => tokens[s]};
  prefix.value = 'τυπ';
  spelling.value = 'short';
  vm.runInNewContext(read('manual-cpp.js'), {document});
  assert.equal(panel.hidden, false);
  for (const ns of ['τυπική_βιβλιοθήκη','τυπ']) {
    prefix.value = ns;
    prefix.events.change();
    assert.equal(scope.textContent, ns);
    for (const form of ['short','long']) {
      spelling.value = form;
      spelling.events.change();
      for (const elem of [stream,vector]) assert.equal(elem.textContent, elem.dataset[form]);
    }
  }
  console.log('PASS  C++ namespace and library spelling controls');
}
