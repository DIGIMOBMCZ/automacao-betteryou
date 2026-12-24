---
name: iniciar
description: Entrevista o usuário e produz um vídeo curto em motion graphics para oferecer em permuta a restaurantes, hospedagens, barbearias, academias e outros negócios locais. Use quando o usuário disser "iniciar", "iniciar [nicho]", "novo vídeo de permuta" ou pedir vídeo em um dos 5 modelos (Placar, Produto, Planta 3D, Documentário, Explosão).
---

# Iniciar: do nicho ao vídeo pronto

O vídeo tem dois públicos: o cliente final do negócio e o **dono**, que decide a troca em segundos. Precisa
parecer caro e ser inconfundivelmente sobre aquele lugar.

## Os 5 modelos

| Modelo | Em uma frase | Arquivo |
|---|---|---|
| 1. Placar | Transmissão esportiva: disputa, números na tela, congela em P&B no resultado | `modelos/1-placar.md` |
| 2. Produto | Comercial premium: silhueta, luz, closes extremos, texto na batida | `modelos/2-produto.md` |
| 3. Planta 3D | A planta desenhada vira o espaço pronto, com passeio e pôr do sol | `modelos/3-planta-3d.md` |
| 4. Documentário | Colagem editorial: pergunta gigante, recortes, marca-texto, narração | `modelos/4-documentario.md` |
| 5. Explosão | Ingredientes explodem em câmera lenta e revelam a bebida ou o prato | `modelos/5-explosao.md` |

| Nicho | 1ª opção | 2ª opção | Vídeo que costuma impressionar o dono |
|---|---|---|---|
| Restaurante, hamburgueria | Explosão | Documentário | O prato mais pedido montado no ar |
| Bar, cafeteria, açaí, sorveteria | Explosão | Produto | A bebida da casa nascendo dos ingredientes |
| Hotel, pousada, hospedagem | Planta 3D | Documentário | Do traço da planta ao quarto real |
| Barbearia, salão | Placar | Produto | "Cadeira 1": o corte como final de campeonato |
| Academia, box, estúdio | Placar | Planta 3D | O aluno contra o próprio recorde |
| Spa, clínica estética | Produto | Planta 3D | Texturas, vapor e luz |
| Passeio, agência, guia | Documentário | Placar | A pergunta que todo turista faz |
| Loja, padaria, oficina, outros | Produto | Documentário | O item ou serviço que só eles têm |

## Passo 1: perguntas

Não comece roteiro nem gere mídia antes de responder a estas perguntas. Use AskUserQuestion no que tem
opções e texto normal no que é aberto. Pule o que o usuário já disse. No máximo 3 rodadas; se ele disser
"decide você", decida e avise o que assumiu.

**Rodada 1, com opções**
1. Qual o nicho?
2. Para que serve o vídeo? Abordar o dono antes de fechar (amostra), entregar uma permuta fechada, ou portfólio.
3. Que material existe? Fotos/vídeos próprios, só o Instagram ou site do lugar, ou nada ainda.
4. Onde vai rodar? Reels/Stories 9:16 (padrão), YouTube ou TV do local 16:9, ou os dois.

**Rodada 2, aberta, numa mensagem só**
- Nome do negócio, cidade e @.
- O que só esse lugar tem? (prato, vista, técnica, história)
- Um número verdadeiro que impressione (anos, clientes, minutos, metros) e de onde ele vem.
- O que o público deve fazer depois de ver? (reservar, chamar no WhatsApp, visitar)
- Cores e logo, se tiver.
- O que você quer na troca? (só para a mensagem ao dono; não aparece no vídeo)

**Rodada 3, com opções**
1. Modelo: ofereça a 1ª e a 2ª opção do nicho e uma terceira ousada, cada uma já descrita com o caso real do lugar.
2. As duas perguntas específicas do modelo, que estão no arquivo dele.
3. Som: música e efeitos, narração com voz de IA, ou a voz do usuário.

## Passo 2: roteiro para aprovar

