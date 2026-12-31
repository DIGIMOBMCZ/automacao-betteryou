import React from 'react';
import {Composition} from 'remotion';
import {Video, DUR} from './Video';
export const Root: React.FC = () => <Composition id="Video" component={Video} width={1080} height={1920} fps={30} durationInFrames={Math.round(DUR * 30)} />;
