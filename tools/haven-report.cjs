// Generate screenshots/Kingshaven/report.html from Verify-Kingshaven.ps1 traces.
'use strict';
const fs = require('node:fs');
const path = require('node:path');

const root = path.join(__dirname, '..');
const traceDir = path.join(root, 'native', 'traces');
const gallery = path.join(root, 'screenshots', 'Kingshaven');
const performanceFields = ['seconds', 'fps', 'cpu_submit_ms', 'gpu_ms', 'process_cores',
  'rssMiB', 'peakMiB', 'peakMoving', 'peakFlakes', 'events'];
const perfColumns = [
  ['seconds', 'Sample (s)', 2],
  ['fps', 'FPS', 2],
  ['cpu_submit_ms', 'CPU submit (ms)', 3],
  ['gpu_ms', 'GPU (ms)', 3],
  ['process_cores', 'CPU cores', 2],
  ['rssMiB', 'End RAM (MiB)', 1],
  ['peakMiB', 'Peak RAM (MiB)', 1],
  ['peakMoving', 'Peak moving rubble', 0],
  ['peakFlakes', 'Peak flakes', 0],
  ['events', 'FX events', 0]
];

const mainStages = {
  day: 'Day walk', dusk: 'Dusk walk', split: 'Split-screen walk', collapse: 'Heavy collapse'
};
const districtStages = {
  'homes-outside': 'Residential street', 'home-inside': 'House interior', retail: 'Retail interior',
  metro: 'Metro platform', airport: 'Airport', docks: 'Crown Docks', seafront: 'Seafront',
  bridge: 'Bridge', forest: 'Forest', aerial: 'Aerial', central: 'Central streets', office: 'Office interior',
  castle: 'Castle', mews: 'Mews', market: 'Market', farm: 'Farm', cathedral: 'Cathedral',
  'seaside-dusk': 'Seafront at dusk', 'port-dusk': 'Port at dusk', 'airport-dusk': 'Airport at dusk',
  dunley:'Dunley', langsett:'Langsett', crofts:'Smallholdings', village:'Elmwick', exchange:'Exchange Quarter', freight:'Freight yard', shopping:'Shopping quarter'
};
const switchTests = [
  ['raw', 'cache', 'collapse', 'Heavy collapse · rubble cache',
    'Caches contact surfaces and skips support scans when a floor needs no reevaluation. Both trials use the plain transition.'],
  ['corner-old', 'corner', 'corner', 'Pub corner · release effects',
    'Enables local dust and a joint-release cue during the same two-strike corner collapse.'],
  ['metro-old', 'metro', 'metro', 'Metro · portal culling',
    'Limits street geometry sent for the underground camera. The companion frames use the same tunnel pose.'],
  ['direct', 'normal', 'day', 'Day walk · compute culling',
    'Uses compute culling and indirect drawing in place of direct submission.'],
  ['unmerged', 'normal', 'day', 'Day walk · static masonry merging',
    'Combines eligible intact masonry rows before submission.'],
  ['uncached', 'normal', 'day', 'Day walk · street page residency',
    'Keeps streamed street pages resident across frames.'],
  ['reupload', 'normal', 'day', 'Day walk · persistent GPU uploads',
    'Reuses persistent street buffers across frames.']
];
const expected = new Map([
  ['4k', Object.keys(mainStages)], ['districts', Object.keys(districtStages)],
  ['plain', []], ['partial', []]
]);
for (const [a, b, stage] of switchTests) {
  expected.set(a, [stage]);
  expected.set(b, [stage]);
}

function readOptional(file) {
  try {
    return fs.readFileSync(file, 'utf8').replace(/^\uFEFF/, '');
  } catch (error) {
    if (error.code !== 'ENOENT') throw error;
    return '';
  }
}

function fields(line = '') {
  return Object.fromEntries([...line.matchAll(/(\w+)=(\S+)/g)].map(([, key, value]) => [
    key, key !== 'hash' && key !== 'digest' && /^-?\d+(?:\.\d+)?$/.test(value) ? Number(value) : value
  ]));
}