Leia o arquivo do modelo e mostre no chat, curto:
- a ideia em uma frase, que não serviria para o concorrente ao lado;
- 3 opções de gancho para os 2 primeiros segundos, com a sua recomendada;
- tabela: tempo, o que se vê, texto na tela, som;
- de onde vem cada imagem (real ou IA) e o custo em créditos, consultado na ferramenta que será usada.

**Espere o "ok".** Nada que gasta créditos roda antes dele.

## Passo 3: produzir

1. Crie `producao/AAAA-MM-DD-nome-do-lugar/` com `briefing.md`, `midia/` e `index.html`.
2. Imagens, nesta ordem: material real; IA a partir da foto real; IA do zero só para elemento genérico
   (fumaça, gelo, laranja, textura). Os exemplos de referência são imagens fotorrealistas animadas por código:
   só formas desenhadas em CSS não chegam nesse acabamento. Use movimento gerado por IA (imagem para vídeo)
   nos 1 ou 2 planos principais e código no resto.
3. Copie `motor/base.html` e redesenhe para o modelo. Vídeo dentro da página: extraia quadros com
   `ffmpeg -i clipe.mp4 -vf fps=30 midia/clipe/%04d.jpg`, pré-carregue tudo e troque a imagem dentro de `seek(t)`.
   Fontes e Three.js vêm do npm (`npm pack @fontsource-variable/inter three`), copiados para a pasta do vídeo.
4. Revise os momentos-chave antes do render completo:
   `node .claude/skills/iniciar/motor/render.mjs producao/PASTA/index.html producao/PASTA/quadros --quadros 0.5,3,7`
5. Som: use a skill `efeitos-sonoros-video` se estiver disponível; senão, a ferramenta de áudio conectada.
   Impacto forte só no momento decisivo, com um respiro de silêncio antes. Volume final perto de -14 LUFS, pico até -1 dB.
6. Render: `node .claude/skills/iniciar/motor/render.mjs producao/PASTA/index.html producao/PASTA/final.mp4 --audio producao/PASTA/trilha.wav`
   (16:9: `--w 1920 --h 1080`, com o layout refeito, não cortado). 15 s a 60 fps levam cerca de 1 minuto;
   cenas pesadas demoram mais, então rode em segundo plano.

## Passo 4: conferir e entregar

Rode `.claude/skills/iniciar/motor/conferir.sh producao/PASTA/final.mp4`, abra a folha de contato e corrija o que falhar:
- O gancho se entende em 2 segundos e sem som?
- Todo texto dá tempo de ler e está escrito certo? O nome do lugar está exato?
- Em 9:16, texto e logo ficam fora dos 14% de cima, dos 20% de baixo e da faixa direita (botões do Instagram)?
- A cidade aparece na tela, perto do nome do lugar?
- Cobrindo o logo, ainda dá para saber de que lugar é?

Entregue: o MP4, a legenda com cidade e chamada, e a mensagem curta para o dono (elogio específico, o vídeo,
a proposta de troca em uma frase, uma pergunta fácil de responder). Não envie nem publique nada sem o usuário pedir.
Avise que a pasta `producao/` some com a sessão: ele precisa baixar o que quiser guardar.

## Regras que não mudam

- **Verdade.** Número, prêmio, preço, avaliação e história só se o usuário informou ou há fonte. Sem número
  real, troque o placar por outra coisa. Nunca invente depoimento.
- **O lugar é o lugar.** Quarto, prato, fachada e vista mostrados como sendo do negócio partem de foto real. IA pode
  mudar luz e movimento, não criar piscina, vista ou porção que não existe: o hóspede reclama, e com razão.
- **Amostra sem autorização.** Se o dono ainda não aprovou, o vídeo é enviado só a ele, não publicado.
- **Pessoas.** Cliente, aluno ou funcionário reconhecível só com autorização. Não alterar corpo ou resultado físico.
- **Direitos.** Música licenciada ou gerada. Usar os modelos como linguagem, sem copiar marcas dos exemplos.
