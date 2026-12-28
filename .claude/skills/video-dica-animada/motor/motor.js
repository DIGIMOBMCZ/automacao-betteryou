// Motor do vídeo-dica. Cada quadro nasce só do tempo: window.seek(t). Nada de relógio nem sorteio.
// render.mjs injeta window.DADOS = {roteiro: cenas.json, tempos: tempos.json, imagens: {nome: dataURI}}
const { roteiro: R, tempos: T, imagens: IMG } = window.DADOS;
const V = (R.formato || '9:16') === '9:16', W = V ? 1080 : 1920, H = V ? 1920 : 1080;
const palco = document.getElementById('palco');
palco.style.cssText = `width:${W}px;height:${H}px`;
for (const [k, v] of Object.entries(R.tema || {})) document.documentElement.style.setProperty('--' + k, v);

const lim = (x, a = 0, b = 1) => Math.min(b, Math.max(a, x));
const sai = x => 1 - Math.pow(1 - lim(x), 4);                 // chega rápido e freia
const entra = x => Math.pow(lim(x), 3);
const el = (cls, pai, html = '') => { const e = document.createElement('div'); e.className = cls; e.innerHTML = html; pai.append(e); return e; };
const esc = s => String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;');
const milhar = n => Math.round(n).toLocaleString('pt-BR');

// ---------- texto: *forte*  _serifa_  !GIGANTE!  "/" quebra linha ----------
const marca = { '*': 'forte', '_': 'serifa', '!': 'gig' };
function palavras(fala) {
  return fala.split('/').map(l => l.trim().split(/\s+/).filter(Boolean).map(p => {
    const m = p.match(/^([*_!])(.+)\1([.,:;?!…]*)$/);
    return m ? { t: m[2] + m[3], c: marca[m[1]] } : { t: p, c: 'n' };
  }));
}

