
/* K04 Web Demo - logic mirrors C++17 implementation (src/algorithms.cpp, utils.cpp)
   Simulasi data sintetis; bukan sistem nyata/lab/standar air minum. */
const DATASET = [
  {
    "id": "K04-01",
    "nama": "Titik_1",
    "volume": 3046.06,
    "kualitas": 98.0,
    "kontinuitas": 24.0,
    "kebutuhan": 3444.31,
    "jarak": 2.73,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-02",
    "nama": "Titik_2",
    "volume": 500.0,
    "kualitas": 46.45,
    "kontinuitas": 0.0,
    "kebutuhan": 3638.14,
    "jarak": 12.79,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-03",
    "nama": "Titik_3",
    "volume": 1500.0,
    "kualitas": 63.27,
    "kontinuitas": 24.0,
    "kebutuhan": 1000.0,
    "jarak": 4.26,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-04",
    "nama": "Titik_4",
    "volume": 600.0,
    "kualitas": 60.89,
    "kontinuitas": 19.45,
    "kebutuhan": 4800.0,
    "jarak": 3.24,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-05",
    "nama": "Titik_5",
    "volume": 2268.44,
    "kualitas": 75.48,
    "kontinuitas": 24.0,
    "kebutuhan": 1159.37,
    "jarak": 0.1,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-06",
    "nama": "Titik_6",
    "volume": 2763.05,
    "kualitas": 44.64,
    "kontinuitas": 12.11,
    "kebutuhan": 3578.13,
    "jarak": 14.5,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-07",
    "nama": "Titik_7",
    "volume": 2000.0,
    "kualitas": 70.0,
    "kontinuitas": 12.0,
    "kebutuhan": 2500.0,
    "jarak": 5.0,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-08",
    "nama": "Titik_8",
    "volume": 2000.0,
    "kualitas": 70.0,
    "kontinuitas": 12.0,
    "kebutuhan": 2500.0,
    "jarak": 5.0,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-09",
    "nama": "Titik_9",
    "volume": 2108.02,
    "kualitas": 58.09,
    "kontinuitas": 15.77,
    "kebutuhan": 4192.31,
    "jarak": 12.63,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-10",
    "nama": "Titik_10",
    "volume": 2040.97,
    "kualitas": 49.52,
    "kontinuitas": 21.55,
    "kebutuhan": 1742.17,
    "jarak": 7.55,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-11",
    "nama": "Titik_11",
    "volume": 1227.81,
    "kualitas": 51.56,
    "kontinuitas": 8.92,
    "kebutuhan": 2075.26,
    "jarak": 4.98,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-12",
    "nama": "Titik_12",
    "volume": 3217.66,
    "kualitas": 94.35,
    "kontinuitas": 7.56,
    "kebutuhan": 1698.73,
    "jarak": 8.45,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-13",
    "nama": "Titik_13",
    "volume": 2310.72,
    "kualitas": 84.8,
    "kontinuitas": 23.3,
    "kebutuhan": 2830.27,
    "jarak": 11.4,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-14",
    "nama": "Titik_14",
    "volume": 1178.03,
    "kualitas": 84.22,
    "kontinuitas": 10.62,
    "kebutuhan": 1482.79,
    "jarak": 11.46,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-15",
    "nama": "Titik_15",
    "volume": 2802.17,
    "kualitas": 52.53,
    "kontinuitas": 23.75,
    "kebutuhan": 3159.69,
    "jarak": 5.4,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-16",
    "nama": "Titik_16",
    "volume": 2498.87,
    "kualitas": 84.64,
    "kontinuitas": 21.86,
    "kebutuhan": 4574.17,
    "jarak": 13.7,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-17",
    "nama": "Titik_17",
    "volume": 4461.02,
    "kualitas": 60.46,
    "kontinuitas": 16.41,
    "kebutuhan": 3484.5,
    "jarak": 3.02,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-18",
    "nama": "Titik_18",
    "volume": 2665.6,
    "kualitas": 72.23,
    "kontinuitas": 16.46,
    "kebutuhan": 2443.93,
    "jarak": 8.83,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-19",
    "nama": "Titik_19",
    "volume": 1910.13,
    "kualitas": 55.03,
    "kontinuitas": 16.27,
    "kebutuhan": 3095.56,
    "jarak": 2.82,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-20",
    "nama": "Titik_20",
    "volume": 3107.15,
    "kualitas": 73.83,
    "kontinuitas": 22.28,
    "kebutuhan": 2456.63,
    "jarak": 4.25,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-21",
    "nama": "Titik_21",
    "volume": 1799.21,
    "kualitas": 57.5,
    "kontinuitas": 11.47,
    "kebutuhan": 1903.56,
    "jarak": 4.03,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-22",
    "nama": "Titik_22",
    "volume": 2522.74,
    "kualitas": 69.84,
    "kontinuitas": 6.07,
    "kebutuhan": 3551.06,
    "jarak": 3.36,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-23",
    "nama": "Titik_23",
    "volume": 3123.97,
    "kualitas": 58.16,
    "kontinuitas": 24.0,
    "kebutuhan": 2020.53,
    "jarak": 10.59,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-24",
    "nama": "Titik_24",
    "volume": 1164.11,
    "kualitas": 92.89,
    "kontinuitas": 20.07,
    "kebutuhan": 994.2,
    "jarak": 5.48,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-25",
    "nama": "Titik_25",
    "volume": 4411.76,
    "kualitas": 84.05,
    "kontinuitas": 12.48,
    "kebutuhan": 1253.32,
    "jarak": 5.81,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-26",
    "nama": "Titik_26",
    "volume": 805.58,
    "kualitas": 91.95,
    "kontinuitas": 14.85,
    "kebutuhan": 1298.47,
    "jarak": 5.99,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-27",
    "nama": "Titik_27",
    "volume": 905.88,
    "kualitas": 47.44,
    "kontinuitas": 22.33,
    "kebutuhan": 1123.34,
    "jarak": 1.05,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-28",
    "nama": "Titik_28",
    "volume": 2032.0,
    "kualitas": 50.23,
    "kontinuitas": 21.3,
    "kebutuhan": 3695.33,
    "jarak": 8.46,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-29",
    "nama": "Titik_29",
    "volume": 3516.13,
    "kualitas": 69.21,
    "kontinuitas": 21.88,
    "kebutuhan": 3679.26,
    "jarak": 9.68,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  },
  {
    "id": "K04-30",
    "nama": "Titik_30",
    "volume": 2493.26,
    "kualitas": 73.95,
    "kontinuitas": 17.34,
    "kebutuhan": 2993.31,
    "jarak": 9.18,
    "status": "VALID",
    "origin": "SYNTHETIC",
    "seed": 42
  }
];

