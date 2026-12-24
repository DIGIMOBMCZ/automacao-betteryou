# Prompt para reproduzir esta configuração

Cole em uma sessão nova do Claude Code, em qualquer projeto:

```
Quero montar uma fábrica de séries de vídeos com quatro skills de código aberto:
- https://github.com/moiensaboohi/docuframe
- https://github.com/basharmokdad/papercut
- https://github.com/mrgoraya/vox-style-suite
- https://github.com/joshpocock/clay-doc

1. Baixe cada uma, leia a SKILL.md e os scripts e me diga se há algo suspeito antes de instalar.
2. Instale presas ao commit revisado, cada uma com seu próprio ambiente Python, em ~/.claude/skills.
3. Confira o que precisa mudar para português do Brasil: voz, legendas e palavras com acento.
4. Teste cada uma de verdade e me mostre um quadro. Se um site estiver bloqueado, peça liberação.
5. Crie a skill "serie-videos". Quando eu disser "iniciar", ela deve me perguntar primeiro qual modelo
   vamos seguir (docuframe, papercut, vox ou clay), depois tema, quantidade, duração, formato e voz.
   Em seguida: pesquisa com duas fontes por fato, roteiro para eu aprovar, uma imagem por cena para eu
   aprovar, vídeo final e legenda do post com créditos.
6. Guarde as escolhas da série em um arquivo, para o próximo vídeo só perguntar se seguimos no mesmo
   modelo ou trocamos.
7. Nunca publique nada nem gaste créditos pagos sem o meu sim.
```

## Para usar no dia a dia

```
iniciar
```

Ou já com o tema: `iniciar série sobre <tema>, <quantos> vídeos, formato <9:16 ou 16:9>`.