// ---------- objetos: cada um devolve atualiza(tempo desde a entrada) ----------
const OBJ = {
  // {tipo:"janela", titulo, texto, cps}  tela que digita; **trecho** fica na cor de destaque
  janela(o, c, L) {
    c.style.width = L + 'px'; el('barraj', c, `<i></i><i></i><i></i> ${esc(o.titulo || '')}`);
    const m = el('mono', c), limpo = o.texto.replace(/\*\*/g, ''), cps = o.cps || 38;
    const pinta = n => { let i = 0, d = false, h = ''; for (const s of o.texto.split(/(\*\*)/)) { if (s === '**') { d = !d; continue; } const x = s.slice(0, Math.max(0, n - i)); i += s.length; h += d ? `<b>${esc(x)}</b>` : esc(x); } return h; };
    m.innerHTML = pinta(1e9) + '<span class="cur"></span>'; const alt = m.offsetHeight; m.style.height = alt + 'px';
    return t => { m.innerHTML = pinta(Math.floor((t - .2) * cps)) + `<span class="cur" style="opacity:${(t * 1.6 % 1) < .6 ? 1 : 0}"></span>`; return (t - .2) * cps < limpo.length; };
  },
  // {tipo:"numero", de, ate (ou "quadros" = total de quadros deste vídeo), prefixo, sufixo, rotulo, casas}
  numero(o, c, L) {
    c.classList.add('nu'); c.style.width = L + 'px'; if (o.ate === 'quadros') o.ate = Math.round(T.total * 30);
    const f = n => (o.prefixo || '') + (o.casas ? n.toFixed(o.casas).replace('.', ',') : milhar(n)) + (o.sufixo || '');
    const n = el('num', c, f(o.ate)); n.style.fontSize = '100px'; n.style.display = 'inline-block';
    n.style.fontSize = Math.min(330, 100 * L / n.offsetWidth * .97) + 'px'; n.style.color = 'var(--destaque)'; n.style.display = 'block';
    if (o.rotulo) el('rot', c, esc(o.rotulo)).style.marginTop = '18px';
    return t => { n.textContent = f((o.de || 0) + (o.ate - (o.de || 0)) * sai(t / (o.dur || 1.1))); };
  },
  // {tipo:"lista", itens:["Ideia","Roteiro"], em:[2,3]}  cada item entra na palavra indicada
  lista(o, c, L, tempoDe) {
    c.classList.add('nu'); c.style.width = L + 'px';
    const it = o.itens.map((x, i) => el('item', c, `<em>${i + 1}</em>${esc(x)}`)), t0 = o.itens.map((_, i) => o.passos ? tempoDe(o.passos[i]) : i * .35);
    return (t, abs) => it.forEach((e, i) => { const k = sai(((o.passos ? abs - t0[i] : t - t0[i]) + .06) / .32); e.style.opacity = k; e.style.transform = `translateX(${(1 - k) * 260}px) rotate(${(1 - k) * 5}deg)`; e.style.filter = `blur(${(1 - k) * 12}px)`; });
  },
  // {tipo:"imagem", arquivo:"print.png", rotulo, proporcao: altura/largura}
  imagem(o, c, L, _t, alturaMax) {
    const im = new Image(); im.src = IMG[o.arquivo]; const r = o.proporcao || 1.25, l = Math.min(L, alturaMax / r);
    c.style.width = l + 'px'; c.style.height = l * r + 'px'; c.dataset.meio = 1; im.style.cssText = 'width:100%;height:100%;object-fit:cover;display:block'; c.append(im);
    return t => { im.style.transform = `scale(${1.02 + .03 * t})`; };
  },
  // {tipo:"barras", dados:[["Antes",4],["Depois",13]], sufixo}
  barras(o, c, L) {
    c.style.width = L + 'px'; c.style.padding = '46px'; const mx = Math.max(...o.dados.map(d => d[1]));
    const bs = o.dados.map((d, i) => { const g = el('', c); g.style.marginBottom = '34px'; g.innerHTML = `<div class="rot" style="display:flex;justify-content:space-between"><span>${esc(d[0])}</span><span class="v"></span></div>`; const b = el('', g); b.style.cssText = `height:54px;border-radius:14px;margin-top:12px;background:${i === o.dados.length - 1 ? 'var(--destaque)' : '#ffffff45'}`; return [b, g.querySelector('.v'), d[1]]; });
    return t => bs.forEach(([b, v, n], i) => { const k = sai((t - .15 - i * .3) / .8); b.style.width = Math.max(1, 100 * n / mx * k) + '%'; v.textContent = String(+(n * k).toFixed(o.casas || 0)).replace('.', ',') + (o.sufixo || ''); });
  },
  // {tipo:"onda", palavras:["cada","palavra"]}  forma de onda com agulha
  onda(o, c, L) {
    c.style.width = L + 'px'; c.style.height = '360px'; const n = 58, bs = [...Array(n)].map((_, i) => { const b = el('', c), h = 34 + 225 * Math.abs(Math.sin(i * 1.7) * Math.sin(i * .37 + 1)); b.style.cssText = `position:absolute;left:${40 + i * (L - 80) / n}px;top:${180 - h / 2}px;width:${(L - 80) / n * .55}px;height:${h}px;border-radius:6px`; return b; });
    const ag = el('', c); ag.style.cssText = 'position:absolute;top:24px;width:5px;height:312px;background:var(--claro)';
    return t => { const k = lim(t / (o.dur || 2.4)); ag.style.left = 40 + k * (L - 80) + 'px'; bs.forEach((b, i) => { b.style.background = i / n < k ? 'var(--destaque)' : '#ffffff4a'; b.style.transform = `scaleY(${.8 + .2 * Math.sin(t * 9 + i)})`; }); };
  },
  // {tipo:"timeline", risca:8}  linha do tempo de edição; na palavra "risca" ela é riscada
  timeline(o, c, L, tempoDe) {
    c.style.width = L + 'px'; c.style.height = '520px'; el('barraj', c, '<i></i><i></i><i></i> ' + esc(o.titulo || 'editor'));
    const cor = ['#ffffff55', 'var(--traco)', '#ffffff38', 'var(--destaque)'], cl = [];
    for (let f = 0; f < 4; f++) for (let x = 0, k = 0; x < 92; k++) { const w = 9 + 17 * Math.abs(Math.sin(f * 5.1 + k * 2.3)), e = el('', c); e.style.cssText = `position:absolute;height:80px;border-radius:12px;top:${98 + f * 100}px;left:${3 + x}%;width:${Math.min(w, 94 - x)}%;background:${cor[(f + k) % 4]};opacity:.8`; cl.push(e); x += w + 1.2; }
    const ag = el('', c); ag.style.cssText = 'position:absolute;top:74px;width:6px;height:430px;background:#fff';
    const X = el('', c, `<svg width="${L}" height="520" style="position:absolute;inset:0"><g stroke="#ff4b3e" stroke-width="30" stroke-linecap="round"><path pathLength="1" d="M${L * .16} 90L${L * .84} 480"/><path pathLength="1" d="M${L * .84} 90L${L * .16} 480"/></g></svg>`), r = [...X.querySelectorAll('path')], tx = o.risca ? tempoDe(o.risca) : 1e9;
    r.forEach(q => q.style.strokeDasharray = '1 2');
    return (t, abs) => { ag.style.left = 6 + (abs * 17) % 86 + '%'; cl.forEach((e, i) => { e.style.transform = `translateX(${Math.sin(abs * 2 + i * 1.9) * 7}px)`; e.style.filter = abs > tx ? 'grayscale(1) brightness(.6)' : 'none'; }); r.forEach((q, i) => { const k = sai((abs - tx - i * .13) / .22); q.style.strokeDashoffset = 1 - k; q.style.opacity = k > .001 ? 1 : 0; }); };
  },
  // {tipo:"quadros", n:12}  folha de quadros do próprio vídeo sendo preenchida
  quadros(o, c, L) {
    c.classList.add('nu'); c.style.width = L + 'px'; const n = o.n || 15, k = 5, g = 18, l = (L - g * (k - 1)) / k;
    const q = [...Array(n)].map((_, i) => { const e = el('cartao', c); e.style.cssText = `border-radius:14px;border-width:2px;width:${l}px;height:${l * 1.15}px;left:${(i % k) * (l + g)}px;top:${Math.floor(i / k) * (l * 1.15 + g)}px`; const p = el('', e); p.style.cssText = `position:absolute;width:44%;height:24%;border-radius:8px;background:var(--destaque);left:${8 + 48 * i / n}%;top:${62 - 50 * Math.sin(i / (n - 1) * Math.PI)}%`; return e; });
    c.style.height = Math.ceil(n / k) * (l * 1.15 + g) + 'px';
    return t => q.forEach((e, i) => { const s = sai((t - i * .07) / .25); e.style.opacity = s; e.style.transform = `scale(${1.5 - .5 * s})`; });
  },
};

