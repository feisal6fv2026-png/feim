const EMBEDDED_CSV = `id,nama,volume_tersedia_l_per_hari,indeks_kualitas_simulasi_0_100,kontinuitas_jam_per_hari,kebutuhan_air_l_per_hari,jarak_distribusi_km,status,data_origin,seed
K04-01,Titik_1,3046.06,98.00,24.00,3444.31,2.73,VALID,SYNTHETIC,42
K04-02,Titik_2,500.00,46.45,0.00,3638.14,12.79,VALID,SYNTHETIC,42
K04-03,Titik_3,1500.00,63.27,24.00,1000.00,4.26,VALID,SYNTHETIC,42
K04-04,Titik_4,600.00,60.89,19.45,4800.00,3.24,VALID,SYNTHETIC,42
K04-05,Titik_5,2268.44,75.48,24.00,1159.37,0.10,VALID,SYNTHETIC,42
K04-06,Titik_6,2763.05,44.64,12.11,3578.13,14.50,VALID,SYNTHETIC,42
K04-07,Titik_7,2000.00,70.00,12.00,2500.00,5.00,VALID,SYNTHETIC,42
K04-08,Titik_8,2000.00,70.00,12.00,2500.00,5.00,VALID,SYNTHETIC,42
K04-09,Titik_9,2108.02,58.09,15.77,4192.31,12.63,VALID,SYNTHETIC,42
K04-10,Titik_10,2040.97,49.52,21.55,1742.17,7.55,VALID,SYNTHETIC,42
K04-11,Titik_11,1227.81,51.56,8.92,2075.26,4.98,VALID,SYNTHETIC,42
K04-12,Titik_12,3217.66,94.35,7.56,1698.73,8.45,VALID,SYNTHETIC,42
K04-13,Titik_13,2310.72,84.80,23.30,2830.27,11.40,VALID,SYNTHETIC,42
K04-14,Titik_14,1178.03,84.22,10.62,1482.79,11.46,VALID,SYNTHETIC,42
K04-15,Titik_15,2802.17,52.53,23.75,3159.69,5.40,VALID,SYNTHETIC,42
K04-16,Titik_16,2498.87,84.64,21.86,4574.17,13.70,VALID,SYNTHETIC,42
K04-17,Titik_17,4461.02,60.46,16.41,3484.50,3.02,VALID,SYNTHETIC,42
K04-18,Titik_18,2665.60,72.23,16.46,2443.93,8.83,VALID,SYNTHETIC,42
K04-19,Titik_19,1910.13,55.03,16.27,3095.56,2.82,VALID,SYNTHETIC,42
K04-20,Titik_20,3107.15,73.83,22.28,2456.63,4.25,VALID,SYNTHETIC,42
K04-21,Titik_21,1799.21,57.50,11.47,1903.56,4.03,VALID,SYNTHETIC,42
K04-22,Titik_22,2522.74,69.84,6.07,3551.06,3.36,VALID,SYNTHETIC,42
K04-23,Titik_23,3123.97,58.16,24.00,2020.53,10.59,VALID,SYNTHETIC,42
K04-24,Titik_24,1164.11,92.89,20.07,994.20,5.48,VALID,SYNTHETIC,42
K04-25,Titik_25,4411.76,84.05,12.48,1253.32,5.81,VALID,SYNTHETIC,42
K04-26,Titik_26,805.58,91.95,14.85,1298.47,5.99,VALID,SYNTHETIC,42
K04-27,Titik_27,905.88,47.44,22.33,1123.34,1.05,VALID,SYNTHETIC,42
K04-28,Titik_28,2032.00,50.23,21.30,3695.33,8.46,VALID,SYNTHETIC,42
K04-29,Titik_29,3516.13,69.21,21.88,3679.26,9.68,VALID,SYNTHETIC,42
K04-30,Titik_30,2493.26,73.95,17.34,2993.31,9.18,VALID,SYNTHETIC,42`;

const STATUS = ['VALID', 'DATA_INCOMPLETE', 'INVALID'];
const state = { head: null, ready: false, history: [] };

