// Exemplo completo (7x1). Copie e troque as cenas. CIDADE e MOUTH/UF vêm de data.js
const [MX,MY]=centroBoca('torcedor');
// ---------- CENAS ----------
const A=mk(st,'sc'),D=mk(st,'sc'),B=mk(st,'sc'),E=mk(st,'sc'),F=mk(st,'sc'),G=mk(st,'sc'),H=mk(st,'sc');
// 1 abertura
const a={s1:small(A,[[['talvez',0],['você',.4],['não',.68]],[['tenha',.86,1],['notado:',1.08,1]]],82),g:giant(A,'7×1',620),g2:giant(A,'6 min',380),t:boneco(A,'torcedor'),
 s2:small(A,[[['foi',2.62],['decidido',2.86,1]]],104),s3:small(A,[[['em',3.36],['seis minutos',3.48,1]]],104)};
// 2 mapa
const mapa=mk(B,'l',`<svg width="980" height="1022" viewBox="0 0 613 639" style="overflow:visible;filter:drop-shadow(0 0 26px #ffb80055)">${UF.map(([i,d])=>`<path data-u="${i}" d="${d}" fill="${i=='mg'?'#FF4A12':'#1f9d55'}" stroke="#d9ffe6" stroke-width="1.3"/>`).join('')}</svg>`);
const b={g:giant(B,'2014',430,'#fff')};B.appendChild(mapa);
b.pin=mk(B,'l',`<svg width="130" height="180" viewBox="0 0 130 180"><path d="M65 178C65 178 124 104 124 63A59 59 0 1 0 6 63C6 104 65 178 65 178Z" fill="#fff"/><circle cx="65" cy="62" r="24" fill="#FF4A12"/></svg>`);
b.lb=mk(B,'l sm','<b>Belo Horizonte</b>');b.lb.style.cssText+='font-size:46px;background:#fff;color:#111;padding:10px 22px;border-radius:12px';
b.s1=small(B,[[['Mineirão,',6.8,1]],[['julho de',7.5]]],86);b.s2=small(B,[[['semifinal da Copa,',9.32]],[['em casa',10.82,1]]],86);
b.g2=giant(B,'sem',430);b.cam=cut(B,'camisa',699,1004);b.s3=small(B,[[['Neymar',12.3,1]]],190);
// 3 gols
const d={g1:giant(D,'1×0',500),g2:giant(D,'2×0',465),k:cut(D,'klose',1453,1551),b1:mk(D,'l bdg',"11’"),b2:mk(D,'l bdg',"23’"),s1:small(D,[[['Müller',13.02,1],['abre',13.38]]],92),s2:small(D,[[['Klose',14.12,1],['faz dois',14.6]]],92)};
// 4 apagão
const rows=[['24’','Kroos',17.1],['26’','Kroos',17.8],['29’','Khedira',18.5]];
const e={s:small(E,[[['e aí, o',15.6]]],92),g:giant(E,'apagão',290),r:rows.map(r=>{const x=mk(E,'l g',`<i style="color:var(--ac);width:300px">${r[0]}</i><i>${r[1]}</i>`);x.style.cssText+='font-size:178px;color:#fff;width:940px';return x}),sc:[3,4,5].map(n=>giant(E,n+'×0',330)),b:cut(E,'bola',595,599)};
// 5 tv
function tv(p,inner){const x=mk(p,'l');x.style.cssText+='width:670px;height:860px';x.innerHTML=`<img src="assets/tv_g.png" style="left:-90px;top:-90px;width:850px;height:1040px"><img src="assets/tv.png" style="left:0;top:0"><div class="scr" style="position:absolute;left:52px;top:438px;width:426px;height:344px;border-radius:26px/30px;overflow:hidden;background:#050505">${inner}</div>`;return x}
const f={g:giant(F,'5×0',500)};f.tv=tv(F,`<img class="ft" src="assets/grupo.jpg" style="height:380px;left:-60px;top:-14px;filter:saturate(1.25) contrast(1.1)"><div class="osd" style="position:absolute;left:18px;top:14px;font:700 34px IS;background:#000b;padding:4px 12px;border-radius:6px">29’ <span style="color:#ff6a3a">BRA 0 × 5 ALE</span></div><div class="nz" style="position:absolute;inset:0;background:repeating-linear-gradient(#0000 0 3px,#0005 3px 5px)"></div><canvas class="st" width="142" height="115" style="position:absolute;inset:0;width:100%;height:100%"></canvas>`);
f.s=small(F,[[['antes da',20.14],['meia hora',20.88,1]]],100);
// 6 café (boneco 2)
const g={s1:small(G,[[['fui buscar',21.75]]],92),g:giant(G,'3 gols',360),gd:giant(G,'dói',620),t:null};g.t=boneco(G,'torcedor');
g.c=mk(G,'l',`<svg width="520" height="420" viewBox="0 0 520 420" fill="none"><path class="ln" pathLength="1" d="M300 26C120 10 24 92 26 208C28 336 150 398 280 392C420 386 498 306 492 196C486 84 380 22 226 40" stroke="#FF4A12" stroke-width="15" stroke-linecap="round" stroke-dasharray="1"/></svg>`);
g.s4=small(G,[[['um café…',22.25,1]]],150);g.s2=small(G,[[['e perdi',23.3]]],100);g.s3=small(G,[[['até hoje.',30.2,1]]],150);
// 7 jornal
const h={s:small(H,[[['fim de jogo:',25.04]]],92),g:giant(H,'7×1',560),j:mk(H,'l')};h.j.style.cssText+='width:836px;height:840px';
h.j.innerHTML=`<img src="assets/jornal_g.png" style="left:-90px;top:-90px;width:1016px;height:1020px"><img src="assets/jornal.png" style="left:0;top:0"><div style="position:absolute;left:78px;top:62px;width:470px;height:690px;transform:rotate(-14.4deg);transform-origin:50% 50%;color:#1b1714;font-family:FR;mix-blend-mode:multiply"><div style="font:600 17px IS;display:flex;justify-content:space-between;border-top:4px solid;border-bottom:2px solid;padding:7px 0;margin:26px 26px 14px"><span>ESPORTE</span><span>9 de julho de 2014</span></div><div style="margin:0 26px;font-weight:900;font-size:69px;line-height:.98;letter-spacing:-.035em" class="hd"></div><img src="assets/dluiz.jpg" style="position:relative;margin:16px 26px 0;width:418px;height:270px;object-fit:cover;object-position:50% 20%;filter:grayscale(1) contrast(1.35) brightness(1.08)"></div>`;
const HD=[['O maior',27.16],['vexame',27.6],['da história',28.24],['da Seleção',28.92]];h.j.querySelector('.hd').innerHTML=HD.map(x=>`<div style="position:relative;width:fit-content"><span class="mk" style="position:absolute;left:-8px;top:5%;height:92%;width:calc((100% + 8px) * var(--k));background:#ff7a45;transform:skewX(-6deg)"></span><span style="position:relative">${x[0]}</span></div>`).join('');
mk(st,'').id='vig';const pin=mk(st,'','<svg width="30" height="40" viewBox="0 0 130 180"><path d="M65 178C65 178 124 104 124 63A59 59 0 1 0 6 63C6 104 65 178 65 178Z" fill="#FF4A12"/><circle cx="65" cy="62" r="24" fill="#fff"/></svg>'+CIDADE);pin.id='pin';
const blk=mk(st,'');blk.style.cssText='position:absolute;inset:0;background:#000;opacity:0';