let records = JSON.parse(JSON.stringify(DATASET));
let scoresReady = false;
// expose for parity check (no behavior change)
if (typeof globalThis !== 'undefined') { globalThis._k04 = {get records(){return records;}, get scoresReady(){return scoresReady;}, setRecords:(v)=>{records=v;}, calculateScoresAll, selectionSortRanking, linearSearchById, linearSearchByNama, validateRecord, hitungDefisit}; }

function trim(s){ return String(s??'').trim(); }
function isFiniteNum(x){ return typeof x==='number' && Number.isFinite(x); }
function toNum(v){
  if (v === '' || v === null || v === undefined) return {ok:false, value:0};
  const n = Number(v);
  if (!Number.isFinite(n)) return {ok:false, value:0};
  return {ok:true, value:n};
}
function fmt2(x){ return (Math.round((x + Number.EPSILON) * 100) / 100).toFixed(2); }
function fmt6(x){ return (Math.round((x + Number.EPSILON) * 1e6) / 1e6).toFixed(6); }

function validateRecord(r){
  const out = {...r};
  out.alasanStatus = '';
  out.defisit = 0;
  const hasEmpty = !trim(out.id) || !trim(out.nama) ||
    out.volume===''||out.volume===null||out.volume===undefined||
    out.kualitas===''||out.kualitas===null||out.kualitas===undefined||
    out.kontinuitas===''||out.kontinuitas===null||out.kontinuitas===undefined||
    out.kebutuhan===''||out.kebutuhan===null||out.kebutuhan===undefined||
    out.jarak===''||out.jarak===null||out.jarak===undefined;
  if (hasEmpty){ out.status='DATA_INCOMPLETE'; out.alasanStatus='field wajib kosong'; return out; }
  const v=toNum(out.volume), q=toNum(out.kualitas), k=toNum(out.kontinuitas), b=toNum(out.kebutuhan), j=toNum(out.jarak);
  if(!v.ok||!q.ok||!k.ok||!b.ok||!j.ok){ out.status='DATA_INCOMPLETE'; out.alasanStatus='field numerik tidak valid/kosong'; return out; }
  out.volume=v.value; out.kualitas=q.value; out.kontinuitas=k.value; out.kebutuhan=b.value; out.jarak=j.value;
  if(out.volume<0||out.kebutuhan<0||out.jarak<0||out.kualitas<0||out.kualitas>100||out.kontinuitas<0||out.kontinuitas>24){
    out.status='INVALID'; out.alasanStatus='nilai di luar rentang'; return out;
  }
  out.defisit = Math.max(0, out.kebutuhan - out.volume);
  out.status='VALID'; out.alasanStatus=''; return out;
}