function el(id) { return document.getElementById(id); }

function setMsg(id, text, ok) {
  const node = el(id);
  if (!node) return;
  node.textContent = text;
  node.className = 'msg ' + (ok === false ? 'err' : 'ok');
}

function splitCSV(line) {
  const fields = [];
  let current = '';
  let inQuotes = false;
  for (let i = 0; i < line.length; i++) {
    const ch = line[i];
    if (inQuotes) {
      if (ch === '"') {
        if (line[i + 1] === '"') { current += '"'; i++; }
        else inQuotes = false;
      } else current += ch;
    } else if (ch === '"') inQuotes = true;
    else if (ch === ',') { fields.push(current); current = ''; }
    else current += ch;
  }
  fields.push(current);
  return fields;
}

function parseStrictNumber(raw) {
  const t = String(raw === undefined || raw === null ? '' : raw).trim();
  if (t === '') return null;
  if (!/^[+-]?(\d+\.?\d*|\.\d+)([eE][+-]?\d+)?$/.test(t)) return null;
  const value = Number(t);
  return Number.isFinite(value) ? value : null;
}

function combineStatus(a, b) {
  if (a === 'INVALID' || b === 'INVALID') return 'INVALID';
  if (a === 'DATA_INCOMPLETE' || b === 'DATA_INCOMPLETE') return 'DATA_INCOMPLETE';
  return 'VALID';
}

function applyNumber(raw, low, high, name, status, reason) {
  const t = String(raw === undefined || raw === null ? '' : raw).trim();
  if (t === '') {
    return { value: 0, status: combineStatus(status, 'DATA_INCOMPLETE'), reason: reason + name + ' kosong; ' };
  }
  const value = parseStrictNumber(t);
  if (value === null || value < low || value > high) {
    return { value: 0, status: 'INVALID', reason: reason + name + ' di luar rentang; ' };
  }
  return { value: value, status: status, reason: reason };
}

function buildCandidate(fields) {
  const c = {
    id: String(fields[0] === undefined ? '' : fields[0]).trim(),
    nama: String(fields[1] === undefined ? '' : fields[1]).trim(),
    volumeTersedia: 0, indeksKualitas: 0, kontinuitas: 0,
    kebutuhan: 0, defisit: 0, jarak: 0,
    status: 'VALID', alasanStatus: '',
    scoreVolume: 0, scoreKualitas: 0, scoreKontinuitas: 0,
    scoreKebutuhan: 0, scoreDefisit: 0, scoreJarak: 0,
    m1: 0, m2: 0, s: 0
  };
  let status = 'VALID';
  let reason = '';
  if (!c.id) { status = 'INVALID'; reason += 'ID kosong; '; }
  if (!c.nama) { status = combineStatus(status, 'DATA_INCOMPLETE'); reason += 'nama kosong; '; }
  let r = applyNumber(fields[2], 0, 1e12, 'volume', status, reason);
  c.volumeTersedia = r.value; status = r.status; reason = r.reason;
  r = applyNumber(fields[3], 0, 100, 'indeks kualitas', status, reason);
  c.indeksKualitas = r.value; status = r.status; reason = r.reason;
  r = applyNumber(fields[4], 0, 24, 'kontinuitas', status, reason);
  c.kontinuitas = r.value; status = r.status; reason = r.reason;
  r = applyNumber(fields[5], 0, 1e12, 'kebutuhan', status, reason);
  c.kebutuhan = r.value; status = r.status; reason = r.reason;
  r = applyNumber(fields[6], 0, 1e12, 'jarak', status, reason);
  c.jarak = r.value; status = r.status; reason = r.reason;
  if (status === 'VALID' && c.kebutuhan > c.volumeTersedia) {
    c.defisit = c.kebutuhan - c.volumeTersedia;
  }
  c.status = status;
  c.alasanStatus = reason;
  return c;
}

function makeNode(c) { return { data: c, next: null }; }

function insertBack(holder, c) {
  const node = makeNode(c);
  if (holder.head === null) { holder.head = node; return; }
  let cur = holder.head;
  while (cur.next !== null) cur = cur.next;
  cur.next = node;
}

