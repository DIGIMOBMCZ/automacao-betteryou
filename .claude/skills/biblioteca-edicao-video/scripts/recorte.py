"""Recorta a pessoa e reconstrói o fundo sem ela (senão aparece "fantasma" quando as camadas se separam).
uso: python recorte.py foto.jpg saida_recorte.png saida_fundo.jpg"""
import sys, numpy as np, cv2
from rembg import remove, new_session
from PIL import Image
im = Image.open(sys.argv[1]).convert('RGB'); o = remove(im, session=new_session('u2net_human_seg'), post_process_mask=True); o.save(sys.argv[2])
a = np.array(o)[..., 3]; rgb = np.array(im)[..., ::-1]; h, w = a.shape; e = 400 / max(h, w)
p = cv2.resize(rgb, None, fx=e, fy=e, interpolation=cv2.INTER_AREA); m = cv2.dilate((cv2.resize(a, (p.shape[1], p.shape[0])) > 12).astype(np.uint8) * 255, np.ones((17, 17)))
f = cv2.GaussianBlur(cv2.inpaint(p, m, 5, cv2.INPAINT_TELEA), (0, 0), 7); f = cv2.resize(f, (w, h), interpolation=cv2.INTER_CUBIC)
M = cv2.GaussianBlur(cv2.resize(m, (w, h)).astype(np.float32) / 255, (0, 0), 12)[..., None]
cv2.imwrite(sys.argv[3], (rgb * (1 - M) + f * M).astype(np.uint8), [cv2.IMWRITE_JPEG_QUALITY, 90])
print(f'pessoa ocupa {(a > 128).mean():.0%} da foto')
