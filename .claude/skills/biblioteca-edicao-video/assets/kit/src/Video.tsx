// Modelo mínimo: troque cenas, tempos e fotos. Todo tempo é em segundos do vídeo final.
import React from 'react';
import {Audio, staticFile} from 'remotion';
import {Palco, Texto, useT} from './kit/base';
import {Erro, Icone, Sublinha} from './kit/tecnicas';

export const DUR = 5;
/** Monta a cena só no trecho dela. O relógio continua sendo o do vídeo inteiro. */
export const Cena: React.FC<{de: number; ate: number; children: React.ReactNode}> = ({de, ate, children}) => {
  const t = useT();
  return t >= de - 0.001 && t <= ate ? <>{children}</> : null;
};

export const Video: React.FC = () => (
  <Palco>
    <Audio src={staticFile('trilha.wav')} />
    <Cena de={0} ate={2.4}>
      <Erro src="fotos/01.jpg" ini={-0.3} risco={1.0} fim={1.75} />
      <Texto frase="e ainda *erra*" tempos={[-0.2, 0.2, 0.7]} fim={1.75} />
    </Cena>
    <Cena de={2} ate={DUR}>
      <Icone rota={[[2.2, 0, -210, 1]]} fim={99} />
      <Texto frase="comenta *CASA*" tempos={[2.2, 2.6]} fim={99} y={-60} tam={96} />
      <Sublinha ini={2.9} fim={99} x={92} y={62} w={230} />
    </Cena>
  </Palco>
);
