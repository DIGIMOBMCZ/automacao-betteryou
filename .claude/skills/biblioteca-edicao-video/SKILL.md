---
name: biblioteca-edicao-video
description: Biblioteca viva de técnicas de edição e motion para Reels, com componentes Remotion prontos (texto palavra a palavra, cartões pausados, tira cortada, carrossel, recorte em camadas 3D, mural, odômetro, CTA) e som sincronizado. Use sempre que chegar um link ou arquivo de vídeo de referência ("aprende essa edição", "quero igual a esse", "olha essa animação", "adiciona na biblioteca") E sempre que pedirem para editar, animar ou criar um Reel/anúncio nesse estilo, mesmo sem citar a biblioteca.
---

# Biblioteca de edição

Dois modos. Descubra qual é pelo pedido:

- **APRENDER**: chegou um vídeo de referência. Saída: técnicas novas no catálogo, com código testado.
- **EDITAR**: chegou material ou roteiro. Saída: vídeo feito com as técnicas do catálogo.

O catálogo (`references/catalogo.md`) é a memória. A conversa acaba; o que não entrar nele se perde.

## Modo APRENDER

1. **Medir.** `python scripts/analisar.py <link ou arquivo> <pasta>` baixa, mede cortes, monta pranchas de quadros, acha graves, agudos e silêncios, estima o BPM e transcreve com o tempo de cada palavra. Dependências no topo do script.
2. **Olhar.** Abra as pranchas gerais. Depois rode `analisar.py --zoom ini:dur:fps[:x:y:w:h]` em cada animação interessante: a 4 fps você vê *o que* aparece; só a 12-15 fps vê *como* se move (borrão, atraso entre itens, ordem de entrada).
3. **Comparar com o catálogo.** Para cada efeito: já existe (some a referência à linha), é variação (novo parâmetro no componente) ou é novo (novo código T). Evite duplicata: biblioteca com três nomes para a mesma coisa deixa de ser usada.
4. **Construir e provar.** Escreva o componente em `assets/kit/tecnicas.tsx`, renderize quadros e compare lado a lado com a referência. Técnica sem prova renderizada entra no catálogo como `a testar`, nunca como `pronta`.
5. **Registrar.** Linha no catálogo e ficha em `references/estudos/AAAA-MM-DD-apelido.md` (o que foi medido, linha do tempo, o que não dá para fazer por código).
6. **Responder** em poucas linhas: o que é novo, o que já existia, qual usar primeiro. Depois entregue a skill atualizada (veja "Guardar").

De uma referência, leve ritmo, movimento e estrutura. Não leve texto, logo, rosto, fotos nem música de quem fez.

## Modo EDITAR

1. Leia `references/catalogo.md`. Leia a ficha de estudo se pedirem "igual àquele vídeo".
2. Junte o que falta em uma única rodada de perguntas: roteiro ou gravação, fotos, palavra do CTA, duração. Não pergunte o que já foi dito.
3. Monte a tabela de cenas: tempo | fala | técnica (T..) | palavra em itálico | som. Uma ideia visual por cena, e a imagem *encena o verbo* da fala ("parava" vira pausa, "cortava" vira corte). É isso que separa este estilo de legenda com enfeite. Mostre a tabela e espere o ok antes de renderizar.
4. Tempos: com voz, use o tempo real de cada palavra (transcrição). Sem voz, use a grade do BPM.
5. Copie `assets/kit/` para a pasta de trabalho e siga o `LEIA.md` de lá. Pessoa recortada: `scripts/recorte.py` (gera também o fundo limpo). Som: `scripts/som.py`; se houver uma skill de efeitos sonoros com biblioteca real, prefira os sons dela nos mesmos tempos.
6. Confira quadros reais antes de entregar: a cada 0,4 s no vídeo todo, e a 8 fps nas trocas de cena, que é onde os defeitos moram.

### Regras que fazem funcionar

- Palavra entra 0,05 s antes de ser falada, em 0,2 s, subindo e desembaçando.
- Sans em negrito para a frase; serifa itálica só na palavra que carrega o sentido (1 por frase, no máximo 2).
- Uma linha termina de sumir pelo menos 0,1 s antes da próxima entrar no mesmo lugar.
- Cartão que se move rápido tem borrão na direção do movimento; parado, é nítido.
- Fundo quase preto e uma única cor de acento. As fotos trazem o resto da cor.
- Itens em grupo entram com 0,07 a 0,14 s de diferença, nunca juntos.
- Antes da virada a música é leve e sem grave; na virada, 0,2 a 0,35 s de silêncio e o grave entra com a cena nova.
- O número grande trava exatamente na batida forte.
- Não invente números, depoimentos ou resultados para preencher uma cena.

## Guardar

A skill instalada pode ser só leitura. Trabalhe em uma cópia, empacote a pasta inteira e envie o `.skill` para a pessoa salvar. Se existir uma cópia em `.claude/skills/` do repositório, atualize e faça commit nela também. Diga claramente que a versão nova só vale depois de salva.
