// Only the marked library names change. Strings, comments and user identifiers stay intact.
(() => {
  const panel = document.querySelector('.cpp-choices');
  const prefix = document.querySelector('#cpp-prefix');
  const spelling = document.querySelector('#cpp-spelling');
  const prefixes = document.querySelectorAll('[data-prefix]');
  const names = document.querySelectorAll('[data-short][data-long]');
  function update() {
    for (const token of prefixes) token.textContent = prefix.value;
    for (const token of names) token.textContent = token.dataset[spelling.value];
  }
  prefix.addEventListener('change', update);
  spelling.addEventListener('change', update);
  update();
  panel.hidden = false;
})();
