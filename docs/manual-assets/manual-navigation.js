// The links themselves work offline even when scripting is disabled.
(() => {
  const alternate = document.querySelector('#language-switch');
  if (!alternate) return;
  const destination = alternate.getAttribute('href').split(/[?#]/)[0];
  function sync() {
    const hash = location.hash;
    alternate.setAttribute('href', destination + location.search + hash);
    for (const link of document.querySelectorAll('aside a[href^="#"]')) {
      if (hash === link.getAttribute('href')) link.setAttribute('aria-current','location');
      else link.removeAttribute('aria-current');
    }
  }
  sync();
  window.addEventListener('hashchange', sync);
  const jump = document.querySelector('.jump');
  if (jump) jump.addEventListener('click', event => {
    if (event.target.closest('a')) jump.open = false;
  });
})();
