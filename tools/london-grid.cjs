// Export the London QA grid from native --boroughs and --london-roads logs.
// Pass paths to london-inventory.dat, the road trace and a destination folder.
// --london-roads --grid-pass uses these same square IDs for the overhead views.
'use strict'
const fs = require('node:fs')
const path = require('node:path')
const [inventory, trace, destination] = process.argv.slice(2)
if (!destination) throw Error('Usage: node tools/london-grid.cjs london-inventory.dat roads.log output-directory')
const data = fs.readFileSync(inventory)
const log = fs.readFileSync(trace, 'utf8')
// LondonInventory::Owner has ten 32-bit members. An Area has five counters.
const start = 170000 * 40, side = 224, stride = 20
if (data.length !== start + side * side * stride) throw Error('Unexpected inventory layout')
if (!log.includes('LONDON ROAD PASS')) throw Error('Road checks incomplete')
const approaches = new Map()
for (const [, id, kind, x, z] of log.matchAll(/^LONDON ROAD OK id=(\d+) (drive|walk) xz=([-\d.]+)\/([-\d.]+)/gm)) {
  if (approaches.has(id)) throw Error('Repeated road approach ' + id)
  approaches.set(id, { id, kind, x: Number(x), z: Number(z) })
}
for (const [, id, name] of log.matchAll(/^LONDON WALK OK id=(\d+) side=-1 (?!minor )([^,\r\n]+?) pad=/gm)) {
  const approach = approaches.get(id)
  if (!approach || approach.name) throw Error('Inconsistent landing ' + id)
  approach.name = name
}
if (approaches.size !== 58) throw Error('Missing approaches')
const grid = ['zone,cell,x_min,z_min,x_max,z_max,road_rows,surfacing,original_plots,added_plots,detail_rows,approach_ids']
const sites = ['cell,id,name,x,z,kind']
for (let sector = 0; sector < 9; sector++) {
  const zone = 'ABC'[Math.floor(sector / 3)] + (sector % 3 + 1)
  for (let k = 0; k < 81; k++) {
    const cell = zone + '-' + String(k + 1).padStart(2, '0')
    const x = -5400 + 3600 * (sector % 3) + 400 * (k % 9)
    const z = -5400 + 3600 * Math.floor(sector / 3) + 400 * Math.floor(k / 9)
    const counts = [0, 0, 0, 0, 0]
    // Half-open bounds align to the 50 m inventory bins.
    for (let dz = 0; dz < 8; dz++) {
      for (let dx = 0; dx < 8; dx++) {
        const bin = (112 + z / 50 + dz) * side + 112 + x / 50 + dx
        for (let c = 0; c < counts.length; c++) counts[c] += data.readInt32LE(start + stride * bin + c * 4)
      }
    }
    const ids = []
    for (const a of approaches.values()) {
      if (!(a.x >= x && a.x < x + 400 && a.z >= z && a.z < z + 400)) continue
      if (!a.name) throw Error('Missing street name for ' + a.id)
      ids.push(a.id)
      sites.push([cell, a.id.padStart(2, '0'), a.name, a.x, a.z, a.kind].join(','))
    }
    grid.push([zone, cell, x, z, x + 400, z + 400, ...counts, ids.join(' ')].join(','))
  }
}
if (sites.length !== approaches.size + 1) throw Error('Approach outside survey')
fs.mkdirSync(destination, { recursive: true })
fs.writeFileSync(path.join(destination, 'London-grid.csv'), grid.join('\n') + '\n')
fs.writeFileSync(path.join(destination, 'Approaches.csv'), sites.join('\n') + '\n')
console.log(grid.length - 1, 'squares and', sites.length - 1, 'approaches')