function stageRecords(lines, prefix) {
  const records = new Map();
  for (const line of lines.filter(line => line.startsWith(prefix + ' '))) {
    const row = fields(line);
    if (records.has(row.stage)) throw new Error('Duplicate ' + prefix + ' row for ' + row.stage);
    records.set(row.stage, row);
  }
  return records;
}

function readRun(name, stages) {
  const log = readOptional(path.join(traceDir, name + '.log'));
  const sha = readOptional(path.join(traceDir, name + '.sha')).trim().toLowerCase();
  const lines = log.trim().split(/\r?\n/);
  const find = prefix => lines.find(line => line.startsWith(prefix));
  const adapter = find('ADAPTER ')?.slice(8).trim();
  const run = {name, log, sha, adapter, issues: [], perf: new Map(), cache: new Map()};
  if (!log) run.issues.push('Trace missing');
  if (!/^[a-f0-9]{64}$/.test(sha)) run.issues.push('Verification SHA-256 missing or malformed');
  if (!log) return run;

  if (!lines.includes('EXIT complete')) run.issues.push('Engine completion marker missing');
  if (lines.some(line => /\b(?:ERROR |HAVEN BLOCKED|overflow=[1-9])/.test(line) ||
    (!line.startsWith('HAVEN LOCAL ') && /\bfailed=[1-9]/.test(line)))) {
    run.issues.push('Trace recorded an error, blocked route, overflow or failed check');
  }
  if (!stages) return run;

  const timed = stages.length > 0;
  const resolution = timed ? '3840 x 2160' : '1920 x 1080';
  if (!adapter?.split(' | ').includes(resolution)) {
    run.issues.push('Expected ' + resolution + ' in the adapter record');
  }
  if (!timed) {
    run.partial = fields(find('HAVEN PARTIAL owner='));
    run.transition = fields(find('HAVEN TRANSITION '));
    run.control = fields(find('HAVEN CONTROL '));
    if (!lines.includes('HAVEN PARTIAL PASS') ||
        !Number.isFinite(run.partial.intact_pct) || run.transition.plain !== Number(name === 'kh-plain')) {
      run.issues.push('Partial-collapse result or transition mode could not be confirmed');
    }
    return run;
  }

  if (!lines.some(line => /^HAVEN BENCH high=1\b/.test(line))) run.issues.push('High benchmark marker missing');
  if (!lines.some(line => /^RESULT .*\boverflow=0\s*$/.test(line))) run.issues.push('Completed benchmark result missing');
  run.result = fields(find('RESULT '));
  const configuration = fields(find('BELL READY '));
  for (const [mode, flag] of Object.entries({unmerged: 'merge', direct: 'compute', uncached: 'stream', reupload: 'persistent'})) {
    if (configuration[flag] !== Number(name !== 'kh-' + mode)) {
      run.issues.push('Unexpected renderer setting for ' + flag);
    }
  }
  if (log.includes('RUBBLE TEST raw=1 ') !== (name === 'kh-raw')) run.issues.push('Unexpected rubble mode');
  if (name === 'kh-metro-old' || name === 'kh-metro') {
    const shot = name === 'kh-metro-old' ? 'tube-untrimmed' : 'tube-culled';
    run.metro = fields(find('BELL SHOT ' + shot + ' '));
    if (!Number.isFinite(run.metro.count)) run.issues.push('Tunnel comparison frame missing');
  }

  try {
    run.perf = stageRecords(lines, 'BELL PERF');
    run.cache = stageRecords(lines, 'BELL CACHE');
  } catch (error) {
    run.issues.push(error.message);
    return run;
  }
  const badStages = stages.filter(stage => {
    const row = run.perf.get(stage);
    const upload = run.cache.get(stage)?.uploadedKB;
    return !row || performanceFields.some(key => !Number.isFinite(row[key]) || row[key] < 0) ||
      row.seconds <= 0 || row.fps <= 0 || !Number.isFinite(upload) || upload < 0;
  });
  if (badStages.length) run.issues.push('Missing or invalid measurements for ' + badStages.join(', '));
  if ([...run.perf.keys()].some(stage => !stages.includes(stage))) run.issues.push('Unexpected benchmark stages');
  return run;
}

