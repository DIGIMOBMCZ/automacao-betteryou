---
name: comercial-ia
description: Cria um vídeo comercial vertical (9:16, ~10s) com IA para um negócio, a partir de um @ do Instagram ou de um nicho. Mesmo método do tutorial "POV: criando um vídeo comercial com IA em menos de 1 minuto" (storyboard no estilo ChatGPT + vídeo no modelo Omni Flash do Google Flow). Use quando Arthur pedir "vídeo comercial", "comercial com IA", "faz um vídeo pra esse Instagram" ou mandar um @ / nicho.
---

# Comercial com IA (storyboard → vídeo)

## O método original (aprendido do tutorial)
1. Abre o Instagram do negócio e tira 4 prints (produto, copo/embalagem, loja, influencer).
2. No ChatGPT: anexa os prints e manda **"Gere um storyboard desse produto, iremos fazer um vídeo com IA depois"**.
   O ChatGPT devolve UMA imagem de storyboard com: duração 30s, formato 9:16, 6 cenas (S01–S06),
   roteiro de narração em PT-BR e orientações de produção.
3. No Google Flow: modelo **Omni Flash**, 9:16, 720p, 10s, x1, a imagem do storyboard como referência,
   prompt **"gere um vídeo comercial"**. O modelo já sai com cortes, narração feminina e música.

## Como eu reproduzo sem navegador
Peça confirmação de custo antes do passo 3 (vídeo). Tudo em vidIQ:

1. **Referências** (se veio um @):
   - `vidiq_ig_profile` (5 créditos): bio, cidade, link, foto de perfil/logo.
   - `vidiq_ig_profile_reels` (5 créditos): capas dos reels = fotos reais do produto/loja.
   Se veio só um nicho: invente uma marca fictícia (nunca use nome de empresa real sem o @).
2. **Storyboard** (o passo do ChatGPT, feito por mim):
   - Escreva 6 cenas no padrão: abertura com influencer/POV segurando o produto → preparo →
     detalhe/complementos → close do produto pronto → reação aprovando → CTA (WhatsApp/iFood/endereço) + logo.
   - Narração de no máximo ~22 palavras (cabe em 10s), tom animado, cita cidade e canal de pedido.
   - Gere a imagem do storyboard com `vidiq_image_generate` (9:16, 1 imagem, referenceImages = imagens do
     perfil), prompt pedindo "storyboard em 6 quadros numerados S01–S06 com legendas curtas em português".
3. **Vídeo** (o passo do Flow):
   - Primeiro `vidiq_generate_video` com `quoteOnly: true` e mostre o preço.
   - Depois: `model: "gemini-omni-flash"` (é o Omni Flash do Flow), `aspectRatio: "9:16"`, `duration: 10`,
     `resolution: "720p"`, `ingredients: [storyboard, logo ou foto do produto]` (máx. 3),
     `prompt`: descrição das cenas na ordem do storyboard, estilo UGC/POV + b-roll de comida/produto com
     muito contraste e cortes rápidos (sem as falas), `narration`: o texto da narração, `voiceover: "on"`.
   - Acompanhe com `vidiq_job_poll` e entregue o link do MP4.

## Custos de referência (dez/2026)
- Perfil + reels: 10 créditos · Storyboard: ~12–28 · Vídeo Omni Flash 10s 720p: 200 → **~230 créditos vidIQ por vídeo**.
- No Google Flow pelo navegador o mesmo vídeo custa ~15 créditos de IA do Google (assinatura do Arthur),
  mas exige o computador dele conectado à sessão.
