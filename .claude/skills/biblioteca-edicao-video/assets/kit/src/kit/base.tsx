// Base do kit: tempo em segundos, easing, desfoque de movimento por velocidade, palco e texto.
import React, {useId} from 'react';
import {AbsoluteFill, Easing, interpolate, useCurrentFrame, useVideoConfig} from 'remotion';
import '@fontsource/inter/700.css';
import '@fontsource/inter/500.css';
import '@fontsource/instrument-serif/400-italic.css';

export const COR = {fundo: '#0b0a0b', brilho: '#161415', texto: '#ffffff', acento: '#e0674f'};
export const SANS = 'Inter';
export const SERIFA = 'Instrument Serif';

export const useT = () => useCurrentFrame() / useVideoConfig().fps;
export const sai = Easing.out(Easing.exp); // chegada: rápida e assenta
export const entra = Easing.in(Easing.cubic); // saída: acelera e some
export const meio = Easing.inOut(Easing.cubic);

/** Interpola em segundos, sempre travado nas pontas. */
export const ip = (t: number, a: number, b: number, de: number, para: number, e: (n: number) => number = sai) =>
  b <= a ? (t >= a ? para : de)
    : interpolate(t, [a, b], [de, para], {easing: e, extrapolateLeft: 'clamp', extrapolateRight: 'clamp'});

export type Pose = {x?: number; y?: number; s?: number; r?: number; o?: number; ry?: number; rx?: number; z?: number; b?: number};

/**
 * Move um elemento por uma função do tempo e aplica desfoque direcional proporcional à velocidade.
 * É esse borrão que dá a sensação de movimento real: parado = nítido, rápido = borrado.
 */
export const Movel: React.FC<{pose: (t: number) => Pose; children: React.ReactNode; style?: React.CSSProperties; borrao?: number; max?: number}> =
  ({pose, children, style, borrao = 0.24, max = 34}) => {
    const t = useT();
    const {fps} = useVideoConfig();
    const id = 'mb' + useId().replace(/[^a-zA-Z0-9]/g, '');
    const h = 0.5 / fps;
    const p = pose(t), a = pose(t - h), d = pose(t + h);
    const v = (k: 'x' | 'y') => Math.min(max, Math.abs((d[k] ?? 0) - (a[k] ?? 0)) * borrao);
    const esc = Math.min(max / 2, Math.abs((d.s ?? 1) - (a.s ?? 1)) * 60);
    const bx = v('x') + esc + (p.b ?? 0), by = v('y') + esc + (p.b ?? 0);
    const usa = bx > 0.4 || by > 0.4;
    if ((p.o ?? 1) <= 0.001) return null;
    return (
      <div style={{position: 'absolute', left: '50%', top: '50%', width: 0, height: 0, transformStyle: 'preserve-3d', ...style,
        opacity: p.o ?? 1,
        transform: `translate3d(${p.x ?? 0}px,${p.y ?? 0}px,${p.z ?? 0}px) rotateY(${p.ry ?? 0}deg) rotateX(${p.rx ?? 0}deg) rotate(${p.r ?? 0}deg) scale(${p.s ?? 1})`}}>
        {usa ? <svg width={0} height={0} style={{position: 'absolute'}}><filter id={id} x="-60%" y="-60%" width="220%" height="220%"><feGaussianBlur stdDeviation={`${bx} ${by}`} /></filter></svg> : null}
        <div style={{position: 'absolute', transform: 'translate(-50%,-50%)', filter: usa ? `url(#${id})` : undefined}}>{children}</div>
      </div>
    );
  };

export const Palco: React.FC<{children: React.ReactNode}> = ({children}) => (
  <AbsoluteFill style={{background: `radial-gradient(ellipse at 50% 55%, ${COR.brilho} 0%, ${COR.fundo} 65%)`, overflow: 'hidden', perspective: 1600}}>{children}</AbsoluteFill>
);

/**
 * Texto palavra a palavra. Marque *assim* o que vai em serifa itálica (a palavra de peso) e use / para quebrar linha.
 * tempos: segundo exato em que cada palavra é FALADA. A palavra entra ~0,05 s antes, subindo e desembaçando em 0,2 s.
 */
export const Texto: React.FC<{frase: string; tempos: number[]; fim: number; y?: number; tam?: number; sombra?: boolean}> =
  ({frase, tempos, fim, y = -560, tam = 78, sombra}) => {
    const t = useT();
    let n = 0, it = false;
    const linhas = frase.split('/').map((l) => l.trim().split(/\s+/).map((bruta) => {
      if (bruta.startsWith('*')) it = true;
      const serifa = it;
      if (/\*[.,!?]*$/.test(bruta) && bruta.length > 1) it = false;
      return {w: bruta.replace(/\*/g, ''), serifa, t0: (tempos[n] ?? tempos[tempos.length - 1]) - 0.05, i: n++};
    }));
    if (t < tempos[0] - 0.1 || t > fim + 0.15) return null;
    const some = ip(t, fim, fim + 0.13, 1, 0, Easing.linear);
    return (
      <div style={{position: 'absolute', left: 0, right: 0, top: `calc(50% + ${y}px)`, textAlign: 'center', opacity: some, color: COR.texto, lineHeight: 1.08, zIndex: 50}}>
        {linhas.map((l, i) => (
          <div key={i} style={{display: 'flex', justifyContent: 'center', alignItems: 'baseline', gap: tam * 0.24}}>
            {l.map((p) => {
              const k = ip(t, p.t0, p.t0 + 0.2, 0, 1);
              return <span key={p.i} style={{
                fontFamily: p.serifa ? SERIFA : SANS, fontStyle: p.serifa ? 'italic' : 'normal', fontWeight: p.serifa ? 400 : 700,
                fontSize: p.serifa ? tam * 1.22 : tam, letterSpacing: p.serifa ? '-0.02em' : '-0.045em',
                opacity: k, filter: k < 0.98 ? `blur(${(1 - k) * 14}px)` : undefined, transform: `translateY(${(1 - k) * 26}px)`,
                textShadow: sombra ? '0 4px 30px rgba(0,0,0,.8)' : undefined, display: 'inline-block'}}>{p.w}</span>;
            })}
          </div>
        ))}
      </div>
    );
  };

/** Respiração: deriva mínima para nada ficar 100% parado. */
export const deriva = (t: number, amp = 6, f = 0.35, fase = 0) => Math.sin((t * f + fase) * Math.PI * 2) * amp;
