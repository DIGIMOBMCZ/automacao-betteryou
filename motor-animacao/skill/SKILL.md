---
name: animacao-por-codigo
description: Cria do zero vídeos verticais de desenho animado (Reels, TikTok, Shorts) com personagem 2D de contorno grosso em cenário 3D, desenhados quadro a quadro por código C++ e montados com FFmpeg, com voz, legenda presa à palavra, efeitos e música, sem IA de vídeo. Use sempre que o usuário pedir uma animação, desenho animado, historinha animada, vídeo com personagem, novo episódio do Seu Nilo, da Dona Cida ou do Caramelo, "vídeo igual ao do Seu Nilo", "vídeo do motor de animação", ou quiser transformar um tema, uma dica ou uma narração em animação, mesmo que não cite código nem o nome desta skill. Também para mexer num vídeo já feito assim, criar personagem novo ou escrever roteiro e cenas para esse formato. Não use para editar gravação de uma pessoa falando, cortar vídeo longo, nem para motion graphics de produto sem personagem.
---

# Animação por código

Entrada: um tema e uma voz. Saída: um MP4 vertical 1080×1920, 24 quadros por segundo, pronto para postar.

O que segura a qualidade aqui é que nada é sorteado: cada traço é código, então um defeito encontrado é consertado uma vez e não volta. Por isso o caminho é sempre rascunho, olhar, corrigir a causa, e só depois render final. Olhe as imagens de verdade: compilar sem erro não diz nada sobre como ficou.

Fale com o usuário em português simples, sem termos de programação.

## Preparar

1. Ache o motor. Se o projeto já tem uma pasta `motor-animacao/`, trabalhe nela: é lá que ficam os vídeos e personagens acumulados. Senão, copie: `cp -r <pasta desta skill>/assets/motor ./motor-animacao`.
2. Entre em `motor-animacao/` e rode `ferramentas/preparar.sh`. Ele instala o que falta e baixa a voz provisória. Se algum download for bloqueado, siga com o modo `mudo` da voz-guia e avise em uma linha.
3. `ferramentas/novo_video.sh <nome-curto>` cria `videos/<nome>/` com um modelo que já funciona.

**Pedido só de roteiro e cenas:** pule o `preparar.sh` e o render. Basta copiar o motor, criar o vídeo, escrever os dois arquivos e estimar os tempos com a voz-guia no modo `mudo`, que não instala nada além de numpy e scipy.

**Vídeo curto (menos de 15 s) ou só rascunho:** a estrutura encolhe para gancho, virada e piada final. A chamada pode ir só na legenda do post, e capa e render final ficam para depois do sim. Diga no recado o que foi inventado na história.

## O caminho

| Passo | O que fazer | Leia antes |
|---|---|---|
| 1. Roteiro e cenas | Preencha `roteiro.md` e `cenas.md` | `references/roteiro.md` |
| 2. Personagem | Só se for novo: ficha com 6 expressões | `references/personagens.md` |
| **Parada 1** | Mostre roteiro, cenas e, se o personagem ainda não apareceu em vídeo, a ficha dele; espere o sim | |
| 3. Voz | Gere ou receba a voz; ache o tempo de cada palavra | `references/voz-e-som.md` |
| 4. Planos | Escreva `planos.hpp` | `references/planos.md` |
| 5. Som | Escreva `som.py` | `references/voz-e-som.md` |
| 6. Rascunho | Veja quadros, corrija, peça crítica | `references/conferencia.md` |
| **Parada 2** | Mostre o rascunho em vídeo; espere o sim | |
| 7. Final | Render em 1920, conferência automática, entrega | abaixo |

As paradas existem porque o usuário é quem sabe se a história e o personagem são os dele, e trocar uma frase no papel custa nada, enquanto trocar depois refaz o desenho. Se ele já pediu para ir direto, ou só pediu uma parte (por exemplo, só o roteiro), respeite e entregue o que foi pedido.

Na Parada 1, junte num único recado o que depende dele: aprovação do roteiro, do personagem e qual voz usar, com o custo se houver.

## Regras do formato

- **Maceió em todo vídeo.** O motor já desenha o PIN 📍 Maceió no alto; a legenda do post começa com "📍 Maceió, Alagoas". O usuário trabalha com imóveis lá e quer a cidade sempre visível. Outra cidade, só se ele pedir.
- **Parcela é 30% da renda do cliente.** Renda de R$ 4.000 dá R$ 1.200. Sempre que aparecer parcela, mostre a renda junto e chame `P.aviso()`, que escreve "Exemplo ilustrativo. Sujeito a análise de crédito." Não invente taxa, entrada, subsídio ou regra de programa: se o roteiro precisar de um número desses, peça a fonte.
- **Personagem original.** Aprenda com vídeos de referência, mas não copie personagem, roteiro nem marca de ninguém. Pessoa real, só com pedido claro e sem caricatura ofensiva.
- **Nada pago sem o sim.** Diga o custo antes de gerar voz com créditos e faça uma única tomada.
- **Não publique.** Entregue os arquivos; quem posta é o usuário.

## Rascunho e final

Desenhar é lento: perto de 1 segundo por quadro em 540×960 com 4 núcleos, e umas 4 vezes isso em 1080×1920. Então gaste o olhar no barato primeiro:

```bash
make VIDEO=<nome>                                              # compila
videos/<nome>/filme 640 24 saida/ -1 3                         # 3 imagens por plano, segundos
python3 ferramentas/folha.py saida/ saida/folhas               # junta em folhas para olhar
videos/<nome>/filme 640 24 saida/ 4 6                          # 6 imagens só do plano 5 (conta do zero)
ferramentas/fazer.sh <nome> 960 rascunho/                      # rascunho completo com som e conferência
ferramentas/fazer.sh <nome> 960 rascunho/ 3 4                  # refaz só os planos 4 e 5 e junta tudo de novo
ferramentas/fazer.sh <nome> 1920 final/                        # final
```

Rode `fazer.sh` em segundo plano: passa de 2 minutos mesmo em vídeo curto. Se a voz mudou, refaça todos os planos.

O vídeo só está pronto quando `qualidade.py` termina com `0 falha(s)`. Ele mede tamanho, cortes, legenda nos pixels e em cima da voz, câmera parada, textura fervendo e volume. O que ele não mede é bom gosto nem o som de fato: você não ouve, então diga isso e peça para o usuário ouvir.

## Entregar

1. `video.mp4` final.
2. Capa: `CAPA="LINHA 1|LINHA 2" videos/<nome>/filme 1920 24 capa/ <plano> 4` desenha 4 opções com título; escolha uma e salve como `videos/<nome>/capa.jpg`.
3. `legenda-do-post.md`, com Maceió e a localização para marcar.
4. A folha de contato e o `efeitos.wav` separado.

No recado final diga, em poucas linhas, o que foi medido, o que não deu para conferir e o que ele deve olhar ou ouvir.

## Depois de cada correção do usuário

Transforme a correção em regra, no lugar que evita o próximo erro: código da `biblioteca/` ou do `src/` se o defeito era do desenho; `estilo.md` se era de gosto; o arquivo desta skill se era de método. Personagens, objetos e cenários novos nascem na `biblioteca/`, não dentro do vídeo, para o próximo vídeo sair mais barato. Se mexer em `src/` ou `biblioteca/`, compare alguns quadros de um vídeo antigo antes e depois, para não estragar o que já estava aprovado.