function findNode(id) {
  for (let cur = state.head; cur !== null; cur = cur.next) {
    if (cur.data.id === id) return cur;
  }
  return null;
}

function findByName(nama) {
  for (let cur = state.head; cur !== null; cur = cur.next) {
    if (cur.data.nama === nama) return cur;
  }
  return null;
}

function updateById(id, updated) {
  const node = findNode(id);
  if (node === null) return false;
  node.data = updated;
  return true;
}

function deleteById(id) {
  let cur = state.head;
  let prev = null;
  while (cur !== null) {
    if (cur.data.id === id) {
      const removed = cur.data;
      if (prev === null) state.head = cur.next;
      else prev.next = cur.next;
      return removed;
    }
    prev = cur;
    cur = cur.next;
  }
  return null;
}

function countNodes() {
  let n = 0;
  for (let cur = state.head; cur !== null; cur = cur.next) n++;
  return n;
}

function toArray() {
  const out = [];
  for (let cur = state.head; cur !== null; cur = cur.next) out.push(cur.data);
  return out;
}

function clearList() { state.head = null; }

function copyCandidate(c) { return Object.assign({}, c); }

function pushAction(action) {
  if (state.history.length >= 200) return false;
  state.history.push(action);
  return true;
}

function popAction() {
  if (state.history.length === 0) return null;
  return state.history.pop();
}

function peekAction() {
  if (state.history.length === 0) return null;
  return state.history[state.history.length - 1];
}

function parseCSVText(text) {
  const lines = String(text).replace(/\r/g, '').split('\n').filter(function (line) { return line.trim() !== ''; });
  if (lines.length === 0) return { error: 'file kosong' };
  const header = splitCSV(lines[0]);
  if (header.length !== 10 || header[0].trim() !== 'id') return { error: 'header bukan 10 kolom' };
  const holder = { head: null };
  const ids = new Set();
  for (let i = 1; i < lines.length; i++) {
    const f = splitCSV(lines[i]);
    if (f.length !== 10) return { error: 'baris ' + (i + 1) + ' bukan 10 kolom' };
    const seed = parseStrictNumber(f[9]);
    if (seed === null || seed !== 42) return { error: 'baris ' + (i + 1) + ' seed bukan 42' };
    const c = buildCandidate(f);
    const rawStatus = f[7].trim();
    const fileStatus = STATUS.indexOf(rawStatus) >= 0 ? rawStatus : 'INVALID';
    if (STATUS.indexOf(rawStatus) < 0) c.alasanStatus += 'status tidak dikenal; ';
    c.status = combineStatus(c.status, fileStatus);
    if (c.status !== 'VALID' && c.alasanStatus === '') {
      c.alasanStatus = 'status dari file: ' + c.status + '; ';
    }
    if (f[8].trim() !== 'SYNTHETIC') {
      c.status = 'INVALID';
      c.alasanStatus += 'data_origin bukan SYNTHETIC; ';
    }
    if (ids.has(c.id)) return { error: 'baris ' + (i + 1) + ' ID duplikat' };
    ids.add(c.id);
    insertBack(holder, c);
  }
  if (countNodesIn(holder.head) === 0) return { error: 'tidak ada baris data' };
  return { head: holder.head };
}

function countNodesIn(headLocal) {
  let n = 0;
  for (let cur = headLocal; cur !== null; cur = cur.next) n++;
  return n;
}

function loadCSVText(text) {
  const parsed = parseCSVText(text);
  if (parsed.error) return parsed.error;
  clearList();
  state.head = parsed.head;
  state.ready = false;
  return '';
}

