# Boca de papel: python3 boca.py proj nome "x,y x,y x,y ..."
# Pontos = contorno de lábio inferior + queixo, em pixels do PNG já recortado (proj/assets/nome.png), começando no canto
# esquerdo da linha entre os lábios. Só brilho, sem boca: python3 boca.py proj nome
import sys,json,re,os
from PIL import Image,ImageDraw,ImageFilter,ImageChops
def glow(p,out,col=(255,120,20),r=26,pad=90,k=.75):
    i=Image.open(p).convert('RGBA');a=Image.new('L',(i.width+2*pad,i.height+2*pad),0);a.paste(i.getchannel('A'),(pad,pad))
    s=a.resize((a.width//4,a.height//4));f=ImageFilter.GaussianBlur
    g=ImageChops.lighter(s.filter(f(r/4)).point(lambda v:int(v*k)),s.filter(f(r/1.3)).point(lambda v:int(v*k*.55)))
    im=Image.new('RGBA',g.size,col+(0,));im.putalpha(g);im.save(out)
proj,nome=sys.argv[1:3];A=f'{proj}/assets/{nome}'
glow(A+'.png',A+'_g.png')
if len(sys.argv)>3:
    P=[tuple(map(int,q.split(','))) for q in sys.argv[3].split()];t=Image.open(A+'.png').convert('RGBA');S=4;m_=40
    x0,y0=min(p[0] for p in P)-m_,min(p[1] for p in P)-m_;w,h=max(p[0] for p in P)+m_-x0,max(p[1] for p in P)+m_-y0
    m=Image.new('L',(w*S,h*S),0);ImageDraw.Draw(m).polygon([((x-x0)*S,(y-y0)*S) for x,y in P],fill=255)
    m=m.resize((w,h),Image.LANCZOS).filter(ImageFilter.GaussianBlur(3)).point(lambda v:max(0,min(255,(v-105)*6)))
    q=t.crop((x0,y0,x0+w,y0+h));q.putalpha(m);edge=m.filter(ImageFilter.MaxFilter(7)).filter(ImageFilter.GaussianBlur(.8))
    j=Image.new('RGBA',(w,h),(244,236,222,0));j.putalpha(edge);j.alpha_composite(q);j.save(A+'_queixo.png')
    f=f'{proj}/bocas.js';d=json.loads(open(f).read()[11:-1]) if os.path.exists(f) else {}
    d[nome]=dict(tam=t.size,poli=P,queixo=[x0,y0]);open(f,'w').write('const BOCA='+json.dumps(d)+';')
