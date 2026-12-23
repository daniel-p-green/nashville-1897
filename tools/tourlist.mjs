// Prints the stops as a "tour" list for the native renderer, so every stop can be photographed without a browser.
import fs from 'node:fs';import vm from 'node:vm';const w={};vm.runInNewContext(fs.readFileSync(new URL('../web/places.js',import.meta.url),'utf8'),{window:w,Math});
for(const p of w.PLACES)if(p.eye)console.log(p.id,...p.eye,...p.look,0,p.up,.78);
