// Expand the checked-in binary build inputs. Uses only Node's standard library.
const fs = require('node:fs');
const path = require('node:path');
const crypto = require('node:crypto');
const zlib = require('node:zlib');
const root = path.resolve(__dirname, '../native');
const entries = require('../native/asset-inputs.json');
const verify = process.argv.includes('--verify');
const sha = data => crypto.createHash('sha256').update(data).digest('hex');
let expanded = 0;
for (const entry of entries) {
  const target = path.join(root, entry.path);
  const stored = path.join(root, entry.stored);
  if (entry.stored !== entry.path && !fs.existsSync(target)) {
    const packed = fs.readFileSync(stored);
    if (sha(packed) !== entry.storedSHA256) throw new Error('Compressed input checksum mismatch: ' + entry.stored);
    const data = zlib.gunzipSync(packed);
    if (data.length !== entry.bytes || sha(data) !== entry.sha256) throw new Error('Expanded input checksum mismatch: ' + entry.path);
    fs.mkdirSync(path.dirname(target), { recursive: true });
    fs.writeFileSync(target, data, { flag: 'wx' });
    expanded++;
  }
  if (!fs.existsSync(target)) throw new Error('Missing asset input: ' + entry.path);
  if (verify) {
    const data = fs.readFileSync(target);
    if (data.length !== entry.bytes || sha(data) !== entry.sha256) throw new Error('Asset differs from the recorded input: ' + entry.path);
  }
}
console.log(`Asset inputs ready: ${entries.length} files, ${expanded} expanded${verify ? ', all SHA-256 checks passed' : ''}.`);
