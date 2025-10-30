import React from 'react';
import { Routes, Route } from 'react-router-dom';
import { Inicial } from '../pages/Inicial';
import PagInicio from '../pages/PagInicio';
import Home from '../pages/Home';
import { Sensores } from '../pages/Sensores';
import { Ambientes } from '../pages/Ambientes';
import { ControleAcesso } from '../pages/ControleAcesso';
import { Historico } from '../pages/Historico';

export const Rotas: React.FC = () => {
  return (
    <Routes>
      <Route path='/' element={<PagInicio />} />

      <Route path='app' element={<Inicial />}>
        <Route path='home' element={<Home />} />
        <Route path='sensores' element={<Sensores />} />
        <Route path='ambiente' element={<Ambientes />} />
        <Route path='controle-acesso' element={<ControleAcesso />} />
        <Route path='historico' element={<Historico />} />
      </Route>
    </Routes>
  );
};
