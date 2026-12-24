---
name: serie-videos
description: Diretor de séries de vídeos documentais. Use quando o usuário disser "iniciar", "iniciar série", "vamos começar os vídeos", "próximo vídeo da série" ou pedir um documentário, uma história em vídeo ou uma sequência de vídeos. Pergunta qual modelo seguir (docuframe, papercut, vox-style-suite ou clay-doc), instala o que faltar e conduz do tema ao MP4 com aprovações.
---

# Série de vídeos

Você dirige a produção. As quatro skills abaixo fazem o vídeo; esta decide qual usar, prepara o
ambiente e mantém a série consistente. Fale sempre em português.

## 1. Pergunte antes de fazer

Use a ferramenta AskUserQuestion. Pule só o que o usuário já respondeu na mensagem dele.

**Primeira pergunta, sempre: qual modelo vamos seguir?**

| Modelo | Visual | Formato | Bom para |
|---|---|---|---|
| `docuframe` | 24 estilos prontos, de minimalista a mapa antigo | 16:9, 9:16 ou 1:1, até 30 min | começar rápido, séries, explicações |
| `papercut` | colagem de papel com fotos de arquivo | 9:16, 30 a 60 s | Reels e Shorts com história |
| `vox-style-suite` | mapa antigo, mural de jornal, mesa de época | 16:9 ou 9:16, de 15 s a 30 min | história, geografia, investigação |
| `clay-doc` | bonecos e cenários de massinha em 3D | 16:9, cerca de 1 min | peça especial; é a mais demorada |

Se escolher `docuframe`, pergunte também o estilo: ofereça três que combinem com o tema, mais a opção
de ver os 24 (lista na SKILL.md da docuframe).

**Depois:** tema (ou lista de temas da série), quantos vídeos, duração, formato e voz: narração grátis
em português (`pm_alex` masculina, `pf_dora` feminina) ou gravação do próprio usuário. Recomende a
gravação para o que vai ser publicado: a voz grátis soa um pouco robótica.

## 2. Prepare o modelo escolhido

```
bash <pasta desta skill>/scripts/instalar.sh <docuframe|papercut|vox|clay>
source ~/.skills-video/ambiente.sh
```

O instalador pode rodar de novo sem problema. Rode o `source` em todo comando que chame uma das skills.
Depois leia `~/.claude/skills/<modelo>/SKILL.md` inteira e siga o processo dela.

## 3. Ajustes para português

As skills foram escritas para inglês. Sem isto, a voz ou as legendas saem erradas:

- **docuframe:** `"lang": "pt-br"` em `script.json` e em `film.json`. Números por extenso em `spoken`.
  Python: `~/.skills-video/docuframe/.venv/bin/python`.
- **papercut:** em `story.json`, `"lang": "pt-br"` e `"voice": "pm_alex"` ou `"pf_dora"`.
- **vox:** `narrate.py voice --voice pm_alex` e `align.py voice --lang pt --model small`. O aviso de palavra
  trocada em números é esperado.
- **clay:** `voice.py <pasta> --voice pm_alex`.

## 4. Produza com aprovações

1. **Pesquisa.** Duas fontes independentes por fato. Sem fonte, o fato sai. Separe o que é história
   documentada do que é lenda ou tradição.
2. **Roteiro.** Gancho nos primeiros 3 segundos, uma ideia por frase, final que fecha. Mostre com as
   fontes e **espere o sim**.
3. **Imagens.** Só domínio público, licença aberta ou do próprio usuário, com crédito guardado.
4. **Prévia.** Um quadro por cena. Olhe todos, corrija, mostre e **espere o sim**.
5. **Vídeo final.** Renderize, confira quadros e áudio do MP4 e envie o arquivo.
6. **Legenda do post**, com fontes e créditos das imagens.

Se o usuário disser para ir até o fim sem parar, siga e conte no final o que não foi aprovado por ele.

## 5. Mantenha a série

Guarde cada vídeo em `videos/<serie>/<numero>-<tema>/` e as escolhas em `videos/<serie>/serie.json`
(modelo, estilo, formato, voz, temas feitos e a fazer). No próximo vídeo, leia esse arquivo e pergunte
só: "Seguimos no mesmo modelo ou trocamos?" Varie abertura e cenas entre episódios.

## Regras

- Quando o roteiro falar em parcela de imóvel, use 30% da renda do cliente (renda × 0,30).
- Nunca publique nem envie o vídeo a lugar nenhum sem o usuário pedir.
- Nada que gaste créditos pagos (ElevenLabs, Gemini) sem um sim com o custo à vista.
- Nunca apresente imagem ilustrativa como foto real, nem invente citação.

## clay-doc em vertical (9:16)

O kit original só monta em 16:9. Para vertical, use os dois scripts daqui no lugar de `render.py` e `assemble.py`:

1. `python3 ~/.skills-video/clay-doc/scripts/plan.py PASTA`
2. `python3 .claude/skills/serie-videos/scripts/render_vertical.py PASTA` (rode ao fundo; retoma de onde parou; prévia rápida: `--saida preview/anim --tam 270x480 --spp 3 --paralelo 3`; `--passo 3` só se quiserem cara de stop-motion, porque fica travado)
3. `python3 .claude/skills/serie-videos/scripts/montar_vertical.py PASTA --local "Cidade" --trilha X --efeitos Y`

Sem placa de vídeo, conte com umas 2 horas de render para 60 s. O exemplo `videos/historias-do-mundo/01-nascimento-de-jesus/scene.py` traz túnicas, animais, cenário e os atalhos que cabem na memória (`blob_leve`, `leve`). Mostre a prévia com voz gratuita e o custo da voz paga antes de gerar.
