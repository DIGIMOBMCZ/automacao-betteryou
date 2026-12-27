import numpy as np,subprocess
def save(f,x,sr):subprocess.run(['ffmpeg','-v','error','-y','-f','f32le','-ar',str(sr),'-ac','2','-i','-','-c:a','pcm_s16le',f],input=np.clip(x,-1,1).astype('f4').tobytes(),check=True)
SR=48000;D=32.4;N=int(SR*D)
def ld(f):
    r=subprocess.run(['ffmpeg','-v','error','-i',f,'-ac','2','-ar',str(SR),'-f','f32le','-'],capture_output=True).stdout
    return np.frombuffer(r,'f4').reshape(-1,2).copy()
S={};bus=np.zeros((N,2))
def put(n,t,db,peak=False,rate=1,trim=None,fade=.04):
    x=ld(f'sfx/{n}.wav');x=x/max(1e-6,abs(x).max())
    if trim:x=x[:int(trim*SR)]
    if rate!=1:i=np.arange(0,len(x)-1,rate);x=np.stack([np.interp(i,np.arange(len(x)),x[:,c]) for c in(0,1)],1)
    f=min(len(x),int(fade*SR));x[-f:]*=np.linspace(1,0,f)[:,None]
    if peak: # alinha o pico do som ao evento
        e=np.convolve(abs(x).max(1),np.ones(480)/480,'same');t-=e.argmax()/SR
    a=int(t*SR);b0=max(0,-a);a=max(0,a);m=min(len(x)-b0,N-a);bus[a:a+m]+=x[b0:b0+m]*10**(db/20)
E=[('whoosh1',.35,-17,1),('boom',2.12,-11,1),('whoosh2',3.4,-19,1),('boom2',3.55,-13,1),('whoosh3',6.5,-11,1),('pop',7.2,-14,1),('boom',8.08,-14,1),('whoosh4',11.7,-13,1),
('whoosh2',12.9,-12,1),('kick',13.15,-10,1),('cheer',13.2,-21,0),('whoosh1',14.1,-15,1),('kick',14.33,-10,1),('cheer',14.4,-19,0),
('shutter',15.64,-14,1),('shutter',15.82,-15,1),('shutter',16.02,-13,1),('boom2',16.34,-13,1),('kick',17.1,-7,1),('kick',17.8,-7,1),('kick',18.5,-6,1),('cheer',18.6,-18,0),
('whoosh3',19.25,-11,1),('whoosh4',21.6,-12,1),('whoosh2',22.4,-17,1),('boom',23.7,-13,1),('whistle',25.0,-19,0),('paper',25.15,-11,1),('boom',26.08,-10,1),
('whoosh1',27.15,-19,1),('paper',29.5,-13,1),('boom2',29.78,-10,1)]
for n,t,d,p in E:put(n,t,d,bool(p))
put('ticks',2.6,-25,trim=3.4,fade=.4);put('ticks',16.6,-24,trim=2.4,fade=.3)
# grave baixinho por baixo de tudo e chiado da TV
put('drone',0,-27,fade=1.5);put('drone',8.2,-27,fade=1.5);put('drone',16.6,-26,fade=1.5);put('drone',24.8,-26,fade=2)
rng=np.random.default_rng(1)
for a,b,g in((19.28,19.62,.02),(21.18,21.6,.022)):
    i,j=int(a*SR),int(b*SR);w=rng.normal(0,1,(j-i,2));w[1:]-=.6*w[:-1];bus[i:j]+=w*g
v=ld('vo/vo.mp3');vo=np.zeros((N,2));m=min(N,len(v));vo[:m]=v[:m];vo/=abs(vo).max();vo*=.8
# a voz abre espaço: efeitos caem 4 dB enquanto alguém fala
e=np.convolve(abs(vo).max(1),np.ones(9600)/9600,'same');duck=1-.37*np.clip(e/.06,0,1);sfx=bus*duck[:,None]
fo=np.ones(N);k=int(.4*SR);fo[-k:]=np.linspace(1,0,k)
save('sfx_track.wav',sfx*fo[:,None],SR);save('mix_raw.wav',(vo+sfx)*fo[:,None]*.7,SR)
def r(x):return 20*np.log10(np.sqrt((x**2).mean())+1e-9)
sp=e>.02;print('voz %.1f dB  efeitos durante a voz %.1f dB  diferença %.1f'%(r(vo[sp]),r(sfx[sp]),r(vo[sp])-r(sfx[sp])))