// ---------- monta as cenas ----------
const cenas = [], prontas = [];
R.cenas.forEach((c, i) => {
  const tp = T.cenas[i], raiz = el(`cena ${c.fundo || ['noite', 'gelo', 'mar', 'preto'][i % 4]}`, palco); raiz.style.zIndex = i;
  const fundo = el('fundo' + (c.grade ?? i % 2 ? ' grade' : ''), raiz), cam = el('cam', raiz), tx = el('texto', cam), lin = palavras(c.fala), ps = [];
  const larg = V ? W - 200 : c.obj ? W * .47 : W - 280;
  lin.forEach(l => { const d = el('linha', tx); l.forEach(p => { const s = document.createElement('span'); s.className = 'p ' + p.c; s.textContent = p.t; d.append(s); ps.push({ e: s, c: p.c, ...tp.palavras[ps.length] }); }); d.style.display = 'inline-block'; const w = d.offsetWidth; d.style.display = 'block'; const z = Math.min(1, larg / w); if (z < 1) { d.style.zoom = z; } });
  if (ps.length !== tp.palavras.length) throw Error(`cena ${i + 1}: ${ps.length} palavras na tela e ${tp.palavras.length} na voz`);
  const x0 = V ? 90 : 130, ha = tx.offsetHeight, topo = V ? 330 : 170; tx.style.left = x0 + 'px';
  const tempoDe = n => n ? tp.palavras[Math.min(n, tp.palavras.length) - 1].i : tp.i - 9;   // em:0 = já está na tela quando a cena abre
  const objs = [].concat(c.obj || []).map(o => {
    const box = el('obj', cam), cart = el('cartao', box), L = o.largura || (V ? W - 180 : W * .36);
    const livre = V ? 1540 - (topo + ha + 80) : H - 300, up = OBJ[o.tipo](o, cart, L, tempoDe, livre), h = cart.offsetHeight || parseFloat(cart.style.height), l = cart.offsetWidth;
    const z = Math.min(1, livre / h); box.style.zoom = z;
    const bx = V ? (cart.dataset.meio ? (W - l * z) / 2 : 90) : W * .57 + (W * .36 - l * z) / 2, by = V ? topo + ha + 80 : (H - h * z) / 2;
    box.style.left = bx / z + 'px'; box.style.top = by / z + 'px'; box.style.width = l + 'px'; box.style.height = h + 'px';
    return { box, z, y: by, fim: by + h * z, cart, up, t0: tempoDe(o.em ?? 1), lado: o.lado ?? (i % 2 ? 1 : -1), nu: cart.classList.contains('nu') };
  });
  let desce = 0;
  if (V && objs.length) { const fim = Math.max(...objs.map(o => o.fim)); desce = Math.max(0, (1540 - fim) * .5); for (const o of objs) o.box.style.top = (o.y + desce) / o.z + 'px'; }
  tx.style.top = (V ? (objs.length ? topo + desce : 860 - ha / 2) : (H - ha) / 2) + 'px';
  if (c.fonte) { const f = el('fonte', cam, 'fonte: ' + esc(c.fonte)); f.style.cssText = `left:${x0}px;top:${V ? 1560 : H - 90}px`; }
  cenas.push({ raiz, fundo, cam, ps, objs, base: raiz.className, vira: c.vira && { t: tempoDe(c.vira.em), cl: `cena ${c.vira.fundo}` }, capa: c.capa ?? i === 0, i: tp.i, f: tp.f, tr: c.entrada || ['zoom', 'lado', 'sobe'][i % 3] });
});
if (R.local) { const p = el('pin', palco, `<svg width="30" height="38" viewBox="0 0 24 30"><path fill="#e5322d" d="M12 0a12 12 0 0 0-12 12c0 9 12 18 12 18s12-9 12-18A12 12 0 0 0 12 0z"/><circle cx="12" cy="12" r="4.6" fill="#fff"/></svg>${esc(R.local)}`); p.style.cssText = V ? 'left:90px;top:190px' : 'left:130px;top:64px'; }

