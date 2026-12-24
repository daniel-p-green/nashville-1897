// Local-only static server (127.0.0.1). Optional ?slow and ?cut query switches on asset requests exist for the loading tests.
import http from 'node:http';import fs from 'node:fs';import path from 'node:path';import {fileURLToPath} from 'node:url';
const root=path.join(path.dirname(fileURLToPath(import.meta.url)),'..','web');const port=+(process.env.PORT||8197);
const types={'.html':'text/html; charset=utf-8','.js':'text/javascript','.wasm':'application/wasm','.bin':'application/octet-stream','.jpg':'image/jpeg','.webp':'image/webp','.css':'text/css'};
http.createServer((q,r)=>{const u=new URL(q.url,'http://x');let p=path.normalize(decodeURIComponent(u.pathname));if(p==='/')p='/index.html';const f=path.join(root,p);
  if(!f.startsWith(root+path.sep)||!fs.existsSync(f)||fs.statSync(f).isDirectory()){r.writeHead(404);return r.end('not found');}
  const b=fs.readFileSync(f);r.writeHead(200,{'content-type':types[path.extname(f)]||'application/octet-stream','content-length':b.length,'cache-control':'no-store'});
  if(u.searchParams.has('cut')){r.write(b.subarray(0,b.length>>1));return setTimeout(()=>q.socket.destroy(),60);}
  if(u.searchParams.has('slow')){let i=0;const n=Math.ceil(b.length/12);const t=setInterval(()=>{r.write(b.subarray(i,i+n));i+=n;if(i>=b.length){clearInterval(t);r.end();}},120);return;}
  r.end(b);}).listen(port,'127.0.0.1',()=>console.log(`Shoreline walk: http://127.0.0.1:${port}/`));
