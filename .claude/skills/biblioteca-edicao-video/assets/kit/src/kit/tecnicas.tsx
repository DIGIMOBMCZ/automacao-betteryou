import React from 'react';
import {Easing, Img, staticFile, random} from 'remotion';
import {COR, SANS, Movel, ip, sai, entra, meio, useT, deriva} from './base';

const F = (s: string) => staticFile(s);
export const Foto: React.FC<{src: string; w: number; h: number; raio?: number; style?: React.CSSProperties}> = ({src, w, h, raio = 22, style}) => (
  <Img src={F(src)} style={{width: w, height: h, objectFit: 'cover', borderRadius: raio, display: 'block', ...style}} />
);
const Traco: React.FC<{d: string; k: number; w: number; h: number; esp?: number; cor?: string; o?: number}> = ({d, k, w, h, esp = 9, cor = '#fff', o = 1}) => (
  <svg width={w} height={h} viewBox={`0 0 ${w} ${h}`} style={{position: 'absolute', left: 0, top: 0, overflow: 'visible', opacity: k <= 0.001 ? 0 : o}}>
    <path d={d} pathLength={1} fill="none" stroke={cor} strokeWidth={esp} strokeLinecap="round" strokeLinejoin="round" strokeDasharray="1 1.2" strokeDashoffset={1 - k} />
  </svg>
);

/** T03 Relógio que dispara sobre um cartão; o número fica atrás da pessoa quando há recorte. */
export const RelogioCartao: React.FC<{src: string; recorte?: string; ini: number; conta: [number, number]; segundos: number; fim: number}> = ({src, recorte, ini, conta, segundos, fim}) => {
  const t = useT();
  const s = Math.round(ip(t, conta[0], conta[1], 0, segundos, Easing.in(Easing.quad)));
  const txt = `${Math.floor(s / 3600)}:${String(Math.floor(s / 60) % 60).padStart(2, '0')}:${String(s % 60).padStart(2, '0')}`;
  return (
    <Movel pose={(q) => ({x: ip(q, ini, ini + 0.5, 1100, 0) + ip(q, fim, fim + 0.25, 0, -1200, entra), y: 130 + deriva(q), s: ip(q, ini, fim, 1, 1.05, Easing.linear)})}>
      <div style={{position: 'relative', width: 760, height: 620, borderRadius: 26, overflow: 'hidden'}}>
        <Foto src={src} w={760} h={620} raio={0} style={{filter: `brightness(${ip(t, conta[0], conta[1], 0.8, 0.45)}) blur(${recorte ? 7 : 0}px)`, transform: 'scale(1.06)'}} />
        <div style={{position: 'absolute', top: 26, width: '100%', textAlign: 'center', fontFamily: SANS, fontWeight: 700, fontSize: 150, letterSpacing: '-0.04em', color: '#f4efe8', fontVariantNumeric: 'tabular-nums'}}>{txt}</div>
        <Traco w={760} h={620} d="M130 212 C300 200 480 206 630 214" k={ip(t, conta[1], conta[1] + 0.3, 0, 1)} esp={7} />
        {recorte ? <Img src={F(recorte)} style={{position: 'absolute', left: '50%', top: 150, width: 420, transform: 'translateX(-50%)'}} /> : null}
      </div>
    </Movel>
  );
};

/** T04 Vida pausada: cartões coloridos chegam em leque, ficam cinza com ícone de pausa, um a um, e despencam. */
export const Pausados: React.FC<{fotos: string[]; ini: number; pausa: number[]; fim: number}> = ({fotos, ini, pausa, fim}) => {
  const t = useT();
  const pos = [[-190, -30, -4], [190, 170, 3], [-90, 390, -2]];
  return <>{fotos.slice(0, 3).map((f, i) => {
    const [x, y, r] = pos[i], a = ini + i * 0.07, p = ip(t, pausa[i], pausa[i] + 0.12, 0, 1);
    return (
      <Movel key={i} pose={(q) => ({x: x + ip(q, a, a + 0.45, 1000, 0), y: y + deriva(q, 5, 0.3, i * 0.3) + ip(q, fim + i * 0.03, fim + 0.3 + i * 0.03, 0, 1300, entra), r, s: 1 + 0.05 * Math.sin(Math.PI * ip(q, pausa[i], pausa[i] + 0.22, 0, 1, Easing.linear))})}>
        <div style={{position: 'relative'}}>
          <Foto src={f} w={430} h={245} style={{filter: `grayscale(${p}) brightness(${1 - p * 0.5})`}} />
          <div style={{position: 'absolute', inset: 0, display: 'flex', gap: 16, alignItems: 'center', justifyContent: 'center', opacity: p, transform: `scale(${1.5 - p * 0.5})`}}>
            <i style={{width: 20, height: 78, background: '#fff', borderRadius: 4}} /><i style={{width: 20, height: 78, background: '#fff', borderRadius: 4}} />
          </div>
        </div>
      </Movel>);
  })}</>;
};

