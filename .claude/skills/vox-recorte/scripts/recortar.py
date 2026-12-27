# recorta fotos: python3 recortar.py foto.jpg=proj/assets/nome.png ...   (pip install rembg onnxruntime)
import sys,numpy as np
from rembg import new_session,remove
from PIL import Image
s=new_session('birefnet-general-lite')
for a in sys.argv[1:]:
    i,o=a.split('=');im=Image.open(i).convert('RGB')
    if max(im.size)>3000: im.thumbnail((3000,3000))
    r=remove(im,session=s,post_process_mask=False);b=r.getchannel('A').point(lambda v:255 if v>20 else 0).getbbox();r.crop(b).save(o);print(o,im.size,b)
