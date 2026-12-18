'use strict';

const C = {
  key: 'toolkit.claims',
  fields: ['orderId', 'sku', 'product', 'category', 'status', 'issue', 'date',
           'tracking', 'notes'],
  load: () => {
    try {
      const v = JSON.parse(localStorage.getItem(C.key));
      return Array.isArray(v) ? v : [];
    } catch {
      return [];
    }
  },
  save: list => localStorage.setItem(C.key, JSON.stringify(list)),
  upsert: claim => {
    const list = C.load().filter(x => x.orderId !== claim.orderId);
    list.push(claim);
    C.save(list);
  },
  remove: orderId => C.save(C.load().filter(x => x.orderId !== orderId)),
  search: (query, status) => {
    const q = query.trim().toLowerCase();
    return C.load().filter(x => (!status || x.status === status) &&
        (!q || C.fields.some(f => String(x[f] || '').toLowerCase().includes(q))));
  },
  csv: list => [C.fields, ...list.map(x => C.fields.map(f => x[f] || ''))]
      .map(r => r.map(v => '"' + String(v).replace(/"/g, '""') + '"').join(','))
      .join('\n'),
};

const $ = id => document.getElementById(id);
const field = f => $('c-' + f);

function readForm() {
  return Object.fromEntries(C.fields.map(f => [f, field(f).value.trim()]));
}

function fillForm(claim) {
  C.fields.forEach(f => {
    field(f).value = claim[f] || '';
  });
}

function renderList() {
  const rows = C.search($('q').value, $('filter').value).map(x => {
    const tr = document.createElement('tr');
    ['orderId', 'sku', 'category', 'status', 'date'].forEach(f => {
      const td = document.createElement('td');
      td.textContent = x[f] || '';
      tr.appendChild(td);
    });
    tr.addEventListener('click', () => fillForm(x));
    return tr;
  });
  $('rows').replaceChildren(...rows);
}

$('save').addEventListener('click', () => {
  const claim = readForm();
  if (!claim.orderId) {
    $('msg').textContent = 'Error: order ID is required';
    return;
  }
  $('msg').textContent = '';
  C.upsert(claim);
  renderList();
});
$('delete').addEventListener('click', () => {
  C.remove(field('orderId').value.trim());
  fillForm({});
  renderList();
});
$('clear').addEventListener('click', () => fillForm({}));
$('q').addEventListener('input', renderList);
$('filter').addEventListener('change', renderList);
$('export').addEventListener('click', () => {
  $('csv').value = C.csv(C.search($('q').value, $('filter').value));
});
$('copy').addEventListener(
    'click', () => navigator.clipboard.writeText($('csv').value));
renderList();
