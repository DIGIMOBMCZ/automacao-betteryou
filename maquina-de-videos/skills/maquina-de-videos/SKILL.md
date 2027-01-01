---
name: maquina-de-videos
description: Cria um vídeo curto pronto (MP4) a partir de um tema ou roteiro, com narração em português, imagens de banco grátis, legenda e música, usando o MoneyPrinterTurbo. Use quando pedirem "máquina de vídeos", "MoneyPrinterTurbo", "impressora de vídeos", vídeo sem aparecer, vídeo faceless, vídeo narrado com banco de imagens ou vários vídeos de um tema. Não use para editar gravação de alguém falando, cortar podcast nem animar motion graphics.
---

# Máquina de Vídeos

Do tema ao MP4. Você escreve o roteiro e escolhe as buscas; o MoneyPrinterTurbo narra, baixa as cenas, legenda e monta. Por isso não é preciso chave de IA: só a chave grátis do Pexels (ou do Pixabay).

## Passo a passo

1. **Pedido.** Confirme o que faltar, em uma única mensagem: tema, público, objetivo (chamada para ação) e duração. Padrões: 30 a 40 segundos, 9:16, voz masculina.
2. **Roteiro.** Use o agente `roteirista`. Passe a ele as regras do usuário que você conhece (ganchos preferidos, localização, regras de preço ou parcela).
3. **Cenas.** Use o agente `diretor-de-imagens` com o roteiro aprovado.
4. **Aprovação.** Mostre o roteiro antes de gerar, a menos que o usuário tenha pedido para ir direto.
5. **Geração.** Salve o pedido em JSON e rode o script (abaixo). Leva alguns minutos; use tempo limite de 10 minutos ou segundo plano. Um vídeo por vez.
6. **Revisão.** Use o agente `revisor-de-video` no MP4. Corrija e gere de novo no máximo duas vezes.
7. **Entrega.** Mande o MP4 e a legenda do post.

Se os agentes não estiverem disponíveis, faça o papel deles seguindo os arquivos em `agents/`.

## Comandos

`SKILL_DIR` é a pasta deste arquivo.

```bash
uv run --no-project --python 3.11 python "SKILL_DIR/scripts/gerar.py" --checar
uv run --no-project --python 3.11 python "SKILL_DIR/scripts/gerar.py" pedido.json --saida videos-prontos
```

Na primeira vez o script instala o motor em `~/MoneyPrinterTurbo`. A última linha da saída é `VIDEO=<caminho>`.

Sem `uv`: Windows `powershell -ExecutionPolicy ByPass -c "irm https://astral.sh/uv/install.ps1 | iex"`; Mac/Linux `curl -LsSf https://astral.sh/uv/install.sh | sh`.

## Pedido (JSON)

```json
{
  "titulo": "3 erros ao financiar",
  "roteiro": "Texto corrido que será narrado.",
  "termos_busca": ["couple looking at house", "signing contract", "house keys"],
  "local": "Nome da cidade"
}
```

| Campo | Padrão | Observação |
|---|---|---|
| `termos_busca` | obrigatório | Em inglês, na ordem do roteiro |
| `local` | vazio | Selo de localização no topo do vídeo |
| `voz` | `pt-BR-AntonioNeural-Male` | Também `pt-BR-FranciscaNeural-Female` e `pt-BR-ThalitaMultilingualNeural-Female` |
| `velocidade_voz` | 1.1 | |
| `formato` | `9:16` | `16:9` ou `1:1` |
| `fonte_imagens` | `pexels` | `pixabay`, `coverr` ou `local` |
| `materiais` | vazio | Fotos e vídeos do usuário, com `fonte_imagens: "local"` |
| `audio` | vazio | Narração pronta (voz clonada, por exemplo). A legenda sai por transcrição e o primeiro uso baixa um modelo de uns 3 GB |
| `musica` | `random` | `none` tira a música |
| `legenda_modo` | `sentence` | `word_by_word` mostra uma palavra por vez |

Outros campos: `duracao_corte`, `transicao`, `volume_musica`, `legenda_posicao`, `legenda_fonte`, `legenda_tamanho`, `legenda_cor`.

## Regras

- Chave de API nunca vai na conversa. No computador, o usuário roda `gerar.py --chave-pexels` no terminal dele e cola lá. Chave grátis em https://www.pexels.com/api/
- O script só aceita fontes gratuitas. Geradores pagos exigem decisão explícita do usuário.
- Imóvel, produto ou pessoa específica: peça as fotos reais e use `fonte_imagens: "local"`. Imagem de banco não pode passar por imóvel anunciado.
- As músicas que vêm com o motor não têm licença documentada. Para anúncio pago, use `"musica": "none"` e adicione a trilha no Instagram ou no gerenciador.
- Nunca publique sem o usuário pedir.