function collectMinMax() {
  const mm = {
    volMin: 0, volMax: 0, kualMin: 0, kualMax: 0, kontMin: 0, kontMax: 0,
    kebMin: 0, kebMax: 0, defMin: 0, defMax: 0, jarMin: 0, jarMax: 0, initialized: false
  };
  let first = true;
  for (let cur = state.head; cur !== null; cur = cur.next) {
    const c = cur.data;
    if (c.status !== 'VALID') continue;
    if (first) {
      mm.volMin = mm.volMax = c.volumeTersedia;
      mm.kualMin = mm.kualMax = c.indeksKualitas;
      mm.kontMin = mm.kontMax = c.kontinuitas;
      mm.kebMin = mm.kebMax = c.kebutuhan;
      mm.defMin = mm.defMax = c.defisit;
      mm.jarMin = mm.jarMax = c.jarak;
      first = false;
      continue;
    }
    mm.volMin = Math.min(mm.volMin, c.volumeTersedia);
    mm.volMax = Math.max(mm.volMax, c.volumeTersedia);
    mm.kualMin = Math.min(mm.kualMin, c.indeksKualitas);
    mm.kualMax = Math.max(mm.kualMax, c.indeksKualitas);
    mm.kontMin = Math.min(mm.kontMin, c.kontinuitas);
    mm.kontMax = Math.max(mm.kontMax, c.kontinuitas);
    mm.kebMin = Math.min(mm.kebMin, c.kebutuhan);
    mm.kebMax = Math.max(mm.kebMax, c.kebutuhan);
    mm.defMin = Math.min(mm.defMin, c.defisit);
    mm.defMax = Math.max(mm.defMax, c.defisit);
    mm.jarMin = Math.min(mm.jarMin, c.jarak);
    mm.jarMax = Math.max(mm.jarMax, c.jarak);
  }
  mm.initialized = !first;
  return mm;
}

function normalizeScore(x, low, high, higherIsBetter) {
  if (Math.abs(high - low) < 1e-12) return 50;
  const raw = higherIsBetter ? (x - low) / (high - low) : (high - x) / (high - low);
  return Math.min(1, Math.max(0, raw)) * 100;
}

function scoreVolumeTersedia(x, mm) { return normalizeScore(x, mm.volMin, mm.volMax, true); }
function scoreIndeksKualitas(x, mm) { return normalizeScore(x, mm.kualMin, mm.kualMax, true); }
function scoreKontinuitas(x, mm) { return normalizeScore(x, mm.kontMin, mm.kontMax, true); }
function scoreKebutuhanAir(x, mm) { return normalizeScore(x, mm.kebMin, mm.kebMax, true); }
function scoreDefisitKebutuhan(x, mm) { return normalizeScore(x, mm.defMin, mm.defMax, true); }
function scoreJarakDistribusi(x, mm) { return normalizeScore(x, mm.jarMin, mm.jarMax, false); }

function calculateM1(c) {
  c.m1 = 0.40 * c.scoreVolume + 0.35 * c.scoreKualitas + 0.25 * c.scoreKontinuitas;
}

function calculateM2(c) {
  c.m2 = 0.45 * c.scoreKebutuhan + 0.30 * c.scoreDefisit + 0.25 * c.scoreJarak;
}

function calculateScores() {
  const mm = collectMinMax();
  if (!mm.initialized) return;
  for (let cur = state.head; cur !== null; cur = cur.next) {
    const c = cur.data;
    if (c.status !== 'VALID') continue;
    c.scoreVolume = scoreVolumeTersedia(c.volumeTersedia, mm);
    c.scoreKualitas = scoreIndeksKualitas(c.indeksKualitas, mm);
    c.scoreKontinuitas = scoreKontinuitas(c.kontinuitas, mm);
    c.scoreKebutuhan = scoreKebutuhanAir(c.kebutuhan, mm);
    c.scoreDefisit = scoreDefisitKebutuhan(c.defisit, mm);
    c.scoreJarak = scoreJarakDistribusi(c.jarak, mm);
    calculateM1(c);
    calculateM2(c);
    c.s = 0.50 * c.m1 + 0.50 * c.m2;
  }
}

function doCalculate() {
  let valid = 0;
  for (let cur = state.head; cur !== null; cur = cur.next) {
    if (cur.data.status === 'VALID') valid++;
  }
  if (valid === 0) {
    state.ready = false;
    return 'Tidak ada data VALID untuk dihitung.';
  }
  calculateScores();
  state.ready = true;
  return 'Skor dihitung untuk ' + valid + ' record VALID.';
}