for (const name of [
  'clutter','cars','review','menu','transit','motor-save','slots','save','fire','air','service',
  'original-maps','places','santa','bell-fire','bell-stream','bell-sound','bell-input','bell-impacts',
  'bell-car-settings','bell-fun','bell-plough','visibility06','persistence07','dense06','cinematic06',
  'fracture06','holiday','bell-motors',
  'boroughs-old','boroughs','thames','boats','showcase','respawn','cabin','london-old','london','boating','sailing'
]) expected.set(name, null);

const traceNames = fs.existsSync(traceDir) ? fs.readdirSync(traceDir)
  .filter(file => /^kh-[a-z0-9-]+\.log$/.test(file)).map(file => file.slice(0, -4)) : [];
const runNames = [...new Set([...expected.keys()].map(name => 'kh-' + name).concat(traceNames))];
const runs = new Map(runNames.map(name => [name, readRun(name, expected.get(name.slice(3)))]));
const runFor = shortName => runs.get('kh-' + shortName);
const main = runFor('4k');
const suiteIssues = [...expected.keys()].map(runFor).flatMap(run =>
  run.issues.map(issue => run.name + ' · ' + issue));
if (!main.issues.length) {
  const hash = require('node:crypto').createHash('sha256')
    .update(fs.readFileSync(path.join(root,'native','run','Breakwater-London.exe'))).digest('hex');
  if (hash !== main.sha) suiteIssues.push('Installed executable differs from timed build');
  for (const name of expected.keys()) {
    const run = runFor(name);
    if (!run.issues.length && run.sha !== main.sha) suiteIssues.push(run.name + ' · SHA-256 differs from kh-4k');
  }
}

const fmt = (value, decimals = 0) => Number.isFinite(value) ? value.toLocaleString('en-GB', {
  minimumFractionDigits: decimals, maximumFractionDigits: decimals
}) : '—';
const esc = value => String(value).replaceAll('&', '&amp;').replaceAll('<', '&lt;')
  .replaceAll('>', '&gt;').replaceAll('"', '&quot;');
const traceLink = (run, extension, label) => '<a href="../../native/traces/' +
  run.name + '.' + extension + '">' + esc(label) + '</a>';
const logLink = run => run.log ? traceLink(run, 'log', run.name) : '<code>' + run.name + '</code>';
const usable = run => run.issues.length === 0;
const issues = items => '<ul class="issues">' + items.map(item => '<li>' + esc(item) + '</li>').join('') + '</ul>';
const table = (columns, rows) => '<div class="table-scroll" role="region" aria-label="' + esc(columns[0]) +
  '" tabindex="0"><table><thead><tr>' + columns.map(label => '<th scope="col">' + esc(label) + '</th>').join('') +
  '</tr></thead><tbody>' + rows.map(([label, ...cells]) => '<tr><th scope="row">' + label + '</th>' +
    cells.map(cell => '<td>' + cell + '</td>').join('') + '</tr>').join('') + '</tbody></table></div>';

function performanceTable(run, stages) {
  if (!usable(run)) return issues(run.issues);
  return table(['Route', ...perfColumns.map(([, label]) => label)], Object.entries(stages).map(([stage, label]) => {
    const row = run.perf.get(stage);
    return [label, ...perfColumns.map(([key, , digits]) => fmt(row[key], digits))];
  }));
}

function comparisonIssues(a, b) {
  if (!usable(a) || !usable(b)) {
    return [a, b].filter(run => !usable(run)).map(run => run.name + ' · ' + run.issues.join(' · '));
  }
  const result = [];
  if (a.sha !== b.sha) result.push('Different executable SHA-256 values');
  if (a.adapter !== b.adapter) result.push('Different adapter records');
  return result;
}

