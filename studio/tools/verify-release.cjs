// Compare a baseline rebuild with the published Native 0.7 runtime manifest.
const fs = require('node:fs');
const path = require('node:path');
const crypto = require('node:crypto');
const repo = path.resolve(__dirname, '..');
const build = path.resolve(repo, process.argv[2] || 'native/run');
const csv = fs.readFileSync(path.join(repo, 'provenance/native-v0.7-runtime.csv'), 'utf8');
const sha = data => crypto.createHash('sha256').update(data).digest('hex');
const rows = csv.trim().split(/\r?\n/).slice(1).map(line => {
  const m = /^"([^"]+)","(\d+)","([A-Fa-f\d]+)"$/.exec(line);
  if (!m) throw new Error('Invalid runtime manifest row');
  return { path: m[1].replaceAll('\\', '/'), bytes: Number(m[2]), sha256: m[3].toLowerCase() };
}).filter(row => row.path !== 'Breakwater-TEST.ico');
const results = [];
for (const row of rows) {
  const data = fs.readFileSync(path.join(build, row.path));
  const actual = sha(data);
  if (data.length !== row.bytes) throw new Error('Rebuilt size differs: ' + row.path);
  if (actual !== row.sha256 && !row.path.endsWith('.exe')) throw new Error('Rebuilt asset differs: ' + row.path);
  results.push({ path: row.path, bytes: data.length, sha256: actual, publishedSHA256: row.sha256, byteIdentical: actual === row.sha256 });
}
const source = JSON.parse(fs.readFileSync(path.join(repo, 'provenance/original-source-manifest.json'), 'utf8'));
let sourceChecked = 0;
for (const entry of source) {
  if (!/\.(cpp|h|inc|cjs)$/.test(entry.path)) continue;
  if (sha(fs.readFileSync(path.join(repo, 'native', entry.path))) !== entry.sha256) throw new Error('Baseline source differs: ' + entry.path);
  sourceChecked++;
}
console.log(JSON.stringify({ sourceFilesIdenticalToInstalledWorkspace: sourceChecked, assetsByteIdentical: results.filter(x => !x.path.endsWith('.exe')).every(x => x.byteIdentical), files: results }, null, 2));
// Executable headers contain a link timestamp, so the separate reference-binary
// comparison described in BUILD.md is needed before claiming executable parity.