// ---------- um quadro ----------
const TR = .34, ANT = .14;      // a troca começa um pouco antes da primeira palavra
function troca(tipo, k, saindo) {
  const s = saindo ? -1 : 1, q = saindo ? entra(k) : 1 - sai(k);
  if (tipo === 'lado') return [`translateX(${s * q * W}px)`, q * 16];
  if (tipo === 'sobe') return [`translateY(${s * q * H}px)`, q * 16];
  return [`scale(${saindo ? 1 + q * .5 : 1 + q * .55})`, q * 14];
}
window.seek = t => {
  cenas.forEach((c, n) => {
    const prox = cenas[n + 1], a = n ? c.i - ANT : -1, b = prox ? prox.i - ANT + TR : 1e9, on = t >= a && t < b;
    c.raiz.style.visibility = on ? 'visible' : 'hidden'; if (!on) return;
    let tf = 'none', bl = 0, op = 1;
    if (n && t < a + TR) { [tf, bl] = troca(c.tr, (t - a) / TR, false); if (c.tr === 'zoom') op = lim((t - a) / .12); }
    else if (prox && t > prox.i - ANT) [tf, bl] = troca(prox.tr, (t - prox.i + ANT) / TR, true);
    c.raiz.style.transform = tf; c.raiz.style.filter = bl > .3 ? `blur(${bl.toFixed(2)}px)` : 'none'; c.raiz.style.opacity = op;
    const p = (t - c.i) / Math.max(1, c.f - c.i), sinal = n % 2 ? -1 : 1;
    // virada: no meio da frase o fundo troca e a câmera dá um passo à frente
    const virou = c.vira && t >= c.vira.t - .03, cls = virou ? c.vira.cl : c.base; if (c.raiz.className !== cls) c.raiz.className = cls;
    const passo = virou ? .035 + .06 * Math.exp(-(t - c.vira.t + .03) * 8) : 0;
    let soco = 0; for (const w of c.ps) if (w.c === 'gig' && t > w.i) soco = Math.max(soco, Math.exp(-(t - w.i) * 7));
    c.cam.style.transform = `translate(${sinal * (p - .5) * 26}px,${Math.sin(t * .9) * 7}px) scale(${1 + .03 * p + .035 * soco + passo}) rotate(${sinal * (p - .5) * .5}deg)`;
    c.fundo.style.transform = `translate(${-sinal * p * 60}px,${-p * 40}px)`;
    for (const w of c.ps) {
      const g = w.c === 'gig', k = sai((t - w.i + .06) / (g ? .26 : .3));
      if (c.capa) { const b = Math.exp(-Math.max(0, t - w.i) * 6) * (t > w.i - .06 ? 1 : 0); w.e.style.opacity = t < w.i - .06 ? .55 : 1; w.e.style.transform = `scale(${1 + b * (g ? .16 : .07)})`; w.e.style.filter = 'none'; continue; }
      w.e.style.opacity = t < w.i - .06 ? 0 : lim((t - w.i + .06) / .09);
      w.e.style.transform = g ? `scale(${1 + (1 - k) * .7})` : `translateY(${(1 - k) * 34}px)`; w.e.style.filter = k < .98 ? `blur(${(1 - k) * 16}px)` : 'none';
    }
    for (const o of c.objs) {
      const tl = t - o.t0 + .1, k = sai(tl / .5); o.cart.style.opacity = tl < 0 ? 0 : lim(tl / .14); if (tl < 0) continue;
      o.up(tl, t); const g = o.nu ? .35 : 1;
      o.cart.style.transform = `translateY(${(1 - k) * 190}px) rotateX(${(1 - k) * 30 + g * 3 * Math.sin(t * .8)}deg) rotateY(${o.lado * g * (9 - 5 * p) + (1 - k) * 18}deg) scale(${.86 + .14 * k})`; o.cart.style.filter = k < .97 ? `blur(${(1 - k) * 14}px)` : 'none';
    }
  });
};
Promise.all([document.fonts.ready, ...[...document.images].map(i => i.decode())]).then(() => { window.TAM = [W, H]; window.PRONTO = true; });