function delta(before, after, digits, relative = false) {
  if (!Number.isFinite(before) || !Number.isFinite(after)) return '—';
  const difference = relative && before ? (after - before) / before * 100 : after - before;
  const magnitude = fmt(Math.abs(difference), relative ? 1 : digits);
  const sign = Number(magnitude.replaceAll(',', '')) ? (difference > 0 ? '+' : '−') : '';
  const change = sign + magnitude + (relative && before ? '%' : '');
  return fmt(before, digits) + ' <span aria-label="to">→</span> ' + fmt(after, digits) +
    '<small>Δ ' + change + '</small>';
}

function switchSection([older, newer, stage, heading, description]) {
  const a = runFor(older), b = runFor(newer);
  const problems = comparisonIssues(a, b);
  const left = a.perf.get(stage), right = b.perf.get(stage);
  const extra = [
    ['Uploaded (KiB/frame)', a.cache.get(stage)?.uploadedKB, b.cache.get(stage)?.uploadedKB, 1],
    ...(stage === 'metro' ? [['Rows in companion frame', a.metro?.count, b.metro?.count, 0]] : []),
    ...(['collapse', 'corner'].includes(stage) ? [
      ['Peak moving rubble', left?.peakMoving, right?.peakMoving, 0],
      ['Peak flakes', left?.peakFlakes, right?.peakFlakes, 0],
      ['FX events', left?.events, right?.events, 0]
    ] : [])
  ];
  const rows = [
    ['FPS', left?.fps, right?.fps, 2, true],
    ['CPU submit (ms)', left?.cpu_submit_ms, right?.cpu_submit_ms, 3],
    ['GPU (ms)', left?.gpu_ms, right?.gpu_ms, 3],
    ['End RAM (MiB)', left?.rssMiB, right?.rssMiB, 1],
    ['Peak RAM (MiB)', left?.peakMiB, right?.peakMiB, 1],
    ...extra
  ];
  const digests = ['collapse', 'corner'].includes(stage) && a.result?.hash && b.result?.hash ?
    '<p class="detail">Final physics digest <code>' + esc(a.result.hash) +
    '</code> → <code>' + esc(b.result.hash) + '</code></p>' : '';
  const captures = {
    'corner-old': [['before/partial-during.png', 'Plain transition'], ['partial-during.png', 'Local dust and shear cue']],
    raw: [['before/settled.png', 'Raw rubble'], ['cache-settled.png', 'Cached rubble']],
    'metro-old': [['tube-untrimmed.png', 'Portal culling disabled'], ['tube-culled.png', 'Portal culling enabled']]
  };
  const images = captures[older] ? '<div class="gallery">' + captures[older]
    .map(([file, label]) => photo(file, label)).join('') + '</div>' : '';
  return '<article class="comparison"><h3>' + heading + '</h3><p>' + description + '</p><p class="detail">' +
    logLink(a) + ' → ' + logLink(b) + '</p>' + (problems.length ? issues(problems) :
      table(['Metric', 'Before → After'], rows.map(([label, before, after, digits, relative]) => [
        label, delta(before, after, digits, relative)
      ])) + digests + images) + '</article>';
}