function normalizeScore(x, minVal, maxVal, higherIsBetter){
  if (maxVal === minVal) return 50.0;
  if (higherIsBetter) return 100.0 * (x - minVal) / (maxVal - minVal);
  return 100.0 * (maxVal - x) / (maxVal - minVal);
}
// M1 (40/35/25 BENEFIT)
function scoreVolumeTersedia(volume,min,max){ return normalizeScore(volume,min,max,true); }
function scoreIndeksKualitas(indeks,min,max){ return normalizeScore(indeks,min,max,true); }
function scoreKontinuitas(jam,min,max){ return normalizeScore(jam,min,max,true); }
function calculateM1Score(sv,sq,sc){ return 0.40*sv + 0.35*sq + 0.25*sc; }
// M2 (45/30/25)
function hitungDefisit(kebutuhan, volume){ return Math.max(0, kebutuhan-volume); }
function scoreKebutuhanAir(kebutuhan,min,max){ return normalizeScore(kebutuhan,min,max,true); } // URGENCY
function scoreDefisitKebutuhan(defisit,min,max){ return normalizeScore(defisit,min,max,true); } // URGENCY
function scoreJarakDistribusi(jarak,min,max){ return normalizeScore(jarak,min,max,false); } // COST
function calculateM2Score(sk,sd,sj){ return 0.45*sk + 0.30*sd + 0.25*sj; }

function collectMinMax(valids){
  const mm={};
  const keys=[['volume','volMin','volMax'],['kualitas','kualMin','kualMax'],['kontinuitas','kontMin','kontMax'],['kebutuhan','kebMin','kebMax'],['defisit','defMin','defMax'],['jarak','jarMin','jarMax']];
  keys.forEach(([k,a,b])=>{ mm[a]=valids[0][k]; mm[b]=valids[0][k]; });
  for(const c of valids){
    for(const [k,a,b] of keys){ if(c[k]<mm[a]) mm[a]=c[k]; if(c[k]>mm[b]) mm[b]=c[k]; }
  }
  return mm;
}

function calculateScoresAll(){
  records = records.map(validateRecord);
  const valids = records.filter(r=>r.status==='VALID');
  if(valids.length===0){ scoresReady=false; return; }
  const mm = collectMinMax(valids);
  records = records.map(r=>{
    if(r.status!=='VALID'){
      return {...r, scoreVolume:0,scoreKualitas:0,scoreKontinuitas:0,scoreKebutuhan:0,scoreDefisit:0,scoreJarak:0,m1:0,m2:0,s:0,defisit: r.defisit||0};
    }
    const def = hitungDefisit(r.kebutuhan, r.volume);
    const sv = scoreVolumeTersedia(r.volume, mm.volMin, mm.volMax);
    const sq = scoreIndeksKualitas(r.kualitas, mm.kualMin, mm.kualMax);
    const sc = scoreKontinuitas(r.kontinuitas, mm.kontMin, mm.kontMax);
    const m1 = calculateM1Score(sv,sq,sc);
    const sk = scoreKebutuhanAir(r.kebutuhan, mm.kebMin, mm.kebMax);
    const sd = scoreDefisitKebutuhan(def, mm.defMin, mm.defMax);
    const sj = scoreJarakDistribusi(r.jarak, mm.jarMin, mm.jarMax);
    const m2 = calculateM2Score(sk,sd,sj);
    const s = 0.50*m1 + 0.50*m2;
    return {...r, defisit:def, scoreVolume:sv,scoreKualitas:sq,scoreKontinuitas:sc,scoreKebutuhan:sk,scoreDefisit:sd,scoreJarak:sj,m1,m2,s};
  });
  scoresReady = true;
}