/** T05 Tira de filme: lâmina branca passa, corta e os pedaços ruins giram e caem; os bons se juntam. */
export const TiraCorte: React.FC<{src: string | string[]; ini: number; cortes: number[]; fim: number; n?: number; caem?: number[]}> = ({src, ini, cortes, fim, n = 5, caem = [1, 3]}) => {
  const t = useT(), w = 190, h = 330;
  const junta = cortes[cortes.length - 1] + 0.3;
  return <>{Array.from({length: n}).map((_, i) => {
    const c = caem.indexOf(i), cai = c >= 0 ? cortes[c % cortes.length] : 99;
    const bons = Array.from({length: n}).map((_, j) => j).filter((j) => !caem.includes(j));
    const x0 = (i - (n - 1) / 2) * (w + 6), x1 = c >= 0 ? x0 : (bons.indexOf(i) - (bons.length - 1) / 2) * w;
    return (
      <React.Fragment key={i}>
        <Movel pose={(q) => ({x: ip(q, ini, ini + 0.4, 0, x0) + ip(q, junta, junta + 0.3, 0, x1 - x0, meio), y: 150 + ip(q, cai, cai + 0.65, 0, 1200, Easing.in(Easing.quad)), r: ip(q, cai, cai + 0.65, 0, c % 2 ? -48 : 48, Easing.out(Easing.quad)), o: ip(q, ini, ini + 0.1, 0, 1) * ip(q, fim, fim + 0.12, 1, 0)})}>
          <Foto src={Array.isArray(src) ? src[i % src.length] : src} w={w} h={h} raio={12} />
        </Movel>
        {c >= 0 ? <div style={{position: 'absolute', left: `calc(50% + ${x0 - w / 2 - 3}px)`, top: `calc(50% + ${150 - h / 2 - 70}px)`, width: 6, height: h + 140, borderRadius: 3, background: '#fff', transformOrigin: 'top', transform: `scaleY(${ip(t, cai - 0.12, cai, 0, 1)})`, opacity: ip(t, cai + 0.05, cai + 0.25, 1, 0)}} /> : null}
      </React.Fragment>);
  })}</>;
};

/** T06 Carrossel em cilindro: gira com desaceleração, para na escolhida, o resto apaga e um traço à mão circula. */
export const Carrossel: React.FC<{fotos: string[]; ini: number; para: number; fim: number}> = ({fotos, ini, para, fim}) => {
  const t = useT(), w = 270, passo = 25, R = 660, n = fotos.length;
  const g = (q: number) => ip(q, ini, para, (n - 2) * passo, 0, Easing.out(Easing.cubic));
  const vel = Math.abs(g(t + 0.016) - g(t - 0.016)), ap = ip(t, para, para + 0.25, 0, 1);
  return (
    <div style={{position: 'absolute', left: '50%', top: 'calc(50% + 150px)', perspective: 1100, opacity: ip(t, ini, ini + 0.15, 0, 1) * ip(t, fim, fim + 0.15, 1, 0)}}>
      <div style={{transformStyle: 'preserve-3d', transform: `translateZ(${R - 60}px)`}}>
        {fotos.map((f, i) => {
          const a = (i - (n - 3)) * passo + g(t) - passo * 0; const some = Math.abs(a) > 62 ? 0 : 1 - Math.max(0, Math.abs(a) - 38) / 26;
          const eh = i === n - 3;
          return <div key={i} style={{position: 'absolute', left: -w / 2, top: -w / 2, transform: `rotateY(${a}deg) translateZ(${-R}px)`, opacity: some, filter: `blur(${eh ? vel * 1.2 : vel * 1.2 + ap * 9}px) brightness(${eh ? 1 : 1 - ap * 0.65})`}}>
            <Foto src={f} w={w} h={w} raio={20} /></div>;
        })}
      </div>
      <div style={{position: 'absolute', left: -190, top: -190, width: 380, height: 380}}>
        <Traco w={380} h={380} esp={10} k={ip(t, para, para + 0.4, 0, 1, meio)} d="M120 38 C230 14 336 26 346 110 C356 210 352 330 262 346 C160 360 46 356 34 262 C24 170 24 44 140 30" />
      </div>
    </div>
  );
};