function partialSection() {
  const a = runFor('plain'), b = runFor('partial');
  const problems = comparisonIssues(a, b);
  const metrics = [
    ['control', 'panes_changed', 'Control strike · changed panes', 0],
    ['control', 'lost_posts', 'Control strike · lost posts', 0],
    ['partial', 'intact_pct', 'Upper structure retained (%)', 3],
    ['partial', 'intact', 'Intact upper rows', 0],
    ['partial', 'split', 'Split upper rows', 0],
    ['partial', 'gone', 'Lost upper rows', 0],
    ['partial', 'far_intact', 'Opposite corner posts intact', 0],
    ['partial', 'settled_upper', 'Settled upper fragments', 0],
    ['partial', 'moving_upper', 'Upper fragments still moving', 0],
    ['partial', 'next_changed', 'Changes to neighbouring shop', 0],
    ['partial', 'max_release_m', 'Largest release (m)', 3],
    ['transition', 'extra_dust', 'Added dust events', 0],
    ['transition', 'extra_shear', 'Added shear cues', 0],
    ['transition', 'crack_ms', 'First crack (ms)', 0],
    ['transition', 'shear_ms', 'First shear cue (ms)', 0],
    ['transition', 'rush_ms', 'First rushing debris cue (ms)', 0],
    ['transition', 'last_settle_ms', 'Last settlement cue (ms)', 0]
  ];
  const rows = metrics.map(([record, key, label, digits]) => [
    label, fmt(a[record]?.[key], digits), fmt(b[record]?.[key], digits)
  ]);
  rows.push(['Final physics digest', esc(a.partial?.digest ?? '—'), esc(b.partial?.digest ?? '—')]);
  const recordings = [
    ['before/corner.wav', 'Plain transition audio'], ['corner.wav', 'Current transition audio']
  ].filter(([file]) => fs.existsSync(path.join(gallery, file)));
  return '<p>A fixed 60 Hz sequence strikes a pane, then removes support at a corner of the pub. The paired tests measure the final structure and the order of audio cues. The 1080p capture records this sequence outside the 4K timed loop.</p>' +
    '<p class="detail">' + logLink(a) + ' → ' + logLink(b) + recordings.map(([file, label]) =>
      ' · <a href="' + file + '">' + label + '</a>').join('') + '</p>' +
    (problems.length ? issues(problems) : table(['Measure', 'Plain transition', 'Current transition'], rows) +
      '<div class="gallery">' + photo('before/partial-after.png', 'Plain transition · after settlement') +
      photo('partial-after.png', 'Current transition · after settlement') + '</div>');
}

function photo(file, caption) {
  const contents = fs.existsSync(path.join(gallery, file)) ?
    '<a href="' + file + '"><img src="' + file + '" alt="' + esc(caption) + '" loading="lazy"></a>' :
    '<p class="missing">Capture unavailable</p>';
  return '<figure>' + contents + '<figcaption>' + esc(caption) + '</figcaption></figure>';
}

function traceTable() {
  return table(['Trace files', 'Recorded evidence', 'Executable SHA-256'], [...runs.values()].map(run => [
    logLink(run),
    run.issues.length ? esc(run.issues.join(' · ')) :
      run.perf.size ? fmt(run.perf.size) + (run.perf.size === 1 ? ' timed stage' : ' timed stages') : 'Engine exit recorded',
    /^[a-f0-9]{64}$/.test(run.sha) ?
      traceLink(run, 'sha', run.sha.slice(0, 12) + '…') + ' <code class="digest">' + run.sha + '</code>' : '—'
  ]));
}

function frameIntervals(run) {
  const file=path.join(traceDir,run.name+'.csv');
  const frames=readOptional(file).trim().split(/\r?\n/);
  const columns=frames.shift().split(',');
  const data=frames.map(line=>line.split(','));
  const value=columns.indexOf('interval_ms'),group=columns.indexOf('stage'),moving=columns.indexOf('moving');
  const rows=[];
  for(const [stage,row] of run.perf){
    const values=data.filter(c=>c[group]===stage);
    if(values.length!==row.frames || value<0) { suiteIssues.push(stage+' frame count differs from timing trace');continue; }
    const summarise=(name,subset)=>{
      if(!subset.length)return;
      const timings=subset.map(c=>Number(c[value])).sort((a,b)=>a-b);
      const at=p=>fmt(timings[Math.ceil(p*timings.length)-1],2);
      rows.push([esc(name),timings.length,fmt(1000*timings.length/timings.reduce((a,b)=>a+b),2),
        at(.5),at(.95),at(.99),at(1),timings.filter(t=>t>1000/60).length]);
    };
    summarise(stage,values);
    if(stage==='collapse')summarise('Collapse with 1,000+ moving',values.filter(c=>Number(c[moving])>=1000));
  }
  return table(['View','Frames','FPS','Median ms','p95 ms','p99 ms','Longest ms','Over 16.67 ms'],rows);
}
const intervals=frameIntervals(main);
const ordinary = [...main.perf.values()].filter(row => row.stage !== 'collapse');
const district = runFor('districts');
const districtIntervals = frameIntervals(district);
const uses = readOptional(path.join(traceDir,'haven-map-survey.log')).split(/\r?\n/)
  .filter(line => line.startsWith('DISTRICT ')).map(line => {
    const row = fields(line);
    return [esc(line.split(' ')[1].replaceAll('-', ' ')),row.residential,row.retail_food_services,
       row.retail_kinds,row.offices,row.industry,row.other];
  });
