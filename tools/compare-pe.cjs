// Usage: node tools/compare-pe.cjs rebuilt.exe published-reference.exe
// Only PE timestamp and image checksum are ignored; all code/data must match.
const fs = require('node:fs');
const crypto = require('node:crypto');
const [build, reference] = process.argv.slice(2);
if (!build || !reference) throw new Error('Provide rebuilt and reference Windows executables.');
const sha = data => crypto.createHash('sha256').update(data).digest('hex');
function normalise(data) {
  const copy = Buffer.from(data);
  const pe = copy.readUInt32LE(0x3c);
  if (copy.toString('ascii', pe, pe + 4) !== 'PE\0\0') throw new Error('Not a Windows PE file');
  copy.writeUInt32LE(0, pe + 8); // COFF TimeDateStamp
  copy.writeUInt32LE(0, pe + 24 + 64); // OptionalHeader.CheckSum
  return copy;
}
const a = fs.readFileSync(build), b = fs.readFileSync(reference);
const result = { bytes: a.length, referenceBytes: b.length, sha256: sha(a), referenceSHA256: sha(b), normalisedSHA256: sha(normalise(a)), referenceNormalisedSHA256: sha(normalise(b)), ignoredFields: ['COFF.TimeDateStamp', 'OptionalHeader.CheckSum'] };
result.codeAndDataIdentical = result.normalisedSHA256 === result.referenceNormalisedSHA256;
console.log(JSON.stringify(result, null, 2));
if (!result.codeAndDataIdentical) process.exitCode = 1;
