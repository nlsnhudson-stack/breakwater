// Run after deliberately editing asset inputs; updates their committed representation.
const fs = require('node:fs');
const path = require('node:path');
const crypto = require('node:crypto');
const zlib = require('node:zlib');
const root = path.resolve(__dirname, '../native');
const manifest = path.join(root, 'asset-inputs.json');
const entries = JSON.parse(fs.readFileSync(manifest, 'utf8'));
const sha = data => crypto.createHash('sha256').update(data).digest('hex');
for (const entry of entries) {
  const data = fs.readFileSync(path.join(root, entry.path));
  entry.bytes = data.length;
  entry.sha256 = sha(data);
  const stored = entry.stored === entry.path ? data : zlib.gzipSync(data, { level: 9 });
  if (stored.length >= 100 * 1024 * 1024) throw new Error('Input exceeds GitHub file limit: ' + entry.stored);
  if (entry.stored !== entry.path) fs.writeFileSync(path.join(root, entry.stored), stored);
  entry.storedBytes = stored.length;
  entry.storedSHA256 = sha(stored);
}
fs.writeFileSync(manifest, JSON.stringify(entries, null, 2) + '\n');
console.log(`Updated ${entries.length} build-input records.`);
