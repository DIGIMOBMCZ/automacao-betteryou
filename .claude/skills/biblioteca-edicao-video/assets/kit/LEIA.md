# Usar o kit

1. Copie esta pasta para a área de trabalho e rode `npm i`.
2. Fotos em `public/fotos/`. Pessoa: `python scripts/recorte.py foto.jpg public/recorte.png public/fundo_limpo.jpg` (deps: `rembg onnxruntime opencv-python-headless pillow`).
3. Som: ajuste `eventos.json` (modelo em `eventos.exemplo.json`) com os mesmos tempos das cenas e rode `python scripts/som.py eventos.json public/trilha.wav` (deps: `numpy scipy`). Sai a mistura e também música e efeitos separados. Tipos: whoosh, pop, clique, tecla, lamina, baque, risco, subida. Com voz gravada, use a faixa dela em outro `<Audio>` e baixe a trilha em 10 dB.
4. Cenas em `src/Video.tsx`.
5. Prova: `npx remotion still src/index.ts Video q.png --frame=30`. Final: `npx remotion render src/index.ts Video final.mp4 --crf=17`.

Se o Remotion não puder baixar o navegador, aponte um já instalado: `--browser-executable=<caminho do chrome-headless-shell> --gl=swangle`.

Lições que custaram retrabalho:
- `RecorteCamadas` precisa do **fundo limpo**, senão a pessoa aparece duas vezes quando as camadas se abrem.
- `RelogioCartao` pede um recorte com a cabeça inteira e um fundo que não tenha a mesma pessoa.
- Mural claro engole texto: ele já escurece em 0,45 s; comece a frase 0,25 s depois do `ini`.
- Cartão que sai voando leva 0,25 s: só comece o `Mural` depois disso.
- Texto fixo (pin, @) vai no topo, por volta de y = 250, onde nenhum cartão passa.
- A licença do Remotion é gratuita para pessoas e empresas pequenas; confira em remotion.dev/license.
