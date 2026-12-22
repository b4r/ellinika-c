(() => {
  const input = document.querySelector('#manual-query');
  const list = document.querySelector('#manual-results');
  const count = document.querySelector('#search-count');
  if (!input || !list) return;
  const greek = document.documentElement.lang === 'el';
  const norm = s => String(s || '').toLowerCase().normalize('NFD')
    .replace(/[\u0300-\u036f]/g, '').replace(/ς/g, 'σ');
  // Lessons complement the symbol index. Keep exact library names first
  // (notably the floating-point function remainder and the integer operator %).
  const lessons = [
    ['first', 'Your first program', 'Το πρώτο πρόγραμμα', ['#include', 'main', 'κύρια', 'return', 'επέστρεψε']],
    ['values', 'Variables and expressions', 'Μεταβλητές και εκφράσεις', ['variable', 'μεταβλητή', '%d', 'initialization', 'αρχικοποίηση', '*']],
    ['bitwise', 'Bitwise operators', 'Τελεστές κατά μπιτ', ['xor', 'xor_eq', '^=', '^', 'bit', 'bits', 'μπιτ', 'δυφ', 'αποκλειστικό ή']],
    ['updates', 'Increment and decrement', 'Αύξηση και μείωση κατά ένα', ['++', '--', '++i', 'i++', '--i', 'i--', 'prefix', 'postfix', 'increments', 'decrements', '-=']],
    ['remainder', 'Integer division and remainder', 'Ακέραια διαίρεση και υπόλοιπο', ['/', '%', 'modulus', 'modulo', 'mod', 'πηλίκο', 'even', 'odd', 'άρτιος', 'περιττός']],
    ['division', 'When division loses the fraction', 'Πότε χάνεται το κλασματικό μέρος', ['cast', 'conversion', 'μετατροπή', 'double', 'διπλός', '%.1f']],
    ['conditions', 'Conditions and a countdown', 'Συνθήκες και αντίστροφη μέτρηση', ['if', 'αν', 'else', 'αλλιώς', 'while', 'όσο', '==', '!=', '<', '>', '<=', '>=']],
    ['flow', 'Selection and iteration', 'Επιλογή και επανάληψη', ['for', 'για', 'loop', 'βρόχος', '=', '+=', 'assignment', 'ανάθεση']],
    ['by-value', 'Functions and copies', 'Συναρτήσεις και αντίγραφα', ['by value', 'pass by value', 'κατά τιμή', 'parameter', 'παράμετρος']],
    ['pointers', 'Addresses and pointers', 'Διευθύνσεις και δείκτες', ['&', '*', '&n', '*p', 'int *', 'address', 'διεύθυνση', 'δείκτης', 'dereference', 'dereferencing', 'αποαναφορά']],
    ['functions', 'Changing a caller’s variable', 'Αλλαγή μεταβλητής μέσω δείκτη', ['reference', 'references', 'pass by reference', 'by reference', 'αναφορά', 'με αναφορά', '++*p', '*p++', '(*p)++']],
    ['arrays', 'Arrays and bounds', 'Πίνακες και όρια', ['array', 'πίνακας', '[]', 'sizeof', 'μέγεθος', '%zu']],
    ['array-parameters', 'Passing an array and its length', 'Πέρασμα πίνακα και πλήθους στοιχείων', ['pointer arithmetic', 'αριθμητική δεικτών', 'const', 'size_t', 'p[i]']],
    ['memory', 'Allocating and releasing memory', 'Δέσμευση και αποδέσμευση μνήμης', ['malloc', 'free', 'NULL', 'ουδέν', '!', '!p', 'sizeof *p']],
    ['strings', 'Characters, strings and bytes', 'Χαρακτήρες, συμβολοσειρές και byte', ['strlen', 'string', 'συμβολοσειρά', '\\0', 'char']],
    ['structures', 'Structures, dots and arrows', 'Δομές, τελείες και βέλη', ['struct', 'δομή', '->', '.', 'arrow', 'βέλος']],
    ['errors', 'Checking a number from text', 'Έλεγχος αριθμού από κείμενο', ['strtol', 'errno', '||', '&&', 'char **', '&end', '%ld']]
  ].map(([id, en, el, terms]) => ({
    row: {lesson: true, url: 'learn.html#' + id, c: greek ? el : en},
    terms: terms.map(norm), title: norm(en + ' ' + el)
  }));
  const rows = (window.ELLINIKA_SEARCH_INDEX || []).map(row => ({
    row,
    names: [row.c, row.greek, row.short, ...row.aliases].map(norm),
    text: norm([row.summary, row.summary_en, row.header, row.category, row.standard].join(' '))
  }));
  function element(tag, text, cls) {
    const node = document.createElement(tag);
    if (cls) node.className = cls;
    if (text) node.textContent = text;
    return node;
  }
  function result(row) {
    const li = element('li');
    const link = element('a', row.c);
    link.href = row.url;
    if (row.lesson) {
      li.append(link, element('span', greek ? 'Μάθημα C' : 'Learn C', 'meta'));
      return li;
    }
    li.append(link);
    if (row.greek) li.append(element('code', row.greek, 'alias'));
    if (row.short) {
      const tag = element('span', '', 'short-form');
      tag.append(greek ? 'Σύντομη γραφή ' : 'Short form ', element('code', row.short));
      li.append(tag);
    }
    const definition = element('div', '', 'definition');
    const summary = greek ? row.summary : row.summary_en;
    // Keep catalog text inert, including literal header names.
    summary.split(/\x60([^\x60]+)\x60/).forEach((part, i) =>
      definition.append(i % 2 ? element('code', part) : part));
    li.append(definition);
    return li;
  }
  const alternate = document.querySelector('#language-switch');
  const destination = alternate?.getAttribute('href');
  function render() {
    const value = input.value.trim();
    const q = norm(value);
    const query = value ? '?' + new URLSearchParams({q: value}) : '';
    if (destination) alternate.setAttribute('href', destination + query);
    list.replaceChildren();
    if (!q) { count.textContent = ''; return; }
    const ranked = [];
    for (const {row, names, text} of rows) {
      const score = row.c === value ? 110 : names.includes(q) ? 100 :
        names.some(n => n.startsWith(q)) ? 80 :
        names.some(n => n.includes(q)) ? 60 : text.includes(q) ? 20 : 0;
      if (score) ranked.push({score, row});
    }
    for (const {row, terms, title} of lessons) {
      if (terms.includes(q) || (q.length >= 3 && title.includes(q))) {
        ranked.push({score: 90, row});
      }
    }
    ranked.sort((a,b) => b.score - a.score || a.row.c.localeCompare(b.row.c, 'en'));
    const n = ranked.length;
    count.textContent = greek ? (n === 1 ? '1 αποτέλεσμα' : n+' αποτελέσματα') :
      (n === 1 ? '1 result' : n+' results');
    if (n > 200) count.textContent += greek ? ' · Εμφανίζονται τα πρώτα 200' : ' · Showing the first 200';
    if (!n) count.textContent += greek ? ' · Δοκίμασε τμήμα του ονόματος χωρίς τόνους.' : ' · Try part of a name without accents.';
    for (const {row} of ranked.slice(0,200)) list.append(result(row));
  }
  input.value = new URLSearchParams(location.search).get('q') || '';
  input.addEventListener('input', render);
  render();
})();