const show=(s,v)=>s.style.display=v?'':'none';
function dt(t){let z=1,x=0,y=0;dots.style.transform=`translate(${-(C.x-540)*.12%54}px,${-(C.y-960)*.12%54}px) scale(${Math.min(1.5,Math.pow(C.z,.12))})`}
window.seek=t=>{
 blk.style.opacity=0;
 // ===== A 0–6.75
 show(A,t<6.75);if(t<6.75){const k=io(pr(t,-.25,.95)),pu=io(pr(t,4.7,5.05)),dv=pr(t,6.12,6.72);
  C={x:540,y:mix(mix(980,960,k),1010,pu),z:mix(2.1,1,k)*(1+t*.007)*mix(1,1.1,pu),b:Math.sin(Math.PI*k)*5};
  const T={x:548,y:1470,s:.66},mx=T.x+(MX-835)*T.s,my=T.y+(MY-1057)*T.s;
  if(dv>0){const q=inn(dv);C.x=mix(C.x,mx,out(pr(dv,0,.5)));C.y=mix(C.y,my,out(pr(dv,0,.5)));C.z*=Math.pow(26,q);C.b=q*9}
  const bob=(MOUTH[Math.floor(t*12)]||0)*(Math.floor(t*12)%2?1:-1);
  L(a.g,548,700,1,{p:.8,o:rise(a.g,t,2.02,3.3)});L(a.g2,548,735,1,{p:.8,o:rise(a.g2,t,3.5)});
  L(a.t,T.x,T.y+mix(60,0,k),T.s,{r:bob*.8+Math.sin(t*.9)*.3});fala(a.t,t,dv>0?1:undefined);
  L(a.s1,lx(a.s1,96),278,1,{p:0,o:words(a.s1,t,4.55)});L(a.s2,560,1540,1,{p:1.15,o:words(a.s2,t,3.22)});L(a.s3,560,1540,1,{p:1.15,o:words(a.s3,t,4.6)})}
 // ===== B 6.45–13.1  mapa nasce dentro da boca
 show(B,t>6.45&&t<13.08);if(t>6.45&&t<13.08){const k=pr(t,6.45,7.05)<1?Math.pow(io(pr(t,6.3,7.05)),1.3):1,w=io(pr(t,11.42,11.98)),v=io(pr(t,7.0,9.5)),ps=pr(t,12.78,13.08);
  C={x:mix(540,1740,w),y:960,z:mix(.04,1,k)*(1+(t-6.5)*.012)*Math.pow(7,inn(ps)),b:(1-k)*4+Math.sin(Math.PI*w)*16+inn(ps)*20};
  L(b.g,548,640,1,{p:.85,o:rise(b.g,t,8.0)});L(mapa,560,1110,1,{r:mix(-9,-1,k)});
  mapa.querySelectorAll('path').forEach((q,i)=>{const u=q.dataset.u=='mg';if(u)q.style.fill=t>6.95?'#FF4A12':'#1f9d55'});
  const PX=560+(BH[0]/613-.5)*980,PY=1110+(BH[1]/639-.5)*1022,d0=pr(t,6.9,7.3);L(b.pin,PX,PY-88-(1-back(d0))*520,1,{o:pr(t,6.88,6.98)});
  const l0=back(pr(t,7.25,7.6));L(b.lb,PX-40,PY+62,Math.max(.01,l0),{o:pr(t,7.25,7.35)});
  L(b.s1,lx(b.s1,96),278,1,{p:w>0?1:0,o:words(b.s1,t,11.4)});L(b.s2,lx(b.s2,96),1610,1,{p:w>0?1:0,o:words(b.s2,t,11.4)});
  const sw=Math.exp(-(t-11.6)*1.6)*Math.sin((t-11.6)*7)*13;
  L(b.g2,1740,560,1,{p:1,o:rise(b.g2,t,11.98)});b.cam.style.transformOrigin='50% 0%';L(b.cam,1750,1090,1.08,{r:t>11.4?sw:0,p:1.06,o:t>11.3?1:0});L(b.s3,1740,1470,1,{p:1.12,o:words(b.s3,t)});
  B.style.opacity=1-pr(t,12.95,13.07)}
 // ===== D 12.9–16.3 gols
 show(D,t>12.86&&t<16.5);if(t>12.86&&t<16.5){const k=exp(pr(t,12.88,13.5)),w=io(pr(t,13.95,14.3));
  C={x:mix(620,500,w),y:960,z:mix(.55,1,k)*(1+(t-13)*.015)*mix(1.04,1.12,w),b:(1-k)*10};
  L(d.g1,560,660,1,{p:.8,o:rise(d.g1,t,13.12,13.98)});L(d.g2,560,660,1,{p:.8,o:rise(d.g2,t,14.3)});
  L(d.k,560,1370,.92);L(d.s1,lx(d.s1,96),278,1,{p:0,o:words(d.s1,t,13.92)});L(d.s2,lx(d.s2,96),278,1,{p:0,o:words(d.s2,t,15.5)});
  L(d.b1,900,290,Math.max(.01,back(pr(t,13.1,13.4))),{p:0,o:pr(t,13.1,13.15)*(1-pr(t,13.92,14.05))});L(d.b2,900,290,Math.max(.01,back(pr(t,14.2,14.5))),{p:0,o:pr(t,14.2,14.25)*(1-pr(t,15.5,15.6))});
  // luz falhando
  const fl=t<15.62?1:t<15.7?.15:t<15.8?.85:t<15.86?.1:t<15.98?.6:t<16.04?.05:t<16.12?.25:0;D.style.filter=fl<1?`brightness(${fl})`:'';}
 // ===== E 15.6–19.35 apagão
 show(E,t>15.55&&t<19.4);if(t>15.55&&t<19.4){const o1=pr(t,18.98,19.36);C={x:540,y:960,z:1+(t-15.6)*.012,b:0};
  L(e.s,lx(e.s,96),278,1,{p:0,o:words(e.s,t,16.85)});
  const fk=t<16.3?0:t<16.36?1:t<16.42?.15:t<16.5?1:t<16.55?.3:1;L(e.g,548,880-0,1,{p:.9,o:fk*(1-pr(t,16.85,17))});[...e.g.children].forEach(c=>c.style.transform='');
  rows.forEach((r,i)=>{const u=pr(t,r[2]-.02,r[2]+.3);L(e.r[i],566,860+i*265,mix(1.35,1,exp(u)),{o:pr(t,r[2]-.02,r[2]+.05)*(1-pr(o1,.5,.8)),b:(1-exp(u))*14})});
  e.sc.forEach((s,i)=>L(s,lx(s,64),500,1,{p:0,o:rise(s,t,rows[i][2],i<2?rows[i+1][2]-.18:99)*(1-pr(o1,.5,.8))}));
  // bola quica em cada gol e depois engole a lente
  const hit=rows.map(r=>r[2]);let bx=1300,by=300,bo=0,bs=.5;const P=[[1250,420],[1000,745],[1005,1010],[1000,1262]];
  for(let i=0;i<3;i++){const t0=i?hit[i-1]:16.8,t1=hit[i];if(t>=t0){const q=pr(t,t0,t1);bx=mix(P[i][0],P[i+1][0],q);by=mix(P[i][1],P[i+1][1],q)-Math.sin(Math.PI*q)*(i?230:60);bo=1}}
  if(t>hit[2]){const q=pr(t,hit[2],19.0);bx=1000;by=1262-Math.sin(Math.PI*q)*170}
  bs=.31;if(o1>0){const q=inn(o1);bx=mix(bx,540,out(o1));by=mix(by,960,out(o1));bs=mix(.31,4.6,q)}
  L(e.b,bx,by,bs,{o:bo,r:t*250,b:o1*14})}
 // ===== F 19.25–21.75 tv
 show(F,t>19.25&&t<21.8);if(t>19.25&&t<21.8){const k=exp(pr(t,19.25,19.85)),q=pr(t,21.3,21.76),X=540,Y=1120,S=1.36,sx=X+(265-335)*S,sy=Y+(610-430)*S;
  C={x:mix(540,sx,out(pr(q,0,.6))),y:mix(960,sy,out(pr(q,0,.6))),z:mix(.6,1,k)*(1+(t-19.3)*.012)*Math.pow(5,inn(q)),b:(1-k)*12+inn(q)*12};
  F.style.opacity=pr(t,19.25,19.36);
  L(f.g,548,600,1,{p:.85,o:rise(f.g,t,19.3)});L(f.tv,X,Y,S);L(f.s,560,1775,1,{p:.4,o:words(f.s,t,21.3)});
  f.tv.querySelector('.ft').style.transform=`scale(${1.05+(t-19.3)*.05})`;const c=f.tv.querySelector('.st'),nz=(t<19.62||t>21.18);c.style.display=nz?'':'none';
  if(nz){const x=c.getContext('2d'),im=x.createImageData(142,115);let sd=Math.floor(t*30)*7919+1;for(let i=0;i<im.data.length;i+=4){sd=(sd*1103515245+12345)&0x7fffffff;const v=(sd>>16)&255;im.data[i]=im.data[i+1]=im.data[i+2]=v*.75;im.data[i+3]=255}x.putImageData(im,0,0)}}
 // ===== G 21.55–25.1 café  |  29.3–fim dói
 const g1=t>21.55&&t<25.2,g2=t>29.3;show(G,g1||g2);if(g1){const q=exp(pr(t,21.55,22.15)),c1=io(pr(t,22.2,22.6))*(1-io(pr(t,23.05,23.45)));
  G.style.opacity=pr(t,21.55,21.64);C={x:540,y:mix(960,1380,c1),z:mix(.3,1,q)*mix(1,1.5,c1)*(1+(t-21.6)*.012),b:(1-q)*10+Math.sin(Math.PI*pr(t,22.2,22.6))*5};
  const m=MOUTH[Math.floor(t*12)]||0,bob=m*(Math.floor(t*12)%2?1:-1);
  L(g.g,548,735,1,{p:.8,o:rise(g.g,t,23.62)});L(g.t,548,1470,.66,{r:bob*.9});fala(g.t,t);
  L(g.s1,lx(g.s1,96),278,1,{p:c1>0?1:0,o:words(g.s1,t,22.15)});L(g.s4,560,1690,1,{p:0,o:words(g.s4,t,23.05)});L(g.s2,lx(g.s2,96),278,1,{p:0,o:words(g.s2,t)});
  const CX=548+(861-835)*.66,CY=1470+(1466-1057)*.66;L(g.c,CX,CY,.62,{o:t<23.3?1:0});g.c.querySelector('.ln').style.strokeDashoffset=1-io(pr(t,22.35,22.8));
  L(g.gd,0,0,1,{o:0});L(g.s3,0,0,1,{o:0})}
 if(g2){G.style.opacity=1;const q=io(pr(t,29.35,29.75));C={x:540,y:mix(1060,975,q),z:1.12+(t-29.4)*.022,b:0};const m=MOUTH[Math.floor(t*12)]||0,bob=m*(Math.floor(t*12)%2?1:-1);
  L(g.gd,548,690,1,{p:.8,o:rise(g.gd,t,29.72)});L(g.t,548,1470,.66,{r:bob*.8});fala(g.t,t);L(g.s3,560,1560,1,{p:1.1,o:words(g.s3,t)});for(const x of[g.s1,g.s2,g.s4,g.g,g.c])L(x,0,0,1,{o:0});blk.style.opacity=pr(t,32.0,32.35)}
 // ===== H 24.85–29.8 jornal
 show(H,t>24.8&&t<29.85);if(t>24.8&&t<29.85){const k=exp(pr(t,24.82,25.45)),v=io(pr(t,26.95,27.4)),x=inn(pr(t,29.32,29.8));
  H.style.background=t<29.32?`rgba(12,12,12,${pr(t,24.95,25.12)})`:'';C={x:540,y:mix(960,1130,v)-x*200,z:(1+(t-25)*.01)*mix(1,1.15,v),b:0};
  L(h.g,548,650,1,{p:.25,o:rise(h.g,t,26.0,29.25)});L(h.j,mix(1500,600,k),mix(1900,1230,k)+x*1900,1.32,{r:mix(38,11,k)+Math.sin(t*1.3)*.6+x*25,b:(1-k)*14+x*8});
  L(h.s,lx(h.s,96),278,1,{p:0,o:words(h.s,t,26.9)});HD.forEach((z,i)=>h.j.querySelectorAll('.mk')[i].style.setProperty('--k',io(pr(t,z[1],z[1]+.35)).toFixed(3)))}
 dt(t)};
const BH=[452,405];
Promise.all([document.fonts.load('600 20px IS'),document.fonts.load('900 20px FR'),...[...document.images].map(i=>i.decode().catch(()=>0))]).then(()=>{seek(0);window.READY=1});