const collapse = main.perf.get('collapse');
const brief = [
  ['Slowest main walk', usable(main) && ordinary.length ? fmt(Math.min(...ordinary.map(row => row.fps)), 2) + ' FPS' : '—'],
  ['Heavy collapse', usable(main) ? fmt(collapse?.fps, 2) + ' FPS' : '—'],
  ['District routes recorded', usable(district) ? fmt(district.perf.size) : '—']
];
const html = `<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>Kingshaven verification report</title>
<style>
:root{color-scheme:light;--ink:#1d302f;--muted:#526665;--teal:#115d57;--paper:#fbfaf5;--line:#d5dfd8;--pale:#edf3ef;--nav:#143733;--warm:#a35b33}
*{box-sizing:border-box}body{margin:0;background:var(--paper);color:var(--ink);font:16px/1.55 "Segoe UI",system-ui,sans-serif}
a{color:var(--teal);text-underline-offset:3px}a:focus-visible,[tabindex]:focus-visible{outline:2px solid #bb723b;outline-offset:3px}
header{background:var(--nav);color:white;padding:2.4rem max(4vw,calc((100vw - 1180px)/2)) 2.7rem;border-bottom:6px solid #bd8055}
header a{color:#d9f3e8}header p{color:#e0eee7;margin:0;max-width:70ch}nav{display:flex;align-items:center;justify-content:space-between;flex-wrap:wrap;gap:.8rem 1.5rem;margin-bottom:1.65rem}
nav a{font-weight:600}nav div{display:flex;gap:.8rem 1.15rem;flex-wrap:wrap}
h1,h2{font-family:Georgia,serif;letter-spacing:-.035em;line-height:1.08}h1{font-size:clamp(2.4rem,6vw,4.85rem);margin:0 0 .6rem;font-weight:500}
main{margin:auto;padding:2rem clamp(1rem,4vw,2.75rem) 3rem;max-width:1268px}section{margin:0 0 2.65rem;scroll-margin-top:1rem}
h2{font-size:clamp(1.75rem,4vw,2.55rem);margin:0 0 .65rem;font-weight:600}h3{font-size:1.08rem;line-height:1.3;margin:0 0 .45rem}p{margin:.4rem 0 .8rem}small,.detail{color:var(--muted);font-size:.86rem}
.brief{display:grid;grid-template-columns:repeat(auto-fit,minmax(175px,1fr));margin:0 0 2.6rem;border-top:1px solid var(--line);border-bottom:1px solid var(--line);gap:.7rem}
.brief div{padding:.8rem .25rem}.brief dt{color:var(--muted);font-size:.88rem}.brief dd{margin:.1rem 0;font:1.65rem Georgia,serif;color:var(--teal);font-variant-numeric:tabular-nums}
.gallery,.pairs{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:.85rem 1rem}
figure{margin:0;background:var(--pale);border:1px solid var(--line);border-radius:4px;overflow:hidden}
figure a{display:block}figure img{display:block;width:100%;aspect-ratio:16/9;object-fit:contain;background:#213b37}
figcaption{padding:.6rem .78rem;font-size:.88rem;font-weight:600}.missing{padding:1rem;color:var(--muted)}
.table-scroll{max-width:100%;overflow:auto;border:1px solid var(--line);border-radius:4px;margin:.8rem 0}
table{width:100%;border-collapse:collapse;font-size:.88rem;font-variant-numeric:tabular-nums;background:white}
thead{background:var(--pale);color:var(--teal)}th,td{padding:.45rem .7rem;border-bottom:1px solid #e1e9e4}
thead th{line-height:1.25;text-align:right;min-width:65px}thead th:first-child,tbody th{text-align:left}
tbody th{font-weight:600;min-width:105px}td{text-align:right;white-space:nowrap}
tbody tr:last-child>*{border-bottom:0}tbody tr:nth-child(even){background:#f7f9f7}
td small{display:inline-block;margin-left:.55rem;min-width:4.8ch;text-align:right}.comparison td{white-space:normal}
.comparison{padding:1rem;border:1px solid var(--line);border-top:3px solid #559386;background:white;border-radius:4px}
.comparison .table-scroll{margin-bottom:.65rem}.issues{padding:.6rem .75rem .6rem 1.9rem;background:#fff0e4;border-left:4px solid var(--warm)}
#sources td{text-align:left;white-space:normal}.digest{font-size:.74rem;overflow-wrap:anywhere}
.method{max-width:84ch}
@media (max-width:700px){.pairs,main>section>.gallery{grid-template-columns:1fr}}
@media print{header{padding:1rem;color:var(--ink);background:white}header p,header a{color:var(--ink)}main{padding:1rem}
  nav{display:none}.comparison,figure{break-inside:avoid}tbody tr{break-inside:avoid}.table-scroll{overflow:visible}
  table{font-size:8pt}th,td{padding:.25rem .4rem}thead th,tbody th{min-width:0}}
</style></head>
<body>
<header><nav aria-label="Report navigation"><a href="index.html">Kingshaven catalogue</a>
<div><a href="#performance">4K benchmarks</a><a href="#comparisons">A/B runs</a><a href="#sources">Trace files</a></div></nav>
<h1>Kingshaven verification</h1>
<p>Map comparisons and native-build measurements at 3840 × 2160. Each result links to the trace that recorded it.</p>
</header>
<main>
${suiteIssues.length ? '<section><h2>Evidence requiring review</h2>' + issues(suiteIssues) + '</section>' : ''}
<dl class="brief">${brief.map(([label, value]) => '<div><dt>' + label + '</dt><dd>' + value + '</dd></div>').join('')}</dl>
<section aria-labelledby="map-title"><h2 id="map-title">Map and skyline</h2>
<p>The straight-layout reference and current captures show the map at two scales.</p><div class="gallery">
${photo('straight/layout.png', 'Straight layout · map overview')}
${photo('layout.png', 'Current layout · map overview')}
${photo('straight/skyline-day.png', 'Straight layout · daytime skyline')}
${photo('skyline-day.png', 'Current layout · daytime skyline')}
${photo('centre.png', 'Land use · central districts')}${photo('city-dusk.png','Jubilee Bridge and Exchange Quarter · sunset')}
${photo('dunley.png','Dunley')}${photo('langsett.png','Langsett')}
${photo('before-freight/dockyard-day.png','Customs yard · earlier build')}${photo('dockyard-day.png','Customs yard · working depots')}
${photo('sparse/castle-day.png','Redcliff · old city hill')}${photo('castle-fell.png','Redcliff · northern fell')}
${photo('alder-farm.png','Alder Farm')}${photo('pond.png','Elmwick village')}
${photo('before/jet-damage.png','Aircraft · earlier damage pass')}${photo('air-damage-close.png','Aircraft · current skin and torn edges')}
</div>
</section>
<section><h2>What each district contains</h2>
<p>The survey counts each building once using its first piece of geometry. The six sample areas vary in size. They exclude landmark and street furniture owners, including the separately modelled freight depots. The shop column includes food, garages and services. The other column includes hotels and civic buildings.</p>
${uses.length ? table(['Survey area','Homes and blocks','Shops and services','Shop types','Offices','Industry','Other'],uses) +
 '<p><a href="../../native/traces/haven-map-survey.log">Survey boundaries and road connectivity</a></p>' : '<p>Run New-KingshavenPlan.ps1 to generate the land use survey.</p>'}
<div class="gallery">${photo('shopping-day.png','High Street towards Buttermarket')}${photo('exchange-day.png','Exchange offices above the quays')}${photo('bonded-yard.png','Crown Docks freight access')}${photo('city-day.png','Jubilee Bridge')}</div>
</section>
<section id="performance"><h2>Main benchmark</h2>
<p>Three walks followed by the heavy collapse. The verifier requests about six seconds per stage. ${logLink(main)}</p>
${performanceTable(main, mainStages)}
<h3>Frame pacing</h3>
<p>Longer intervals mean a slower frame. The additional collapse row includes only frames with at least 1,000 moving bodies. ${traceLink(main, 'csv', 'Individual frame timings')}</p>
${intervals}
<div class="gallery">${photo('two-player.png','Two players on separate streets')}${photo('heavy-impact.png','Three adjacent shopfronts at impact')}${photo('heavy-intact.png','The same view before the trigger')}${photo('settled.png','End of the timed collapse')}</div>
</section>
<section><h2>District benchmarks</h2>
<p>Twenty-seven scripted camera routes with about three seconds of timing per route. ${logLink(district)}</p>
${performanceTable(district, districtStages)}
<details><summary>Frame times by district</summary>${districtIntervals}${traceLink(district,'csv','District timings')}</details>
</section>
<section id="comparisons"><h2>4K switch comparisons</h2>
<p>Each pair uses the same executable with the named change disabled and enabled. The day-walk comparisons share one normal run. The arrows show disabled → enabled. Δ is the change in the metric’s units, with FPS expressed as a percent of its disabled value.</p>
<div class="pairs">${switchTests.map(switchSection).join('')}</div>
</section>
<section><h2>Pub corner · structure and audio</h2>
${partialSection()}
</section>
<section class="method"><h2>How the runs were measured</h2>
<p>The test warms each view for 24 frames, then runs a scripted camera with simulation targeting 60 ticks per second. The split stage presents two views in the 4K viewport. FPS divides rendered frames by elapsed wall time including the frame fence and buffer swap. CPU submit is main-thread wall time through simulation, visibility, draw collection and submission. GPU time is the OpenGL timer query around the scene and HUD, so CPU and GPU work can overlap.</p>
<p>CPU cores are process CPU time divided by elapsed time. RAM is the process’s resident working set at the end of each stage. Peak RAM is sampled at entry, every 16 frames and at exit. The rubble column counts the most moving bodies in one measured frame. The flakes column counts the most active GPU flakes in one frame. FX events accumulate over the stage.</p>
<p>Collapse FPS averages the burst and settlement together. The short scripted runs cover one hardware and driver configuration. Live play and repeat-run variation are outside this report. Small A/B changes can reflect run-to-run variation. The layout images are visual references from separate captures.</p>
${main.adapter ? '<p class="detail">Main benchmark adapter · ' + esc(main.adapter) + '</p>' : ''}
</section>
<section id="sources"><h2>Verification traces</h2>
<p>The verifier writes an executable SHA-256 sidecar after a completed trial. The A/B tables require matching sidecars and adapter records. Trace links open the local logs beside this checkout.</p>
${traceTable()}
</section>
</main></body></html>
`;
fs.mkdirSync(gallery, {recursive: true});
const output = path.join(gallery, 'report.html');
fs.writeFileSync(output, html);
console.log(path.relative(root, output));
if (suiteIssues.length) {
  for (const issue of suiteIssues) console.error(issue);
  process.exitCode = 1;
}