function isBetterRanking(a,b){
  if(a.s !== b.s) return a.s > b.s;
  if(a.m1 !== b.m1) return a.m1 > b.m1;
  return a.id < b.id; // ID asc
}
function selectionSortRanking(arr){
  const a = arr.slice();
  for(let i=0;i<a.length-1;i++){
    let best=i;
    for(let j=i+1;j<a.length;j++){ if(isBetterRanking(a[j], a[best])) best=j; }
    if(best!==i){ const tmp=a[i]; a[i]=a[best]; a[best]=tmp; }
  }
  return a;
}
function linearSearchById(id){ const key=trim(id).toLowerCase(); return records.find(r=>r.id.toLowerCase()===key) || null; }
function linearSearchByNama(nama){ const key=trim(nama).toLowerCase(); return records.find(r=>r.nama.toLowerCase()===key) || null; }

function renderTable(){
  const tbody = document.querySelector('#dataTable tbody');
  tbody.innerHTML='';
  for(const r of records){
    const tr=document.createElement('tr');
    if(r.status!=='VALID') tr.className='row-bad';
    const cols=[r.id,r.nama,r.volume,r.kualitas,r.kontinuitas,r.kebutuhan,r.jarak,r.defisit??'',r.status,r.alasanStatus||'-', scoresReady&&r.status==='VALID'?fmt2(r.m1):'-', scoresReady&&r.status==='VALID'?fmt2(r.m2):'-', scoresReady&&r.status==='VALID'?fmt2(r.s):'-'];
    for(const c of cols){ const td=document.createElement('td'); td.textContent=c; tr.appendChild(td); }
    tbody.appendChild(tr);
  }
  document.getElementById('countInfo').textContent = `Total: ${records.length} | VALID: ${records.filter(r=>r.status==='VALID').length} | DATA_INCOMPLETE: ${records.filter(r=>r.status==='DATA_INCOMPLETE').length} | INVALID: ${records.filter(r=>r.status==='INVALID').length}`;
}
function renderRanking(){
  const box=document.getElementById('rankingBox');
  if(!scoresReady){ box.innerHTML='<p class="muted">Skor belum dihitung. Klik "Hitung Skor".</p>'; return; }
  const ranked = selectionSortRanking(records.filter(r=>r.status==='VALID'));
  let html = '<table class="table"><thead><tr><th>Rank</th><th>ID</th><th>Nama</th><th>M1</th><th>M2</th><th>S</th><th>Defisit</th></tr></thead><tbody>';
  ranked.forEach((r,i)=>{ html+=`<tr><td>${i+1}</td><td>${r.id}</td><td>${r.nama}</td><td>${fmt2(r.m1)}</td><td>${fmt2(r.m2)}</td><td>${fmt2(r.s)}</td><td>${fmt2(r.defisit)}</td></tr>`; });
  html+='</tbody></table>';
  const nonValid = records.filter(r=>r.status!=='VALID');
  html += '<h4>Record tidak masuk ranking</h4>';
  if(nonValid.length===0) html+='<p>Semua record VALID.</p>';
  else { html+='<ul>' + nonValid.map(r=>`<li><b>${r.id}</b> (${r.status}): ${r.alasanStatus||'-'}</li>`).join('') + '</ul>'; }
  box.innerHTML=html;
}

function showMsg(id, text, ok=true){ const el=document.getElementById(id); el.textContent=text; el.className = ok?'msg ok':'msg err'; }
function readForm(){
  return {
    id: trim(document.getElementById('f_id').value),
    nama: trim(document.getElementById('f_nama').value),
    volume: document.getElementById('f_volume').value,
    kualitas: document.getElementById('f_kualitas').value,
    kontinuitas: document.getElementById('f_kontinuitas').value,
    kebutuhan: document.getElementById('f_kebutuhan').value,
    jarak: document.getElementById('f_jarak').value,
    status:'VALID', origin:'SYNTHETIC', seed:42
  };
}
function fillForm(r){
  document.getElementById('f_id').value=r.id||''; document.getElementById('f_nama').value=r.nama||'';
  document.getElementById('f_volume').value=r.volume??''; document.getElementById('f_kualitas').value=r.kualitas??'';
  document.getElementById('f_kontinuitas').value=r.kontinuitas??''; document.getElementById('f_kebutuhan').value=r.kebutuhan??'';
  document.getElementById('f_jarak').value=r.jarak??'';
}

