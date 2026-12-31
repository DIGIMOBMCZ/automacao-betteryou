"""Mede um vídeo de referência: cortes, pranchas de quadros, som e fala.

uso:  python analisar.py <link|arquivo> <pasta>
      python analisar.py <arquivo> <pasta> --zoom 5.8:1.9:12[:x:y:w:h]     (início : duração : fps : recorte em px)
deps: pip install yt-dlp faster-whisper librosa soundfile   (+ ffmpeg no sistema)
Atrás de proxy com certificado próprio, exporte SSL_CERT_FILE e REQUESTS_CA_BUNDLE antes.
"""
import argparse, os, re, subprocess, sys
from pathlib import Path

os.environ.setdefault('HF_HUB_DISABLE_XET', '1')  # o servidor xet costuma ser bloqueado em ambientes com rede restrita
p = argparse.ArgumentParser(); p.add_argument('video'); p.add_argument('pasta'); p.add_argument('--zoom', action='append')
p.add_argument('--idioma', default='pt'); p.add_argument('--modelo', default='small'); a = p.parse_args()
out = Path(a.pasta).resolve(); out.mkdir(parents=True, exist_ok=True)
sh = lambda *c: subprocess.run([str(x) for x in c], capture_output=True, text=True)

if a.video.startswith('http'):
    v = out / 'ref.mp4'
    if not v.exists():
        r = sh(sys.executable, '-m', 'yt_dlp', '--no-playlist', '--merge-output-format', 'mp4', '-o', out / 'ref.%(ext)s', a.video)
        if not v.exists(): sys.exit('Não consegui baixar. Peça o arquivo do vídeo (gravação de tela serve).\n' + r.stderr[-600:])
else: v = Path(a.video).resolve()

fonte = "drawtext=text='%{pts\\:hms}':x=6:y=6:fontsize=20:fontcolor=yellow:box=1:boxcolor=black@0.7,"
if a.zoom:
    for z in a.zoom:
        q = z.split(':'); crop = f"crop={q[5]}:{q[6]}:{q[3]}:{q[4]}," if len(q) == 7 else ''
        f = out / f'zoom_{q[0]}.jpg'; n = max(1, round(float(q[1]) * float(q[2]))); r = sh('ffmpeg', '-v', 'error', '-y', '-ss', q[0], '-t', q[1], '-i', v, '-vf', f'{crop}fps={q[2]},scale=300:-1,tile=8x{-(-n // 8)}', '-frames:v', 1, f)
        print(f if f.exists() else r.stderr)
    sys.exit()

info = sh('ffprobe', '-v', 'error', '-show_entries', 'stream=width,height,r_frame_rate:format=duration', '-of', 'default=nw=1', v).stdout.split()
print('ARQUIVO', v, *info)
r = sh('ffmpeg', '-hide_banner', '-nostats', '-i', v, '-vf', "select='gt(scene,0.25)',metadata=print:file=-", '-an', '-f', 'null', '-')
cortes = [float(x) for x in re.findall(r'pts_time:([\d.]+)', r.stdout) if float(x) > 0.1]
print(f'CORTES SECOS ({len(cortes)}):', cortes, '| movimento rápido também pode aparecer aqui, confira na prancha')
r = sh('ffmpeg', '-v', 'error', '-y', '-i', v, '-vf', f'fps=4,scale=270:-1,{fonte}tile=8x3', out / 'geral_%02d.jpg')
if r.returncode: print('prancha:', r.stderr[-300:])
print('PRANCHAS', *sorted(x.name for x in out.glob('geral_*.jpg')))

wav = out / 'audio.wav'; sh('ffmpeg', '-v', 'error', '-y', '-i', v, '-ac', 1, '-ar', 44100, wav)
if not wav.exists() or wav.stat().st_size < 5000: sys.exit('Vídeo sem áudio.')
r = sh('ffmpeg', '-hide_banner', '-nostats', '-i', v, '-vn', '-af', 'ebur128', '-f', 'null', '-'); print('VOLUME', re.findall(r'I:\s+(-?[\d.]+) LUFS', r.stderr)[-1], 'LUFS')
import librosa, numpy as np
y, sr = librosa.load(wav, sr=44100); hop = 441; E = np.abs(librosa.stft(y, n_fft=2048, hop_length=hop)); fr = librosa.fft_frequencies(sr=sr, n_fft=2048)
banda = lambda i, f: 20 * np.log10(np.sqrt((E[(fr >= i) & (fr < f)] ** 2).mean(0)) + 1e-6)
def ataques(b, lim, piso):
    d, o = b[3:] - b[:-3], []
    for i in np.argsort(-d):
        if d[i] < lim: break
        if b[i + 3] > b.max() - piso and all(abs(i - j) > 12 for j in o): o.append(int(i))
    return [round((i + 3) / 100, 2) for i in sorted(o)]
grave, agudo = banda(25, 90), banda(6000, 15000); rms = 20 * np.log10(librosa.feature.rms(y=y, frame_length=882, hop_length=hop)[0] + 1e-6)
print('GRAVE entra em (baque, 808, bumbo):', ataques(grave, 14, 22)); print('AGUDO entra em (passagem, clique, lâmina):', ataques(agudo, 16, 22))
def trechos(ok, minimo):
    tr = []
    for t in (i / 100 for i in range(len(ok)) if ok[i]):
        if tr and t - tr[-1][1] < 0.03: tr[-1][1] = t
        else: tr.append([t, t])
    return [f'{i:.2f}-{f:.2f}' for i, f in tr if f - i >= minimo]
print('TRECHOS SEM GRAVE (tensão antes da virada):', trechos([grave[max(0, i - 10):i + 10].max() < grave.max() - 18 for i in range(len(grave))], .15))
print('SILÊNCIOS:', trechos(rms < -40, .02))
n3 = len(y) // 3
print('BPM estimado por terço do vídeo:', [round(float(np.atleast_1d(librosa.beat.beat_track(y=y[i * n3:(i + 1) * n3], sr=sr)[0])[0])) for i in range(3)],
      '| erra por 1,5x ou 2x. O certo é o que faz 240/BPM (um compasso) bater com o intervalo entre os graves')

from faster_whisper import WhisperModel
m = WhisperModel(a.modelo, device='cpu', compute_type='int8'); y16 = librosa.resample(y, orig_sr=sr, target_sr=16000).astype('float32')
# blocos de 10 s: em um bloco só, o modelo costuma pular a fala que vem depois de uma abertura sem voz
print('FALA (palavra@segundo):')
ini = next((max(0, i / 100 - .2) for i in range(len(rms)) if rms[i] > rms.max() - 18), 0)
while ini < len(y16) / 16000 - 0.3:
    alvo = ini + 10; fim = alvo if alvo >= len(rms) / 100 else (int((alvo - 1.5) * 100) + int(np.argmin(rms[int((alvo - 1.5) * 100):int(alvo * 100)]))) / 100
    for s in m.transcribe(y16[int(ini * 16000):int(fim * 16000)], language=a.idioma, word_timestamps=True, condition_on_previous_text=False)[0]:
        print('  ', ' '.join(f'{w.word.strip()}@{w.start + ini:.2f}' for w in s.words))
    ini = fim