function isBetterRanking(a, b) {
  if (Math.abs(a.s - b.s) > 1e-12) return a.s > b.s;
  if (Math.abs(a.m1 - b.m1) > 1e-12) return a.m1 > b.m1;
  return a.id < b.id;
}

function selectionSortRanking(arr) {
  for (let i = 0; i + 1 < arr.length; i++) {
    let best = i;
    for (let j = i + 1; j < arr.length; j++) {
      if (isBetterRanking(arr[j], arr[best])) best = j;
    }
    if (best !== i) {
      const tmp = arr[i];
      arr[i] = arr[best];
      arr[best] = tmp;
    }
  }
}

function buildRanking() {
  const arr = [];
  for (let cur = state.head; cur !== null; cur = cur.next) {
    if (cur.data.status === 'VALID') arr.push(copyCandidate(cur.data));
  }
  selectionSortRanking(arr);
  return arr;
}

function escapeHtml(value) {
  return String(value).replace(/[&<>"']/g, function (ch) {
    return { '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;' }[ch];
  });
}

function badge(status) {
  const cls = status === 'VALID' ? 'valid' : (status === 'DATA_INCOMPLETE' ? 'incomplete' : 'invalid');
  return '<span class="badge ' + cls + '">' + status + '</span>';
}

function fmt(value) { return Number(value).toFixed(2); }

function renderData() {
  const rows = toArray().map(function (c) {
    const m1 = state.ready && c.status === 'VALID' ? fmt(c.m1) : '-';
    const m2 = state.ready && c.status === 'VALID' ? fmt(c.m2) : '-';
    const s = state.ready && c.status === 'VALID' ? fmt(c.s) : '-';
    return '<tr><td>' + escapeHtml(c.id) + '</td><td>' + escapeHtml(c.nama) + '</td>' +
      '<td>' + fmt(c.volumeTersedia) + '</td><td>' + fmt(c.indeksKualitas) + '</td>' +
      '<td>' + fmt(c.kontinuitas) + '</td><td>' + fmt(c.kebutuhan) + '</td>' +
      '<td>' + fmt(c.jarak) + '</td><td>' + fmt(c.defisit) + '</td>' +
      '<td>' + badge(c.status) + '</td><td>' + escapeHtml(c.alasanStatus) + '</td>' +
      '<td>' + m1 + '</td><td>' + m2 + '</td><td>' + s + '</td></tr>';
  }).join('');
  el('dataBox').innerHTML = '<table><thead><tr><th>ID</th><th>Nama</th><th>Vol</th><th>Kualitas</th>' +
    '<th>Kont</th><th>Kebutuhan</th><th>Jarak</th><th>Defisit</th><th>Status</th><th>Alasan</th>' +
    '<th>M1</th><th>M2</th><th>S</th></tr></thead><tbody>' + rows + '</tbody></table>';
}

function renderRanking() {
  if (!state.ready) {
    el('rankingBox').innerHTML = '<p class="muted">Skor belum dihitung. Klik tombol Hitung Skor terlebih dahulu.</p>';
    return;
  }
  const ranked = buildRanking();
  if (ranked.length === 0) {
    el('rankingBox').innerHTML = '<p class="muted">Tidak ada record VALID untuk diranking.</p>';
    return;
  }
  const rows = ranked.map(function (c, index) {
    return '<tr><td>' + (index + 1) + '</td><td>' + escapeHtml(c.id) + '</td><td>' + escapeHtml(c.nama) +
      '</td><td>' + fmt(c.s) + '</td><td>' + fmt(c.m1) + '</td><td>' + fmt(c.m2) + '</td></tr>';
  }).join('');
  el('rankingBox').innerHTML = '<table><thead><tr><th>#</th><th>ID</th><th>Nama</th><th>S</th><th>M1</th><th>M2</th>' +
    '</tr></thead><tbody>' + rows + '</tbody></table>';
}