/** T07 + T08 Recorte em camadas 3D: contorno branco, fundo apaga, camadas se separam, fotos entram atrás da cabeça e tudo volta. */
export const RecorteCamadas: React.FC<{fundo: string; recorte: string; fotos: string[]; ini: number; contorno: number; abre: number; fotosEm: number[]; fecha: number; fim: number; w?: number; h?: number}> =
  ({fundo, recorte, fotos, ini, contorno, abre, fotosEm, fecha, fim, w = 540, h = 720}) => {
    const t = useT();
    const ab = ip(t, abre, abre + 0.45, 0, 1) * ip(t, fecha, fecha + 0.4, 1, 0, meio);
    const ct = ip(t, contorno, contorno + 0.15, 0, 1) * ip(t, fecha - 0.25, fecha, 1, 0);
    const esc = ip(t, contorno + 0.15, contorno + 0.4, 0, 1) * ip(t, fotosEm[0] ?? fecha, (fotosEm[0] ?? fecha) + 0.4, 1, 0);
    const sombra = [[7, 0], [-7, 0], [0, 7], [0, -7], [5, 5], [-5, 5], [5, -5], [-5, -5]].map(([x, y]) => `drop-shadow(${x}px ${y}px 0 #fff)`).slice(0, 4).join(' ');
    return (
      <Movel pose={(q) => ({y: 220 + ip(q, fim, fim + 0.25, 0, -1950, entra), s: ip(q, ini, ini + 0.3, 0.9, 1), o: ip(q, ini, ini + 0.12, 0, 1)})}>
        <div style={{position: 'relative', width: w, height: h, perspective: 1300}}>
          <div style={{position: 'absolute', inset: 0, transformStyle: 'preserve-3d', transform: `rotateY(${ab * 24}deg)`}}>
            <div style={{position: 'absolute', inset: 0, transform: `translate3d(${-ab * 60}px,0,${-ab * 140}px)`}}>
              <Foto src={fundo} w={w} h={h} raio={26} style={{filter: `brightness(${1 - esc * 0.85}) blur(${ab * 3}px)`}} />
            </div>
            {fotos.map((f, i) => {
              const a = fotosEm[i], k = ip(t, a, a + 0.32, 0, 1), col = i % 2, lin = Math.floor(i / 2);
              return <div key={i} style={{position: 'absolute', left: 38 + col * 236, top: 50 + lin * 190, opacity: ip(t, a, a + 0.08, 0, 1), transform: `translate3d(${-ab * 20}px,${(1 - k) * -520}px,${-ab * 40}px) rotate(${(1 - k) * (col ? 24 : -24)}deg)`, filter: k < 0.97 ? `blur(${(1 - k) * 12}px)` : undefined}}><Foto src={f} w={228} h={180} raio={12} /></div>;
            })}
            <div style={{position: 'absolute', inset: 0, transform: `translate3d(${ab * 95}px,${ab * 14}px,${ab * 90}px)`, overflow: ab > 0.01 ? 'visible' : 'hidden', borderRadius: 26}}>
              <Foto src={recorte} w={w} h={h} raio={0} style={{filter: ct > 0.02 ? sombra.replace(/#fff/g, `rgba(255,255,255,${ct})`) : undefined}} />
            </div>
          </div>
        </div>
      </Movel>
    );
  };

/** T10 X de erro: dois traços riscam o cartão, ele escurece, tomba e cai. */
export const Erro: React.FC<{src: string; ini: number; risco: number; fim: number}> = ({src, ini, risco, fim}) => {
  const t = useT(), w = 520, h = 640;
  return (
    <Movel pose={(q) => ({y: 190 + ip(q, fim, fim + 0.42, 0, 1400, Easing.in(Easing.quad)), r: ip(q, fim, fim + 0.42, 0, 22, Easing.in(Easing.quad)), s: ip(q, ini, ini + 0.3, 0.88, 1) + 0.03 * Math.sin(Math.PI * ip(q, risco, risco + 0.2, 0, 1, Easing.linear)), o: ip(q, ini, ini + 0.1, 0, 1)})}>
      <div style={{position: 'relative', width: w, height: h}}>
        <Foto src={src} w={w} h={h} raio={26} style={{filter: `brightness(${ip(t, risco, risco + 0.3, 1, 0.38)}) saturate(${ip(t, risco, risco + 0.3, 1, 0.5)})`}} />
        <Traco w={w} h={h} esp={18} d={`M70 60 L${w - 70} ${h - 60}`} k={ip(t, risco, risco + 0.16, 0, 1)} />
        <Traco w={w} h={h} esp={18} d={`M${w - 70} 60 L70 ${h - 60}`} k={ip(t, risco + 0.15, risco + 0.31, 0, 1)} />
      </div>
    </Movel>
  );
};

/** T11 Mascote/ícone "que faz o trabalho": pulsa girando e viaja entre pontos-chave [tempo, x, y, escala]. Troque o desenho pelo logo da marca. */
export const Icone: React.FC<{rota: [number, number, number, number][]; fim: number; tam?: number}> = ({rota, fim, tam = 190}) => {
  const em = (q: number, k: 1 | 2 | 3) => { let v = rota[0][k]; for (let i = 1; i < rota.length; i++) v = q < rota[i][0] ? v : ip(q, rota[i][0], rota[i][0] + 0.38, v, rota[i][k], meio); return v; };
  return (
    <Movel style={{zIndex: 40}} pose={(q) => ({x: em(q, 1), y: em(q, 2), s: em(q, 3) * ip(q, rota[0][0], rota[0][0] + 0.35, 0, 1, Easing.out(Easing.back(1.8))) * ip(q, fim, fim + 0.18, 1, 0.001, entra) * (1 + deriva(q, 0.035, 1.1)), r: q * 40})}>
      <svg width={tam} height={tam} viewBox="-50 -50 100 100">{Array.from({length: 12}).map((_, i) => <rect key={i} x={-3.4} y={i % 2 ? -44 : -48} width={6.8} height={i % 2 ? 36 : 40} rx={3} fill={COR.acento} transform={`rotate(${i * 30})`} />)}</svg>
    </Movel>
  );
};

/** T12 Digitação com cursor. */
export const Digita: React.FC<{texto: string; ini: number; dur: number; fim: number; y?: number; tam?: number}> = ({texto, ini, dur, fim, y = 330, tam = 46}) => {
  const t = useT(), n = Math.floor(ip(t, ini, ini + dur, 0, texto.length, Easing.linear));
  if (t < ini || t > fim + 0.15) return null;
  const pisca = n < texto.length || Math.floor(t * 2.5) % 2 === 0;
  return <div style={{position: 'absolute', left: 0, right: 0, top: `calc(50% + ${y}px)`, display: 'flex', justifyContent: 'center', opacity: ip(t, fim, fim + 0.13, 1, 0)}}>
    <div style={{fontFamily: SANS, fontWeight: 500, fontSize: tam, letterSpacing: '-0.03em', color: '#fff', whiteSpace: 'pre'}}>{texto.slice(0, n)}<span style={{borderRight: `4px solid rgba(255,255,255,${pisca ? 1 : 0})`}} /><span style={{opacity: 0}}>{texto.slice(n)}</span></div></div>;
};

/** T14 + T16 Mural: o cartão do centro recua e revela dezenas em 3D; escurece para o texto ler; no fim explode para a câmera. */
export const Mural: React.FC<{fotos: string[]; ini: number; explode: number; cols?: number; lins?: number}> = ({fotos, ini, explode, cols = 7, lins = 7}) => {
  const t = useT(), w = 250, h = 380, g = 18;
  if (t < ini - 0.02 || t > explode + 0.4) return null;
  const s = ip(t, ini, ini + 0.9, 2.05, 1) , ex = ip(t, explode, explode + 0.36, 0, 1, entra);
  const esc = ip(t, ini + 0.1, ini + 0.45, 1, 0.28, meio);
  return (
    <div style={{position: 'absolute', left: '50%', top: '50%', perspective: 1500}}>
      <div style={{transformStyle: 'preserve-3d', transform: `scale(${s}) rotateX(${ip(t, ini, ini + 0.9, 0, 10)}deg) rotateZ(${ip(t, ini, ini + 0.9, 0, -4)}deg)`}}>
        {Array.from({length: cols * lins}).map((_, i) => {
          const c = i % cols - (cols - 1) / 2, l = Math.floor(i / cols) - (lins - 1) / 2, centro = c === 0 && l === 0, d = Math.hypot(c, l);
          const k = centro ? 1 : ip(t, ini + 0.02 + d * 0.05, ini + 0.4 + d * 0.05, 0, 1);
          const rola = (t - ini) * (c % 2 ? -26 : 26) * (centro ? 0 : 1), rz = (random('r' + i) - 0.5) * 24 * (1 - k);
          const x = c * (w + g) * (1 + (1 - k) * 0.35 + ex * 3.2), y = (l * (h + g) + (c % 2 ? 60 : 0) * (centro ? 0 : 1) + rola) * (1 + (1 - k) * 0.35 + ex * 3.2);
          const borra = (1 - k) * 14 + ex * 16;
          if (k <= 0.01) return null;
          return <div key={i} style={{position: 'absolute', left: -w / 2, top: -h / 2, opacity: k * (1 - ex), transform: `translate3d(${x}px,${y}px,${(1 - k) * 260 + ex * 500}px) rotate(${rz}deg)`, filter: `brightness(${centro ? ip(t, ini + 0.15, ini + 0.5, 1, 0.28, meio) : esc})${borra > 0.5 ? ` blur(${borra}px)` : ''}`}}><Foto src={fotos[(i * 5 + 3) % fotos.length]} w={w} h={h} raio={16} /></div>;
        })}
      </div>
    </div>
  );
};

/** T15 Odômetro: cada dígito é uma roda; as casas da esquerda travam primeiro. Pouse o último dígito na batida forte. */
export const Odometro: React.FC<{valor: string; ini: number; fim: number; some: number; y?: number; tam?: number}> = ({valor, ini, fim, some, y = 0, tam = 200}) => {
  const t = useT(), ds = valor.split(''), nd = ds.filter((c) => /\d/.test(c)).length; let j = 0;
  if (t < ini || t > some + 0.15) return null;
  return <div style={{position: 'absolute', left: 0, right: 0, top: `calc(50% + ${y}px)`, display: 'flex', justifyContent: 'center', fontFamily: SANS, fontWeight: 700, fontSize: tam, lineHeight: 1, letterSpacing: '-0.05em', color: '#fff', opacity: ip(t, ini, ini + 0.15, 0, 1) * ip(t, some, some + 0.13, 1, 0)}}>
    {ds.map((c, i) => {
      if (!/\d/.test(c)) return <span key={i} style={{whiteSpace: 'pre'}}>{c}</span>;
      const p = j++, tr = ini + (fim - ini) * (nd === 1 ? 1 : 0.55 + 0.45 * p / (nd - 1)), voltas = 10 * (2 + p);
      const v = (q: number) => ip(q, ini, tr, 0, voltas + Number(c), Easing.out(Easing.cubic)), a = v(t), vel = Math.abs(v(t + 0.016) - v(t - 0.016));
      return <span key={i} style={{display: 'inline-block', height: tam * 1.06, overflow: 'hidden', position: 'relative', width: tam * 0.6, maskImage: 'linear-gradient(transparent,#000 14%,#000 86%,transparent)', WebkitMaskImage: 'linear-gradient(transparent,#000 14%,#000 86%,transparent)'}}>
        <span style={{position: 'absolute', left: 0, top: 0, width: '100%', textAlign: 'center', transform: `translateY(${-(a % 10) * tam * 1.06}px)`, filter: vel > 0.06 ? `blur(${Math.min(9, vel * 9)}px)` : undefined}}>
          {[0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0].map((d, q) => <span key={q} style={{display: 'block', height: tam * 1.06, lineHeight: `${tam * 1.06}px`}}>{d}</span>)}</span></span>;
    })}</div>;
};

/** T17 Sublinhado à mão sob a palavra do CTA. */
export const Sublinha: React.FC<{ini: number; fim: number; x: number; y: number; w: number}> = ({ini, fim, x, y, w}) => {
  const t = useT();
  return <div style={{position: 'absolute', left: `calc(50% + ${x}px)`, top: `calc(50% + ${y}px)`, width: w, height: 30, opacity: ip(t, fim, fim + 0.13, 1, 0)}}><Traco w={w} h={30} esp={7} d={`M4 18 C${w * 0.3} 8 ${w * 0.7} 10 ${w - 4} 14`} k={ip(t, ini, ini + 0.25, 0, 1)} /></div>;
};
