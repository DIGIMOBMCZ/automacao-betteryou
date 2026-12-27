# Tempo de cada palavra + abertura da boca: python3 voz.py voz.mp3 proj "Cidade" [ini-fim ini-fim ...]
# Os intervalos (segundos) são as falas do boneco; fora deles a boca fica fechada.  (pip install faster-whisper)
import sys,json,subprocess,numpy as np
voz,proj,cidade=sys.argv[1:4];W=[tuple(map(float,a.split('-'))) for a in sys.argv[4:]]
pcm=lambda sr:np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i',voz,'-ar',str(sr),'-ac','1','-f','f32le','-'],capture_output=True,check=True).stdout,'f4')
from faster_whisper import WhisperModel
s,_=WhisperModel('small',device='cpu',compute_type='int8',cpu_threads=4).transcribe(pcm(16000),language='pt',word_timestamps=True)
w=[dict(w=x.word.strip(),t=round(x.start,2),e=round(x.end,2)) for g in s for x in g.words]
json.dump(w,open(proj+'/palavras.json','w'),ensure_ascii=False);print(' '.join(f"{x['w']}[{x['t']}]" for x in w))
a=pcm(24000);fps=12;m=[]
for i in range(int(len(a)/24000*fps)+12):
    t=i/fps;b=a[int(t*24000):int((t+1/fps)*24000)];m.append(float(np.sqrt((b**2).mean())) if len(b) and any(x<=t<=y for x,y in W) else 0)
m=np.array(m);on=m[m>.004];v=np.clip((m/np.percentile(on,88)-.12)/.88,0,1)**.8 if len(on) else m
open(proj+'/data.js','w').write('const CIDADE='+json.dumps(cidade)+';const MOUTH='+json.dumps((np.round(v*4)/4).tolist())+';')