function renderAll() {
  renderData();
  renderRanking();
  let valid = 0, incomplete = 0, invalid = 0;
  for (let cur = state.head; cur !== null; cur = cur.next) {
    if (cur.data.status === 'VALID') valid++;
    else if (cur.data.status === 'DATA_INCOMPLETE') incomplete++;
    else invalid++;
  }
  el('countInfo').textContent = 'Record: ' + countNodes() + ' | VALID: ' + valid +
    ' | DATA_INCOMPLETE: ' + incomplete + ' | INVALID: ' + invalid +
    ' | Riwayat: ' + state.history.length;
}

function formValues() {
  return [el('f_id').value, el('f_nama').value, el('f_volume').value, el('f_kualitas').value,
    el('f_kontinuitas').value, el('f_kebutuhan').value, el('f_jarak').value];
}

function nextId() {
  let n = countNodes() + 1;
  while (findNode('K04-' + String(n).padStart(2, '0')) !== null) n++;
  return 'K04-' + String(n).padStart(2, '0');
}

function doTambah() {
  let values = formValues();
  let id = values[0].trim() || nextId();
  if (findNode(id) !== null) return { ok: false, msg: 'ID sudah ada. Tambah dibatalkan.' };
  values[0] = id;
  const c = buildCandidate(values);
  insertBack(state, c);
  const pushed = pushAction({ type: 'ADD', before: null, after: copyCandidate(c), description: 'Tambah ' + c.id });
  state.ready = false;
  renderAll();
  return { ok: true, msg: 'Record ' + c.id + ' ditambahkan (' + c.status + ').' +
    (pushed ? '' : ' Riwayat penuh; aksi tidak dapat di-undo.') };
}

function doUbah() {
  const values = formValues();
  const id = values[0].trim();
  if (!id) return { ok: false, msg: 'ID wajib diisi untuk mengubah.' };
  const node = findNode(id);
  if (node === null) return { ok: false, msg: 'ID tidak ditemukan.' };
  const before = copyCandidate(node.data);
  const updated = buildCandidate(values);
  updated.id = id;
  updateById(id, updated);
  pushAction({ type: 'UPDATE', before: before, after: copyCandidate(updated), description: 'Ubah ' + id });
  state.ready = false;
  renderAll();
  return { ok: true, msg: 'Record ' + id + ' diubah.' };
}

function doHapus() {
  const id = el('f_id').value.trim();
  if (!id) return { ok: false, msg: 'ID wajib diisi untuk menghapus.' };
  const removed = deleteById(id);
  if (removed === null) return { ok: false, msg: 'ID tidak ditemukan.' };
  pushAction({ type: 'DELETE_REC', before: copyCandidate(removed), after: null, description: 'Hapus ' + id });
  state.ready = false;
  renderAll();
  return { ok: true, msg: 'Record ' + id + ' dihapus.' };
}

function doIsiForm() {
  const id = el('f_id').value.trim();
  const node = findNode(id);
  if (node === null) return { ok: false, msg: 'ID tidak ditemukan.' };
  const c = node.data;
  el('f_id').value = c.id;
  el('f_nama').value = c.nama;
  el('f_volume').value = c.volumeTersedia;
  el('f_kualitas').value = c.indeksKualitas;
  el('f_kontinuitas').value = c.kontinuitas;
  el('f_kebutuhan').value = c.kebutuhan;
  el('f_jarak').value = c.jarak;
  return { ok: true, msg: 'Data ' + c.id + ' dimuat ke form.' };
}

function doCari() {
  const mode = el('cariMode').value;
  const key = el('cariKey').value.trim();
  if (!key) return { ok: false, msg: 'Kunci kosong.' };
  const node = mode === 'id' ? findNode(key) : findByName(key);
  if (node === null) return { ok: false, msg: 'Record tidak ditemukan.' };
  const c = node.data;
  let text = 'Ditemukan: ' + c.id + ' | ' + c.nama + ' | ' + c.status +
    ' | volume=' + fmt(c.volumeTersedia) + ' | kualitas=' + fmt(c.indeksKualitas) +
    ' | kontinuitas=' + fmt(c.kontinuitas) + ' | kebutuhan=' + fmt(c.kebutuhan) +
    ' | defisit=' + fmt(c.defisit) + ' | jarak=' + fmt(c.jarak);
  if (c.alasanStatus) text += ' | alasan: ' + c.alasanStatus;
  return { ok: true, msg: text };
}

