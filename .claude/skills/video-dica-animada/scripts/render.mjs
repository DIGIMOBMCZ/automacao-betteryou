// node render.mjs <pasta-do-video> final            -> <pasta>/saida/quadros/00000.jpg ...
// node render.mjs <pasta-do-video> ver 0.5 2 3.1    -> <pasta>/saida/ver_0.5.jpg ... (quadros soltos, em segundos)
import { createRequire } from 'module'; import fs from 'fs'; import path from 'path'; import { fileURLToPath } from 'url';
const { chromium } = createRequire(import.meta.url)('playwright');
const [, , pasta, modo, ...ts] = process.argv, FPS = 30, motor = path.join(path.dirname(fileURLToPath(import.meta.url)), '../motor');
const ler = f => JSON.parse(fs.readFileSync(path.join(pasta, f), 'utf8')), roteiro = ler('cenas.json'), tempos = ler('tempos.json'), imagens = {};
for (const c of roteiro.cenas) for (const o of [].concat(c.obj || [])) if (o.arquivo) imagens[o.arquivo] = `data:image/${path.extname(o.arquivo).slice(1).replace('jpg', 'jpeg')};base64,` + fs.readFileSync(path.join(pasta, 'imagens', o.arquivo)).toString('base64');
const saida = path.join(pasta, 'saida'), V = (roteiro.formato || '9:16') === '9:16', vp = V ? { width: 1080, height: 1920 } : { width: 1920, height: 1080 };
const lista = modo === 'final' ? [...Array(Math.round(tempos.total * FPS)).keys()] : ts.map(Number), N = modo === 'final' ? 4 : 1;
if (modo === 'final') fs.rmSync(path.join(saida, 'quadros'), { recursive: true, force: true });
fs.mkdirSync(path.join(saida, 'quadros'), { recursive: true });
let erro = 0;
await Promise.all([...Array(N)].map(async (_, w) => {
  const b = await chromium.launch(), p = await b.newPage({ viewport: vp }); p.on('pageerror', e => { console.error('ERRO', e.message); erro = 1; });
  await p.addInitScript(d => { window.DADOS = d; }, { roteiro, tempos, imagens }); await p.goto('file://' + path.resolve(motor, 'index.html'));
  await p.waitForFunction('window.PRONTO', null, { timeout: 15000 });
  for (let i = w; i < lista.length; i += N) { const x = lista[i]; await p.evaluate(t => seek(t), modo === 'final' ? x / FPS : x); await p.screenshot({ type: 'jpeg', quality: 93, path: path.join(saida, modo === 'final' ? `quadros/${String(x).padStart(5, '0')}.jpg` : `ver_${x}.jpg`) }); }
  await b.close();
}));
console.log(erro ? 'com erro' : 'ok', lista.length, 'quadros'); process.exit(erro);
