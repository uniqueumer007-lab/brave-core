'use strict';

const T = {
  trim: s => s.split('\n').map(l => l.replace(/\s+$/, '')).join('\n').trim(),
  spaces: s => s.replace(/[ \t]+/g, ' ').replace(/ *\n */g, '\n'),
  upper: s => s.toUpperCase(),
  lower: s => s.toLowerCase(),
  title: s => s.toLowerCase().replace(/\b[a-z]/g, c => c.toUpperCase()),
  dedupe: s => [...new Set(s.split('\n'))].join('\n'),
  sort: s => s.split('\n').sort((a, b) => a.localeCompare(b)).join('\n'),
  urls: s => (s.match(/https?:\/\/[^\s<>"')]+/g) || [])
      .map(u => u.replace(/[.,;:!?]+$/, '')).join('\n'),
  emails: s => [...new Set(s.match(/[\w.+-]+@[\w-]+(?:\.[\w-]+)+/g) || [])]
      .join('\n'),
  phones: s => (s.match(/\+?\d[\d\s().-]{7,}\d/g) || [])
      .map(p => p.trim()).join('\n'),
  json: s => JSON.stringify(JSON.parse(s), null, 2),
  urlenc: s => encodeURIComponent(s),
  urldec: s => decodeURIComponent(s),
};

const $ = id => document.getElementById(id);

function run(name) {
  try {
    $('out').value = T[name]($('in').value);
    $('msg').textContent = '';
  } catch (e) {
    $('msg').textContent = 'Error: ' + e.message;
  }
}

document.querySelectorAll('button[data-tool]').forEach(b => {
  b.addEventListener('click', () => run(b.dataset.tool));
});
$('copy').addEventListener(
    'click', () => navigator.clipboard.writeText($('out').value));
$('swap').addEventListener('click', () => {
  $('in').value = $('out').value;
});

const S = {
  key: 'toolkit.snippets',
  load: () => {
    try {
      return JSON.parse(localStorage.getItem(S.key)) || [];
    } catch {
      return [];
    }
  },
  save: list => localStorage.setItem(S.key, JSON.stringify(list)),
  add: (name, text) => {
    const list = S.load().filter(x => x.name !== name);
    list.push({name, text});
    S.save(list);
  },
  remove: name => S.save(S.load().filter(x => x.name !== name)),
  find: name => S.load().find(x => x.name === name),
};

function renderSnippets() {
  $('snips').replaceChildren(...S.load().map(x => {
    const o = document.createElement('option');
    o.value = x.name;
    o.textContent = x.name;
    return o;
  }));
}

$('snip-save').addEventListener('click', () => {
  const name = $('snip-name').value.trim();
  if (!name) {
    $('msg').textContent = 'Error: snippet name is empty';
    return;
  }
  S.add(name, $('in').value);
  renderSnippets();
});
$('snip-insert').addEventListener('click', () => {
  const s = S.find($('snips').value);
  if (s) {
    $('in').value = s.text;
  }
});
$('snip-delete').addEventListener('click', () => {
  S.remove($('snips').value);
  renderSnippets();
});
renderSnippets();