function renderRiwayat() {
  const items = state.history.slice().reverse().map(function (a) {
    return '<li>' + escapeHtml(a.description) + ' (' + escapeHtml(a.type) + ')</li>';
  }).join('');
  el('riwayatList').innerHTML = items;
  setMsg('riwayatMsg', state.history.length ? 'Jumlah aksi: ' + state.history.length +
    '; teratas: ' + (peekAction() ? peekAction().description : '-') : 'Riwayat kosong.',
    state.history.length > 0);
}

function doUndo() {
  const action = popAction();
  if (action === null) return { ok: false, msg: 'Riwayat kosong; tidak ada aksi untuk di-undo.' };
  if (action.type === 'ADD') deleteById(action.after.id);
  else if (action.type === 'UPDATE') updateById(action.before.id, action.before);
  else insertBack(state, action.before);
  state.ready = false;
  renderAll();
  renderRiwayat();
  return { ok: true, msg: 'Undo ' + action.description + ' berhasil.' };
}

function csvEscape(value) {
  const text = String(value);
  if (!/[",\n]/.test(text)) return text;
  return '"' + text.replace(/"/g, '""') + '"';
}

function saveCSVText() {
  let out = 'id,nama,volume_tersedia_l_per_hari,indeks_kualitas_simulasi_0_100,kontinuitas_jam_per_hari,' +
    'kebutuhan_air_l_per_hari,jarak_distribusi_km,status,data_origin,seed\n';
  for (let cur = state.head; cur !== null; cur = cur.next) {
    const c = cur.data;
    out += [c.id, c.nama, c.volumeTersedia, c.indeksKualitas, c.kontinuitas, c.kebutuhan,
      c.jarak, c.status, 'SYNTHETIC', 42].map(csvEscape).join(',') + '\n';
  }
  return out;
}

function saveReportText() {
  let valid = 0, incomplete = 0, invalid = 0;
  for (let cur = state.head; cur !== null; cur = cur.next) {
    if (cur.data.status === 'VALID') valid++;
    else if (cur.data.status === 'DATA_INCOMPLETE') incomplete++;
    else invalid++;
  }
  let out = 'Laporan ranking K04 (simulasi)\nVALID=' + valid + ' DATA_INCOMPLETE=' + incomplete +
    ' INVALID=' + invalid + '\n\n';
  const ranked = buildRanking();
  for (let i = 0; i < ranked.length; i++) {
    const c = ranked[i];
    out += (i + 1) + ',' + c.id + ',' + c.nama + ',' + fmt(c.s) + ',' + fmt(c.m1) + ',' + fmt(c.m2) + '\n';
  }
  out += '\nRecord non-VALID (alasan):\n';
  for (let cur = state.head; cur !== null; cur = cur.next) {
    if (cur.data.status === 'VALID') continue;
    out += cur.data.id + ',' + cur.data.status + ',' + cur.data.alasanStatus + '\n';
  }
  return out;
}

function download(filename, text) {
  const blob = new Blob([text], { type: 'text/plain;charset=utf-8' });
  const url = URL.createObjectURL(blob);
  const link = document.createElement('a');
  link.href = url;
  link.download = filename;
  document.body.appendChild(link);
  link.click();
  link.remove();
  setTimeout(function () { URL.revokeObjectURL(url); }, 0);
}

async function loadFromFetch() {
  const response = await fetch('data.csv', { cache: 'no-store' });
  if (!response.ok) throw new Error('HTTP ' + response.status);
  const error = loadCSVText(await response.text());
  if (error) throw new Error(error);
}

async function init() {
  let loaded = false;
  try {
    await loadFromFetch();
    loaded = true;
  } catch (e) {
    const error = loadCSVText(EMBEDDED_CSV);
    if (error) setMsg('statusMsg', 'Gagal memuat data: ' + error, false);
    else setMsg('statusMsg', 'Fetch data.csv gagal (' + e.message + '); memakai dataset bawaan identik (seed 42).', false);
  }
  if (loaded) setMsg('statusMsg', 'Muat ' + countNodes() + ' record dari data.csv.', true);
  renderAll();
}

function wire() {
  el('btnLoad').addEventListener('click', async function () {
    try {
      await loadFromFetch();
      setMsg('statusMsg', 'Muat ' + countNodes() + ' record dari data.csv.', true);
      renderAll();
    } catch (e) {
      setMsg('statusMsg', 'Gagal muat data.csv: ' + e.message + '. Data aktif tidak diubah.', false);
    }
  });
  el('csvFile').addEventListener('change', async function (event) {
    const file = event.target.files[0];
    if (!file) return;
    try {
      const text = await file.text();
      const error = loadCSVText(text);
      if (error) {
        setMsg('statusMsg', 'Gagal muat: ' + error + '. Data aktif tidak diubah.', false);
      } else {
        setMsg('statusMsg', 'Muat ' + countNodes() + ' record dari ' + file.name + '.', true);
        renderAll();
      }
    } catch (e) {
      setMsg('statusMsg', 'Gagal membaca file: ' + e.message, false);
    }
  });
  el('btnTampil').addEventListener('click', function () {
    renderAll();
    setMsg('statusMsg', 'Tampilan diperbarui (' + countNodes() + ' record).', true);
  });
  el('btnHitung').addEventListener('click', function () {
    setMsg('statusMsg', doCalculate(), true);
    renderAll();
  });
  el('btnRanking').addEventListener('click', function () {
    renderRanking();
    setMsg('statusMsg', state.ready ? 'Ranking menampilkan ' + buildRanking().length + ' record VALID.' :
      'Skor belum dihitung. Klik Hitung Skor terlebih dahulu.', state.ready);
  });
  el('btnReset').addEventListener('click', function () {
    const error = loadCSVText(EMBEDDED_CSV);
    if (error) setMsg('statusMsg', 'Gagal reset: ' + error, false);
    else {
      state.history.length = 0;
      setMsg('statusMsg', 'Reset ke 30 record bawaan (seed 42).', true);
      renderAll();
      renderRiwayat();
    }
  });
  el('btnTambah').addEventListener('click', function () {
    const r = doTambah();
    setMsg('formMsg', r.msg, r.ok);
  });
  el('btnUbah').addEventListener('click', function () {
    const r = doUbah();
    setMsg('formMsg', r.msg, r.ok);
  });
  el('btnHapus').addEventListener('click', function () {
    const r = doHapus();
    setMsg('formMsg', r.msg, r.ok);
  });
  el('btnIsiForm').addEventListener('click', function () {
    const r = doIsiForm();
    setMsg('formMsg', r.msg, r.ok);
  });
  el('btnCari').addEventListener('click', function () {
    const r = doCari();
    setMsg('cariHasil', r.msg, r.ok);
  });
  el('btnRiwayat').addEventListener('click', renderRiwayat);
  el('btnUndo').addEventListener('click', function () {
    const r = doUndo();
    setMsg('riwayatMsg', r.msg, r.ok);
  });
  el('btnSimpanCsv').addEventListener('click', function () {
    download('data.csv', saveCSVText());
    setMsg('simpanMsg', 'CSV diunduh.', true);
  });
  el('btnSimpanLaporan').addEventListener('click', function () {
    if (!state.ready) {
      setMsg('simpanMsg', 'Skor belum dihitung. Klik Hitung Skor terlebih dahulu.', false);
      return;
    }
    download('laporan_ranking.csv', saveReportText());
    setMsg('simpanMsg', 'Laporan diunduh.', true);
  });
}

if (typeof module !== 'undefined' && module.exports) {
  module.exports = { EMBEDDED_CSV, state, splitCSV, parseCSVText, loadCSVText, buildCandidate,
    countNodes, toArray, doCalculate, calculateScores, buildRanking, saveCSVText, saveReportText,
    findNode, findByName, insertBack, deleteById };
}

if (typeof document !== 'undefined') {
  wire();
  init();
}