function resetData(){ records = JSON.parse(JSON.stringify(DATASET)); scoresReady=false; renderTable(); renderRanking(); showMsg('formMsg','Dataset direset ke 30 record awal (seed 42).',true); }
function doCalc(){ calculateScoresAll(); renderTable(); renderRanking(); showMsg('calcMsg',`Skor dihitung. VALID=${records.filter(r=>r.status==='VALID').length}. Hanya VALID masuk ranking.`,true); }

function doAdd(){
  const r = validateRecord(readForm());
  if(!trim(r.id)) { showMsg('formMsg','ID wajib diisi.',false); return; }
  if(records.some(x=>x.id.toLowerCase()===r.id.toLowerCase())) { showMsg('formMsg','ID sudah ada (duplikat ditolak).',false); return; }
  records.push(r); scoresReady=false; renderTable(); renderRanking();
  showMsg('formMsg',`Record ditambah. Status: ${r.status}${r.alasanStatus? ' ('+r.alasanStatus+')':''}. Hitung skor ulang untuk ranking.`, r.status==='VALID');
}
function doUpdate(){
  const r = validateRecord(readForm());
  const idx = records.findIndex(x=>x.id.toLowerCase()===r.id.toLowerCase());
  if(idx<0){ showMsg('formMsg','ID tidak ditemukan.',false); return; }
  records[idx]=r; scoresReady=false; renderTable(); renderRanking();
  showMsg('formMsg',`Record ${r.id} diubah. Status: ${r.status}${r.alasanStatus? ' ('+r.alasanStatus+')':''}.`, r.status==='VALID');
}
function doDelete(){
  const id = trim(document.getElementById('f_id').value);
  const idx = records.findIndex(x=>x.id.toLowerCase()===id.toLowerCase());
  if(idx<0){ showMsg('formMsg','ID tidak ditemukan.',false); return; }
  records.splice(idx,1); scoresReady=false; renderTable(); renderRanking();
  showMsg('formMsg',`Record ${id} dihapus.`,true);
}
function doSearch(){
  const mode=document.getElementById('searchMode').value;
  const key=document.getElementById('searchKey').value;
  const found = mode==='id' ? linearSearchById(key) : linearSearchByNama(key);
  const box=document.getElementById('searchResult');
  if(!found){ box.innerHTML='<p class="err">Data tidak ditemukan.</p>'; return; }
  const r = found;
  box.innerHTML = `<div class="card"><b>Ditemukan:</b> ${r.id} - ${r.nama}<br>Status: ${r.status} ${r.alasanStatus? '('+r.alasanStatus+')':''}<br>`+
    `Volume: ${r.volume} | Kualitas: ${r.kualitas} | Kontinuitas: ${r.kontinuitas} | Kebutuhan: ${r.kebutuhan} | Jarak: ${r.jarak} | Defisit: ${r.defisit??hitungDefisit(Number(r.kebutuhan||0),Number(r.volume||0))}`+
    (scoresReady&&r.status==='VALID' ? `<br>M1: ${fmt2(r.m1)} | M2: ${fmt2(r.m2)} | S: ${fmt2(r.s)}` : '<br><span class="muted">Skor belum dihitung / record non-VALID.</span>') + '</div>';
}

function loadSelected(){
  const id = trim(document.getElementById('selectId').value);
  const r = records.find(x=>x.id.toLowerCase()===id.toLowerCase());
  if(r) fillForm(r);
}

window.addEventListener('DOMContentLoaded', ()=>{
  records = records.map(validateRecord);
  renderTable(); renderRanking();
  document.getElementById('btnCalc').addEventListener('click', doCalc);
  document.getElementById('btnReset').addEventListener('click', resetData);
  document.getElementById('btnAdd').addEventListener('click', doAdd);
  document.getElementById('btnUpdate').addEventListener('click', doUpdate);
  document.getElementById('btnDelete').addEventListener('click', doDelete);
  document.getElementById('btnSearch').addEventListener('click', doSearch);
  document.getElementById('btnLoad').addEventListener('click', loadSelected);
});
