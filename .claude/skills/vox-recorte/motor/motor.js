// VOX-RECORTE: cada quadro nasce só do tempo -> window.seek(t)
const st=document.getElementById('st'),dots=document.getElementById('dots');
const cl=(v,a=0,b=1)=>Math.min(b,Math.max(a,v)),pr=(t,a,b)=>cl((t-a)/(b-a)),mix=(a,b,k)=>a+(b-a)*k;
const out=k=>1-Math.pow(1-k,4),exp=k=>k>=1?1:1-Math.pow(2,-10*k),inn=k=>k*k*k,io=k=>k<.5?8*k**4:1-Math.pow(-2*k+2,4)/2;
const back=k=>{const c=1.5;return 1+(c+1)*Math.pow(k-1,3)+c*Math.pow(k-1,2)};
const mk=(p,cls,h='')=>{const d=document.createElement('div');d.className=cls;d.innerHTML=h;p.appendChild(d);return d};
let C={x:540,y:960,z:1,b:0};
// camada: posição no mundo + paralaxe p (0 = colada na lente, 1 = plano da cena, >1 = perto)
function L(e,x,y,s=1,{p=1,r=0,o=1,b=0}={}){const v=o>.004;e.style.display=v?'':'none';if(!v)return;
 const Z=Math.pow(C.z,p),X=540+(x-C.x)*Z*(p?1:0)+(p?0:x-540),Y=960+(y-C.y)*Z*(p?1:0)+(p?0:y-960),B=b+C.b*Math.max(p,.35);
 e.style.transform=`translate(${X.toFixed(2)}px,${Y.toFixed(2)}px) translate(-50%,-50%) rotate(${r.toFixed(3)}deg) scale(${(s*Z).toFixed(4)})`;
 e.style.opacity=o;e.style.filter=B>.3?`blur(${B.toFixed(1)}px)`:''}
function cut(p,n,w,h,gl=true){const e=mk(p,'l');e.style.width=w+'px';e.style.height=h+'px';
 if(gl)e.insertAdjacentHTML('beforeend',`<img src="assets/${n}_g.png" style="left:-90px;top:-90px;width:${w+180}px;height:${h+180}px">`);
 e.insertAdjacentHTML('beforeend',`<img src="assets/${n}.png" style="left:0;top:0;width:${w}px;height:${h}px">`);return e}
// palavra gigante: letras sobem de trás de uma linha, uma a uma
function giant(p,w,size,col){const e=mk(p,'l g',[...w].map(c=>`<i>${c==' '?'&nbsp;':c}</i>`).join(''));e.style.fontSize=size+'px';e.style.padding=`${size*.06}px ${size*.1}px ${size*.05}px`;
 if(col)e.style.color=col;e.style.textShadow=`0 0 ${size*.05}px ${col?'#ffffff44':'#ff4a1266'},0 0 ${size*.22}px ${col?'#ffffff18':'#ff4a1244'}`;e._s=size;return e}
function rise(e,t,t0,t1=99){const n=e.children.length;let done=true;[...e.children].forEach((c,i)=>{const k=pr(t,t0+i*.045,t0+i*.045+.42),q=pr(t,t1+i*.02,t1+i*.02+.2);
 c.style.transform=`translateY(${((1-back(k))*1.08-inn(q)*1.15)*e._s}px) rotate(${(1-out(k))*9}deg)`;if(k<1||q>0)done=false});
 e.style.clipPath=done?'':'inset(-4% -12% 0 -12%)';return t>=t0&&t<t1+.45?1:0}
// texto pequeno: palavra a palavra, desfocado -> nítido, junto com a voz.  lines=[[['pal',t,bold?],..],..]
function small(p,lines,size){const e=mk(p,'l sm',lines.map(l=>'<div>'+l.map(w=>`<span data-t="${w[1]}">${w[2]?'<b>'+w[0]+'</b>':w[0]} </span>`).join('')+'</div>').join(''));e.style.fontSize=size+'px';e.style.textShadow='0 2px 26px #000b';return e}
function words(e,t,t1=99){const q=pr(t,t1,t1+.22);e.querySelectorAll('span').forEach(s=>{const k=out(pr(t,+s.dataset.t-.05,+s.dataset.t+.22));s.style.opacity=k*(1-q);s.style.filter=k<1||q>0?`blur(${((1-k)*12+q*14).toFixed(1)}px)`:'';s.style.transform=`translateX(${(1-k)*26}px)`});return q<1?1:0}
const lx=(e,x)=>{if(!e._w){const d=e.style.display;e.style.display='';e._w=e.offsetWidth;e.style.display=d}return x+e._w/2}; // alinhar à esquerda

// ---------- BONECO DE PAPEL ----------
// Precisa de assets/<nome>.png, <nome>_g.png, <nome>_queixo.png e do <nome>.js feitos por scripts/boca.py
function boneco(p,nome){const M=BOCA[nome],[w,h]=M.tam,xs=M.poli.map(q=>q[0]),ys=M.poli.map(q=>q[1]),x0=Math.min(...xs),y0=Math.min(...ys),bw=Math.max(...xs)-x0,bh=Math.max(...ys)-y0,kx=bw/265,ky=bh/161;
 const e=cut(p,nome,w,h),J='M'+M.poli.map(q=>`${q[0]-x0},${q[1]-y0}`).join(' L')+'Z',id='bc'+document.querySelectorAll('.boca').length;e._h=bh;
 e.insertAdjacentHTML('beforeend',`<svg class="boca" style="position:absolute;left:${x0}px;top:${y0}px;overflow:visible" width="${bw}" height="${bh}"><defs><clipPath id="${id}"><path d="${J}"/></clipPath></defs><g class="hole"><path d="${J}" fill="#120303"/><g clip-path="url(#${id})"><g transform="scale(${kx},${ky})"><g class="tg"><path d="M50,108 Q132,53 210,108 L210,218 L50,218Z" fill="#a8323a"/></g><path d="M56,-2 L210,-2 L206,26 Q132,16 60,26Z" fill="#efe6d2"/><path d="M82,-2V22M107,-2V20M132,-2V19M157,-2V20M182,-2V22" stroke="#b9ad94" stroke-width="2.5"/></g></g></g></svg>
 <img class="jaw" src="assets/${nome}_queixo.png" style="left:${M.queixo[0]}px;top:${M.queixo[1]}px;filter:drop-shadow(0 7px 6px #000a)">`);return e}
// abre = 0..1; sem ele, usa MOUTH (12 quadros por segundo, tirado do volume da voz)
function fala(e,t,abre){const i=Math.floor(t*12),m=abre??(MOUTH[i]||0),j=e.querySelector('.jaw'),h=e.querySelector('.hole');h.style.display=j.style.display=m>.01?'':'none';
 const w=((i*7)%5-2)*.5;j.style.transform=`translate(${w*m}px,${m*e._h*.534}px) rotate(${w*m*1.3}deg)`;e.querySelector('.tg').style.transform=`translateY(${m*52-30}px)`;return m}
const centroBoca=n=>{const p=BOCA[n].poli,x=p.map(q=>q[0]),y=p.map(q=>q[1]);return[(Math.min(...x)+Math.max(...x))/2,Math.min(...y)+30]};
