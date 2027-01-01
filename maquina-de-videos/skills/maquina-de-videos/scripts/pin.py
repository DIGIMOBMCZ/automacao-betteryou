"""Coloca um selo de localização no topo do vídeo. Roda no ambiente do MoneyPrinterTurbo."""
import subprocess
import sys
import tempfile
from pathlib import Path

import imageio_ffmpeg
from PIL import Image, ImageDraw, ImageFont


def selo(texto, largura_video):
    e = largura_video / 1080
    fonte = ImageFont.truetype("resource/fonts/BeVietnamPro-Bold.ttf", round(40 * e))
    caixa = fonte.getbbox(texto)
    alt, icone, margem = round(76 * e), round(34 * e), round(28 * e)
    larg = margem * 2 + icone + round(12 * e) + round(caixa[2])
    img = Image.new("RGBA", (larg, alt), (0, 0, 0, 0))
    d = ImageDraw.Draw(img)
    d.rounded_rectangle((0, 0, larg - 1, alt - 1), alt // 2, fill=(0, 0, 0, 165))
    # Alfinete: círculo, ponta e furo.
    x, y, r = margem, round(17 * e), icone / 2
    d.ellipse((x, y, x + icone, y + icone), fill="#FF3B30")
    d.polygon([(x + r * 0.14, y + r * 1.5), (x + icone - r * 0.14, y + r * 1.5), (x + r, y + icone * 1.32)], fill="#FF3B30")
    d.ellipse((x + r * 0.6, y + r * 0.6, x + r * 1.4, y + r * 1.4), fill="white")
    d.text((x + icone + round(12 * e), alt / 2), texto, font=fonte, fill="white", anchor="lm")
    return img


def main():
    entrada, saida, texto = sys.argv[1:4]
    largura = next(imageio_ffmpeg.read_frames(entrada))["size"][0]
    with tempfile.TemporaryDirectory() as tmp:
        png = Path(tmp) / "pin.png"
        selo(texto, largura).save(png)
        subprocess.run(
            [imageio_ffmpeg.get_ffmpeg_exe(), "-y", "-loglevel", "error", "-i", entrada, "-i", str(png),
             "-filter_complex", "[0:v][1:v]overlay=(W-w)/2:H*0.11", "-c:v", "libx264", "-crf", "18",
             "-pix_fmt", "yuv420p", "-c:a", "copy", "-movflags", "+faststart", saida],
            check=True,
        )


if __name__ == "__main__":
    main()
