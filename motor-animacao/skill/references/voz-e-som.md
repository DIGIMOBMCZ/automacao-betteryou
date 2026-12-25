# Voz e som

## Voz
Tudo é preso à voz, então ela vem antes do desenho. Três caminhos:

1. **Gravação do usuário.** Mande o texto corrido para ele gravar no celular, em lugar quieto, de uma vez.
2. **Voz clonada dele no ElevenLabs**, se o conector estiver disponível. Ache a voz pela lista de vozes dele, sem escrever o código da voz em arquivo do projeto. Veja o saldo, diga quantos créditos o texto gasta (perto de 1 por letra) e espere o sim. Uma tomada só, com o texto exato do roteiro e um modelo multilíngue.
3. **Voz provisória**, para não travar enquanto a definitiva não chega. Avise que é provisória; não entregue como final sem ele concordar.

```bash
python3 ferramentas/voz_guia.py videos/<nome> modelos/voz.onnx              # provisória
python3 ferramentas/voz_guia.py videos/<nome> mudo                          # sem modelo: só tempos estimados
python3 ferramentas/tempos_da_voz.py videos/<nome> narracao.mp3                    # voz de verdade
```
Os três criam `voz.wav` e `tempos.json`. Trocou a voz, refaça tudo dali em diante: nada nos planos deve ter tempo fixo.

A voz provisória sai um pouco diferente a cada vez: depois de desenhar, não rode a voz-guia de novo à toa. E não passe a provisória por `tempos_da_voz.py`: ela já vem com os tempos certos.

Depois de `tempos_da_voz.py`, confira se o total bate com o áudio e se nenhuma cena ficou com menos de 0,4 s. Isso costuma ser palavra dita diferente do roteiro: corrija a coluna `Fala` para o que foi dito.

## Efeitos
Todos são sintetizados em `ferramentas/sons.py`, sem direito autoral de terceiros. `som.py` escolhe e posiciona:

`S.poe("nome", som, segundo, volume em dB, lado de -1 a 1)`, com `S.ini(cena)`, `S.fim(cena)` e `S.pal(cena, palavra)` contando do 1.

Sons: `whoosh() moeda(f) pop(f) clique() batida() papel(d) mola(d, f) murcha(d) latido() lapis(d) ronco(d) mar(d) gaivota() tacas() giro(d) sino([(freq, força), …], duração, queda)`. Para um novo, combine `varre`, `banda`, `grave`, `ruido`, `fade` e `norma`.

- `S.cortes()` põe um sopro em cada troca de cena. Troca de plano dentro da cena pede um `S.poe` à parte.
- Todo contato visível tem som, no mesmo instante do desenho. Se a calculadora bate em `t = .30`, o som é `S.ini(8) + .30`.
- Volumes: batida principal -10 a -13; comum -15 a -19; textura -20 a -26. Só um som forte por vez, e nenhum forte em cima da palavra mais importante.
- Afaste do centro o que está no lado da tela.

## Música e mixagem
`S.musica(vira=S.ini(9))` é um xaxado leve: tensão até a virada, resolução depois. `bpm`, `menor` e `maior` mudam o clima. `S.mixa()` deixa a voz na frente, baixa a música quando há fala e fecha em -14 LUFS.

Se o usuário tiver uma skill ou biblioteca de efeitos reais e o ambiente permitir baixar, use por cima e guarde os créditos.
