#!/usr/bin/env node
// Renderiza uma página HTML animada em MP4, quadro a quadro.
// A página precisa expor: window.DURACAO (segundos) e window.seek(t) (pode ser async).
// Uso: node render.mjs pagina.html saida.mp4 [--fps 60] [--w 1080] [--h 1920] [--audio trilha.wav] [--abas 4]
//      node render.mjs pagina.html pasta/ --quadros 0.5,3,7.2     (só imagens, para revisar rápido)
import { createServer } from 'node:http';
import { createRequire } from 'node:module';
import { execFileSync, spawn } from 'node:child_process';
import { once } from 'node:events';
import { mkdirSync, readFileSync } from 'node:fs';
import path from 'node:path';

const args = process.argv.slice(2);
const opt = {}, pos = [];
for (let i = 0; i < args.length; i++) args[i].startsWith('--') ? (opt[args[i].slice(2)] = args[++i]) : pos.push(args[i]);
const [html, saida] = pos;
if (!html || !saida) { console.error('Uso: node render.mjs pagina.html saida.mp4 [--fps 60 --w 1080 --h 1920 --audio x.wav]'); process.exit(1); }
const fps = +(opt.fps ?? 60), w = +(opt.w ?? 1080), h = +(opt.h ?? 1920), abas = +(opt.abas ?? 4);

let chromium;
try { ({ chromium } = createRequire(import.meta.url)('playwright')); }
catch { ({ chromium } = createRequire(path.join(execFileSync('npm', ['root', '-g']).toString().trim(), 'x.js'))('playwright')); }

// Servidor local: módulos ES (Three.js) e fontes não carregam por file://
const raiz = path.resolve(opt.raiz ?? path.dirname(html));
const tipos = { '.html': 'text/html', '.js': 'text/javascript', '.mjs': 'text/javascript', '.css': 'text/css', '.svg': 'image/svg+xml', '.json': 'application/json', '.woff2': 'font/woff2', '.jpg': 'image/jpeg', '.png': 'image/png', '.webp': 'image/webp' };
const srv = createServer((q, r) => {
  const f = path.join(raiz, decodeURIComponent(new URL(q.url, 'http://x').pathname));
  if (!f.startsWith(raiz + path.sep)) return r.writeHead(403).end();
  try { const b = readFileSync(f); r.writeHead(200, { 'content-type': tipos[path.extname(f)] ?? 'application/octet-stream' }).end(b); }
  catch { r.writeHead(404).end(); }
});
await new Promise(ok => srv.listen(0, '127.0.0.1', ok));
const url = `http://127.0.0.1:${srv.address().port}/${encodeURI(path.relative(raiz, path.resolve(html)))}`;

const nav = await chromium.launch();
const problemas = new Set();
const parar = async msg => { console.error(msg); await nav.close(); srv.close(); process.exit(1); };
async function abrir() {
  const p = await nav.newPage({ viewport: { width: w, height: h } });
  p.on('pageerror', e => problemas.add(e.message));
  p.on('response', r => { if (r.status() >= 400 && !r.url().endsWith('favicon.ico')) problemas.add(`${r.status()} ${r.url()}`); });
  p.on('requestfailed', r => problemas.add(`não carregou: ${r.url()}`));
  await p.goto(url, { waitUntil: 'networkidle' });
  await p.evaluate(() => document.fonts.ready);
  return p;
}
const foto = async (p, t, arq) => {
  await p.evaluate(t => window.seek(t), t);
  return p.screenshot({ path: arq, type: 'jpeg', quality: 95 });
};

const p0 = await abrir();
if (problemas.size) await parar('Erros na página:\n' + [...problemas].join('\n'));
const dur = await p0.evaluate(() => typeof window.seek === 'function' ? window.DURACAO : 0);
if (!(dur > 0)) await parar('A página precisa definir window.DURACAO e window.seek(t).');

if (opt.quadros) {
  mkdirSync(saida, { recursive: true });
  for (const t of opt.quadros.split(',')) await foto(p0, +t, path.join(saida, `t${t}.jpg`));
} else {
  mkdirSync(path.dirname(path.resolve(saida)), { recursive: true });
  const total = Math.round(dur * fps);
  const a = ['-v', 'error', '-y', '-f', 'image2pipe', '-c:v', 'mjpeg', '-framerate', String(fps), '-i', '-'];
  if (opt.audio) a.push('-i', opt.audio, '-af', 'apad', '-c:a', 'aac', '-b:a', '192k');
  a.push('-t', String(total / fps), '-vf', 'scale=out_color_matrix=bt709:out_range=tv,format=yuv420p',
    '-colorspace', 'bt709', '-color_primaries', 'bt709', '-color_trc', 'bt709',
    '-c:v', 'libx264', '-crf', '17', '-preset', 'medium', '-movflags', '+faststart', saida);
  const ff = spawn('ffmpeg', a, { stdio: ['pipe', 'inherit', 'inherit'] });
  const fim = once(ff, 'close');
  let caiu = false;
  ff.stdin.on('error', () => { caiu = true; });
  // Cada aba faz 1 quadro por rodada; a rodada entra no ffmpeg na ordem certa.
  const paginas = [p0, ...await Promise.all(Array.from({ length: abas - 1 }, abrir))];
  for (let i = 0; i < total && !caiu && !problemas.size; i += paginas.length) {
    const rodada = await Promise.all(paginas.slice(0, total - i).map((p, k) => foto(p, (i + k) / fps)));
    for (const b of rodada) if (!ff.stdin.write(b)) await Promise.race([once(ff.stdin, 'drain').catch(() => {}), fim]);
  }
  ff.stdin.end();
  const [codigo] = await fim;
  if (codigo !== 0) await parar('O ffmpeg falhou.');
}
await nav.close(); srv.close();
if (problemas.size) { console.error('Erros durante o render:\n' + [...problemas].join('\n')); process.exit(1); }
console.log('Pronto:', saida);
